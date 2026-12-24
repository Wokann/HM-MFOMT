#include "analyse.hh"
#include "bytecode.hh"
#include "decompiler.hh"
#include "driver.hh"
#include "legacy.hh"
#include "low_level.hh"
#include "pretty.hh"
#include "rom_import.hh"
#include "symbols.hh"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <set>
#include <sstream>
#include <stdexcept>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <fcntl.h>
#include <io.h>
#include <windows.h>

#include <shellapi.h>
#else
#include <unistd.h>
#endif

namespace fomtscript
{
namespace
{

struct Arguments
{
    std::string command;
    std::vector<std::string> positional, defines;
    std::vector<fs::path> include_dirs;
    std::map<std::string, std::string> values;
    std::set<std::string> flags;
    bool flag(const std::string &name) const
    {
        return flags.count(name) != 0;
    }
    std::optional<fs::path> path(const std::string &name) const
    {
        auto found = values.find(name);
        return found == values.end() ? std::nullopt
                                     : std::optional<fs::path>(fs::u8path(found->second));
    }
    std::optional<std::size_t> number(const std::string &name) const;
};
std::size_t number(const std::string &value)
{
    if (value.empty() || value.front() == '-')
        throw std::runtime_error("invalid nonnegative offset or ID: " + value);
    std::size_t used = 0;
    auto parsed = std::stoull(
        value,
        &used,
        value.size() > 2 && (value.substr(0, 2) == "0x" || value.substr(0, 2) == "0X") ? 16 : 10);
    if (used != value.size() || parsed > SIZE_MAX)
        throw std::runtime_error("invalid offset or ID: " + value);
    return std::size_t(parsed);
}
std::optional<std::size_t> Arguments::number(const std::string &name) const
{
    auto found = values.find(name);
    return found == values.end() ? std::nullopt
                                 : std::optional<std::size_t>(fomtscript::number(found->second));
}
Arguments arguments(const std::vector<std::string> &input)
{
    Arguments result;
    bool positional_only = false;
    const std::set<std::string> values{ "output",
                                        "charmap",
                                        "library",
                                        "script-table",
                                        "source-map",
                                        "source-map-version",
                                        "dep-target",
                                        "constants",
                                        "symbols",
                                        "text-names",
                                        "script-id",
                                        "offset",
                                        "pointer-table",
                                        "pointer-count",
                                        "address",
                                        "relocate-pointer-table",
                                        "layout" };
    const std::set<std::string> flags{ "binary",  "print-ir",      "script-c", "all",    "force",
                                       "dry-run", "split-text", "help", "version" };
    for (std::size_t i = 1; i < input.size(); ++i)
    {
        auto item = input[i];
        auto next = [&]()
        {
            if (++i == input.size())
                throw std::runtime_error("missing value after " + item);
            return input[i];
        };
        if (item == "--" && !positional_only)
        {
            positional_only = true;
            continue;
        }
        if (!positional_only && (item == "-D" || item == "--define"))
        {
            result.defines.push_back(next());
            continue;
        }
        if (!positional_only && item.size() > 2 && item.substr(0, 2) == "-D")
        {
            result.defines.push_back(item.substr(2));
            continue;
        }
        if (!positional_only && item.substr(0, 9) == "--define=")
        {
            result.defines.push_back(item.substr(9));
            continue;
        }
        if (!positional_only && (item == "-I" || item == "--include-dir"))
        {
            result.include_dirs.push_back(fs::u8path(next()));
            continue;
        }
        if (!positional_only && item.size() > 2 && item.substr(0, 2) == "-I")
        {
            result.include_dirs.push_back(fs::u8path(item.substr(2)));
            continue;
        }
        if (!positional_only && (item == "-o" || item == "-h" || item == "-V"))
            item = item == "-o" ? "--output" : item == "-h" ? "--help" : "--version";
        if (!positional_only && item.substr(0, 2) == "--")
        {
            auto eq = item.find('=');
            auto name = item.substr(2, eq == std::string::npos ? std::string::npos : eq - 2);
            if (values.count(name))
            {
                auto value = eq == std::string::npos ? next() : item.substr(eq + 1);
                if (name == "text-names")
                    name = "symbols";
                if (!result.values.emplace(name, value).second)
                    throw std::runtime_error("option repeated: --" + name);
            }
            else if (flags.count(name) && eq == std::string::npos)
                result.flags.insert(name);
            else
                throw std::runtime_error("unknown option: " + item);
        }
        else if (!positional_only && !item.empty() && item.front() == '-')
            throw std::runtime_error("unknown option: " + item);
        else if (result.command.empty())
            result.command = item;
        else
            result.positional.push_back(item);
    }
    for (auto &flag : result.defines)
        if (flag.find("REGION_") == 0)
            flag = "ROM_" + flag;
    return result;
}
void help()
{
    std::cout
        << "FoMTScript: portable C++17 script compiler and decompiler\n\n"
           "fomtscript compile [source] [-o output] [--binary] [--script-c] [--library path]\n"
           "fomtscript bundle source-directory -o output-directory [--layout packed|split]\n"
           "fomtscript decompile input [library] [-o output] [--all | --script-id ID | --offset N]\n"
           "fomtscript import input-rom source -o output-rom [--script-id ID] [--address N]\n"
           "fomtscript analyse-callable-shapes input-rom [-o output]\n"
           "fomtscript generate-script-table symbols GAME_REGION output\n"
           "fomtscript generate-symbols fomt-jp fomt-us fomt-eu fomt-de mfomt-jp mfomt-us output-dir\n\n"
           "Common: --charmap path, -D NAME[=VALUE], --constants path, --script-table path.\n"
           "FoMTScript C: repeat -I DIR to add a quoted include search directory.\n"
           "Compile: --print-ir adds an instruction listing to C-array output.\n"
           "  --source-map FILE with --script-c --binary writes line and condition metadata.\n"
           "  Use --source-map - to write this metadata to stderr.\n"
           "  Use --source-map-version 2 for file-aware code, text, and include locations.\n"
           "Bundle: --dep-target path also makes that target depend on the bundle inputs.\n"
           "Decompile: --script-c selects .script.c; --print-ir adds a listing.\n"
           "  --all --script-c writes script/ and include/ under the output directory.\n"
           "  --library supplies callable names and signatures for structured FoMTScript C.\n"
           "  With --library, add --constants for typed values and/or --symbols for names.\n"
           "  --script-table selects ordered script names without text metadata.\n"
           "  --split-text writes structured FoMTScript C text tables to text/ (requires -o).\n"
           "  Without callable signatures, export numbered IR with inline strings.\n"
           "  Local type hints in --symbols require --constants.\n"
           "  --pointer-table N --pointer-count N select a modified ROM's script table.\n"
           "Import: --relocate-pointer-table N, --force, --dry-run. Input ROM is never "
           "overwritten.\n";
}
Options options(const std::vector<std::string> &defines)
{
    Options result;
    for (auto &d : defines)
        result.define(d);
    if (auto target = selected_target(result))
        define_target(result, *target);
    return result;
}
std::optional<Charmap> charmap(const Arguments &args, const Options &opts)
{
    auto path = args.path("charmap");
    return path ? std::optional<Charmap>(Charmap::parse(preprocess_charmap(read_text(*path), opts)))
                : std::nullopt;
}
void output(const Arguments &args, const std::string &text)
{
    if (auto path = args.path("output"))
        write_text(*path, text);
    else
        std::cout << text;
}
void output(const Arguments &args, const Bytes &bytes)
{
    if (auto path = args.path("output"))
        write_binary(*path, bytes);
    else
    {
#ifdef _WIN32
        _setmode(_fileno(stdout), _O_BINARY);
#endif
        std::cout.write(reinterpret_cast<const char *>(bytes.data()),
                        std::streamsize(bytes.size()));
        if (!std::cout)
            throw std::runtime_error("failed writing binary stdout");
    }
}
SourceRequest request(const Arguments &args, const fs::path &input)
{
    return { input,
             args.path("library"),
             args.path("script-table"),
             args.path("constants"),
             args.path("charmap"),
             args.defines,
             args.include_dirs,
             args.path("dep-target") };
}
std::string ir_comment(const Script &script, const Charmap *map)
{
    return "/* Script instructions and strings (IR):\n" + format_ir(script, 1, map) + "*/\n";
}

void write_source_map(const fs::path &path, const NamedScript &script,
                      const ConstScope &scope, const Charmap *map,
                      const std::vector<CodeSource> &locations, const Preprocessed &source,
                      std::size_t version)
{
    const auto type_name = [](const ValueType &type) -> std::string
    {
        switch (type.kind)
        {
            case ValueType::Undefined: return "void";
            case ValueType::Integer: return "int";
            case ValueType::String: return "const char*";
            case ValueType::User: return type.name;
        }
        throw std::runtime_error("invalid callable type");
    };
    std::ostringstream out;
    out << "FOMTSCRIPT-SOURCE-MAP\t" << version << '\t' << script.id << '\t' << script.name << '\n';
    if (version == 2)
        for (std::size_t id = 0; id < source.locations.files.size(); ++id)
        {
            out << "file\t" << id << '\t';
            for (unsigned char ch : source.locations.files[id].generic_u8string())
                out << hex(ch, 2);
            out << '\n';
        }
    for (const auto &location : locations)
    {
        const auto origin = source.locations.at(location.line);
        if (!origin.line || (version == 1 && origin.file != 0))
            continue;
        out << "code\t" << location.pc << '\t';
        if (version == 2)
            out << origin.file << '\t';
        out << origin.line;
        if (location.condition_start != SIZE_MAX)
            out << '\t' << location.condition_start << '\t' << location.jump_on_true;
        out << '\n';
    }
    if (version == 2)
    {
        for (std::size_t slot = 0; slot < script.text_lines.size(); ++slot)
        {
            const auto origin = source.locations.at(script.text_lines[slot]);
            if (origin.line)
                out << "text-source\t" << slot << '\t' << origin.file << '\t' << origin.line << '\n';
        }
        for (const auto &include : source.includes)
            out << "include\t" << include.from.file << '\t' << include.from.line << '\t'
                << include.file << '\n';
    }
    for (const auto &entry : scope.callables)
    {
        const auto &call = entry.second;
        out << "call\t" << call.id << '\t' << entry.first << '\t' << call.is_function() << '\t';
        for (const auto &type : call.parameters)
            out << (type.kind == ValueType::String ? 's' : 'i');
        out << '\t' << type_name(call.return_type);
        for (const auto &type : call.parameters)
            out << '\t' << type_name(type);
        out << '\n';
    }
    for (const auto &entry : scope.constants)
        if (entry.first.compare(0, 4, "VAR_") == 0 ||
            entry.first.compare(0, 10, "AUDIO_BGM_") == 0)
            if (const auto *value = std::get_if<Integer>(&entry.second))
                out << (entry.first.compare(0, 4, "VAR_") == 0 ? "var\t" : "bgm\t")
                    << *value << '\t' << entry.first << '\n';
    for (std::size_t id = 0; id < script.script.strings.size(); ++id)
    {
        const auto &bytes = script.script.strings[id];
        out << "text\t" << id << '\t';
        for (std::size_t at = 0; at < bytes.size();)
        {
            std::string text;
            const auto decoded = map ? map->decode_one(bytes, at) : std::nullopt;
            if (decoded)
            {
                text = decoded->second;
                at += decoded->first;
            }
            else
                text = "{0x" + hex(bytes[at++], 2) + "}";
            for (unsigned char ch : text)
                out << hex(ch, 2);
        }
        out << '\n';
    }
    if (path == fs::path("-"))
        std::cerr << out.str();
    else
        write_text(path, out.str());
}

void compile(const Arguments &args)
{
    if (args.positional.size() > 1)
        throw std::runtime_error("compile accepts one source file or stdin");
    fs::path path;
    std::string source;
    if (args.positional.empty())
        source = std::string((std::istreambuf_iterator<char>(std::cin)), {});
    else
    {
        path = fs::u8path(args.positional[0]);
        source = read_text(path);
    }
    std::optional<Charmap> map;
    const auto source_map = args.path("source-map");
    const auto map_version = args.number("source-map-version");
    if (source_map && (!args.flag("script-c") || !args.flag("binary")))
        throw std::runtime_error("--source-map requires --script-c --binary");
    if (map_version && (!source_map || (*map_version != 1 && *map_version != 2)))
        throw std::runtime_error("--source-map-version requires --source-map and must be 1 or 2");
    std::optional<PreparedSource> prepared;
    std::vector<NamedScript> scripts;
    if (args.flag("script-c"))
    {
        prepared = prepare_source(request(args, path), source);
        map = std::move(prepared->charmap);
        const auto &table = prepared->table;
        scripts = parse_script_c(prepared->source, prepared->scope, table ? &*table : nullptr,
                               map ? &*map : nullptr);
    }
    else
    {
        map = charmap(args, options(args.defines));
        ConstScope scope;
        if (auto library = args.path("library"))
            scope = parse_legacy(read_text(*library), map ? &*map : nullptr, {}, false).scope;
        scripts = parse_legacy(source, map ? &*map : nullptr, scope).scripts;
    }
    if (args.flag("binary"))
    {
        if (scripts.size() != 1)
            throw std::runtime_error("binary output requires exactly one script");
        std::vector<CodeSource> locations;
        const auto bytes = encode_script(scripts[0].script, source_map ? &locations : nullptr);
        if (source_map)
            write_source_map(*source_map, scripts[0], prepared->scope, map ? &*map : nullptr,
                             locations, prepared->source, map_version.value_or(1));
        output(args, bytes);
        return;
    }
    std::ostringstream out;
    for (auto &script : scripts)
    {
        auto bytes = encode_script(script.script);
        if (args.flag("print-ir"))
            out << ir_comment(script.script, map ? &*map : nullptr) << '\n';
        out << "// " << script.name << ": length of " << bytes.size()
            << " bytes (+ padding)\nunsigned int const " << script.name << "[] = {";
        for (std::size_t i = 0; i < bytes.size(); i += 4)
        {
            std::uint32_t value = 0;
            for (unsigned n = 0; n < 4 && i + n < bytes.size(); ++n)
                value |= std::uint32_t(bytes[i + n]) << (8 * n);
            if ((i / 4) % 8 == 0)
                out << "\n   ";
            out << " 0x" << hex(value, 8) << ',';
        }
        out << "\n};\n";
    }
    output(args, out.str());
}
bool interactive()
{
#ifdef _WIN32
    return _isatty(_fileno(stdin)) != 0;
#else
    return isatty(STDIN_FILENO) != 0;
#endif
}
void confirm(const std::string &message, bool force)
{
    if (force)
        return;
    if (!interactive())
        throw std::runtime_error(message +
                                 "; confirmation requires an interactive terminal or --force");
    std::cerr << message << " [y/N] ";
    std::string answer;
    std::getline(std::cin, answer);
    std::transform(answer.begin(),
                   answer.end(),
                   answer.begin(),
                   [](unsigned char c) { return char(std::tolower(c)); });
    if (answer != "y" && answer != "yes")
        throw std::runtime_error("cancelled");
}
void import_rom(const Arguments &args)
{
    if (args.positional.size() != 2 || !args.path("output"))
        throw std::runtime_error("import requires input ROM, source and -o output ROM");
    auto input = fs::u8path(args.positional[0]), source = fs::u8path(args.positional[1]),
         destination = *args.path("output");
    bool directory = fs::is_directory(source);
    auto id = args.number("script-id");
    if (directory == id.has_value())
        throw std::runtime_error(
            "import requires a directory without --script-id or one source file with --script-id");
    if (fs::exists(destination) && fs::equivalent(input, destination))
        throw std::runtime_error("input and output ROM must be different files");
    auto table = args.number("pointer-table"), count = args.number("pointer-count");
    if (table.has_value() != count.has_value())
        throw std::runtime_error("--pointer-table and --pointer-count must be specified together");
    auto compiled = compile_sources(request(args, source));
    auto rom = read_binary(input);
    auto native = identify_rom(rom);
    if (!native || native->target != compiled.target)
        throw std::runtime_error("source target differs from ROM header");
    auto aligned_offset = [](std::size_t value)
    {
        auto offset = normalize_rom_offset(value);
        if (offset % 4)
            throw std::runtime_error("import addresses must be aligned to four bytes");
        return offset;
    };
    auto layout = resolve_script_layout(rom,
                                        table ? std::optional<std::pair<std::size_t, std::size_t>>(
                                                    { aligned_offset(*table), *count })
                                              : std::nullopt);
    auto address = args.number("address"), relocated = args.number("relocate-pointer-table");
    if (address)
        address = aligned_offset(*address);
    if (relocated)
        relocated = aligned_offset(*relocated);
    std::vector<std::string> warnings;
    auto planned = rom;
    auto warn = [&](Range range, const std::string &label)
    {
        if (auto occupied = range_occupancy(rom, range))
            warnings.push_back(label + " contains data at 0x" + hex(occupied->first, 8));
    };
    if (id)
    {
        if (relocated)
            throw std::runtime_error("single-script import cannot relocate the pointer table");
        auto script = compiled.scripts.find(*id);
        if (compiled.scripts.size() != 1 || script == compiled.scripts.end())
            throw std::runtime_error("source must define exactly the requested script ID");
        auto written = address
                           ? write_single_script_at(planned, layout, *id, script->second, *address)
                           : write_single_script_in_place(planned, layout, *id, script->second);
        if (address)
            warn(written, "script destination");
        std::cout << "Script " << *id << " write: 0x" << hex(written.start, 8) << "..0x"
                  << hex(written.end, 8) << '\n';
    }
    else
    {
        if (!layout.metadata_present && !relocated)
            layout.slot_count = infer_pointer_count(rom, layout);
        if (relocated && *relocated == layout.pointer_table_offset &&
            compiled.table.slots.size() != layout.slot_count)
            throw std::runtime_error("an expanded pointer table must use a new address");
        std::vector<std::optional<Bytes>> slots(compiled.table.slots.size());
        for (auto &script : compiled.scripts)
            slots.at(script.first) = script.second;
        auto packed = PackedScripts::from_slots(slots);
        if (!address)
        {
            if (!layout.script_area)
                throw std::runtime_error("scripts are not contiguous; specify a new --address");
            if (packed.bytes.size() > layout.script_area->size())
                throw std::runtime_error(
                    "compiled scripts exceed the original area; specify a new --address");
            address = layout.script_area->start;
        }
        if (!relocated && slots.size() > layout.slot_count)
        {
            Range extension{ layout.pointer_table_offset + layout.slot_count * 4,
                             layout.pointer_table_offset + slots.size() * 4 };
            if (auto conflict = pointer_extension_conflict(rom, extension))
            {
                auto message = "pointer-table extension would overwrite non-pointer data at 0x" +
                               hex(conflict->first, 8);
                if (!args.flag("force") && !args.flag("dry-run"))
                    throw std::runtime_error(message + "; use --force to authorize this range");
                warnings.push_back(message);
            }
        }
        auto written = write_packed_scripts(planned, layout, packed, *address, relocated);
        if (args.number("address"))
            warn(written.first, "packed script destination");
        if (relocated)
            warn(written.second, "pointer-table destination");
        std::cout << "Packed scripts: " << slots.size() << " slots, 0x"
                  << hex(written.first.start, 8) << "..0x" << hex(written.first.end, 8)
                  << "\nPointer table: 0x" << hex(written.second.start, 8) << "..0x"
                  << hex(written.second.end, 8) << '\n';
    }
    for (auto &warning : warnings)
        std::cerr << "warning: " << warning << '\n';
    if (!warnings.empty() && !args.flag("dry-run"))
        confirm("Continue with these occupied destinations?", args.flag("force"));
    if (args.flag("dry-run"))
    {
        std::cout << "Dry run complete; no ROM written.\n";
        return;
    }
    if (fs::exists(destination))
        confirm("Output ROM already exists. Overwrite?", args.flag("force"));
    write_rom_atomically(destination, planned);
    std::cout << "Wrote ROM copy: " << destination.u8string() << '\n';
}

ConstScope generic_scope(const ConstScope &source, bool keep_names)
{
    ConstScope result;
    for (auto &entry : source.callables)
    {
        auto callable = entry.second;
        for (auto &type : callable.parameters)
            if (type.kind == ValueType::User)
                type = ValueType::Integer;
        if (callable.return_type.kind == ValueType::User)
            callable.return_type = ValueType::Integer;
        auto name = keep_names ? entry.first
                               : (callable.is_function() ? "func_" : "proc_") +
                                     std::to_string(callable.id);
        result.callables[name] = std::move(callable);
    }
    return result;
}
std::string callable_header(const ConstScope &scope)
{
    std::map<std::uint32_t, std::pair<std::string, Callable>> calls;
    for (auto &entry : scope.callables)
        calls[entry.second.id] = entry;
    std::string out = "script_callable_table\n{\n";
    if (!calls.empty())
        for (std::uint64_t id = 0; id <= calls.rbegin()->first; ++id)
        {
            auto found = calls.find(std::uint32_t(id));
            out += "    " + (found == calls.end() ? "NULL" : found->second.first) + ",\n";
        }
    out += "};\n\n";
    for (auto &entry : calls)
    {
        auto &call = entry.second.second;
        out += (call.is_function() ? "int " : "void ") + entry.second.first + "(";
        if (call.parameters.empty())
            out += "void";
        for (std::size_t i = 0; i < call.parameters.size(); ++i)
        {
            if (i)
                out += ", ";
            out += (call.parameters[i].kind == ValueType::String ? "const char *" : "int ") +
                   std::string("arg_") + std::to_string(i);
        }
        out += ");\n";
    }
    return out;
}
// Package only the headers used by this target. Preserve include spelling
// even when the original file was located through a command-line search path.
void collect_headers(std::map<fs::path, fs::path> &files, const HeaderNames &names,
                     const Preprocessed &source)
{
    std::vector<fs::path> paths(source.locations.files.size());
    // A parent is recorded after all its children by the preprocessor.
    for (auto it = source.includes.rbegin(); it != source.includes.rend(); ++it)
    {
        auto path = (paths[it->from.file].parent_path() / it->spelling).lexically_normal();
        if (it->spelling.has_root_path() || path.empty() || *path.begin() == ".." ||
            path == names.constants || path == names.callables || path == names.scripts)
            throw std::runtime_error("cannot package include: " + it->spelling.generic_u8string());
        paths[it->file] = path;
        const auto &input = source.locations.files[it->file];
        auto existing = files.emplace(path, input);
        if (!existing.second && !fs::equivalent(existing.first->second, input))
            throw std::runtime_error("conflicting exported headers: " + path.generic_u8string());
    }
}

struct DecompileEntry
{
    std::size_t id;
    std::optional<Script> script;
};
void decompile(const Arguments &args)
{
    if (args.positional.empty() || args.positional.size() > 2)
        throw std::runtime_error("decompile requires input and optionally a callable library");
    auto bytes = read_binary(fs::u8path(args.positional[0]));
    auto native = identify_rom(bytes);
    auto opts = options(args.defines);
    if (native)
        define_target(opts, native->target);
    auto target = selected_target(opts);
    if (args.flag("script-c") && !target)
        throw std::runtime_error(
            "FoMTScript C export requires a game and region or a recognized ROM header");
    auto names = header_names(target ? *target : "");
    auto map = charmap(args, opts);
    auto library = args.path("library"), constants = args.path("constants");
    auto symbols_path = args.path("symbols");
    if (args.positional.size() == 2)
    {
        if (library)
            throw std::runtime_error("supply the callable library only once");
        library = fs::u8path(args.positional[1]);
    }
    if (!library && (constants || symbols_path))
        throw std::runtime_error("decompile requires --library when using --constants or --symbols");
    ConstScope scope;
    std::string library_source, constant_source;
    std::optional<Preprocessed> constant_headers, callable_headers;
    if (constants)
    {
        constant_source = read_text(*constants);
        constant_headers = preprocess_file(constant_source, *constants, opts, { args.include_dirs, {} });
        scope = parse_constant_header(*constant_headers);
    }
    if (library)
    {
        library_source = read_text(*library);
        if (library_source.find("script_callable_table") != std::string::npos ||
            library_source.find("#include") != std::string::npos)
        {
            callable_headers = preprocess_file(library_source, *library, opts, { args.include_dirs, {} });
            scope = parse_callable_table(*callable_headers, scope).scope;
        }
        else
            scope = parse_legacy(library_source, map ? &*map : nullptr, scope, false).scope;
    }
    if (!constants)
        scope = generic_scope(scope, args.flag("script-c"));

    std::optional<ScriptSymbols> symbols;
    std::optional<ScriptTable> named_table;
    auto script_table = args.path("script-table");
    if (symbols_path)
    {
        symbols = parse_text_name_table(preprocess_file(
            read_text(*symbols_path), *symbols_path, opts, { args.include_dirs, {} }));
        named_table = symbols->script_table();
    }
    if (script_table)
        named_table = parse_script_table(preprocess_file(
            read_text(*script_table), *script_table, opts, { args.include_dirs, {} }));
    if (named_table)
        named_table->add_constants(scope);
    auto table = args.number("pointer-table"), count = args.number("pointer-count"),
         offset = args.number("offset"), id = args.number("script-id");
    if (table.has_value() != count.has_value())
        throw std::runtime_error("--pointer-table and --pointer-count must be supplied together");
    if (offset && (id || table || args.flag("all")))
        throw std::runtime_error("--offset cannot be combined with table selection or --all");
    if (args.flag("all") && id)
        throw std::runtime_error("--all cannot be combined with --script-id");
    auto destination = args.path("output");
    const bool split_text = args.flag("split-text");
    if (split_text && (!args.flag("script-c") || !destination || scope.callables.empty()))
        throw std::runtime_error("--split-text requires --script-c, -o and a callable library");
    if (args.flag("all") && !destination)
        throw std::runtime_error("--all requires -o output-directory");
    const auto script_name = [&](std::size_t slot)
    {
        auto number = std::to_string(slot);
        if (!destination || !args.flag("script-c"))
            return "script_" + number;
        if (number.size() < 4)
            number.insert(0, 4 - number.size(), '0');
        return "EventScript_" + number;
    };
    std::vector<DecompileEntry> entries;
    ScriptTable output_table;
    if (args.flag("all") || id)
    {
        auto layout =
            resolve_script_layout(bytes,
                                  table ? std::optional<std::pair<std::size_t, std::size_t>>(
                                              { normalize_rom_offset(*table), *count })
                                        : std::nullopt);
        if (named_table)
        {
            if (named_table->slots.size() != layout.scripts.size())
                throw std::runtime_error("original symbol table and ROM slot counts differ; use "
                                         "neutral export for this modification");
            for (std::size_t i = 0; i < layout.scripts.size(); ++i)
                if (named_table->slots[i].has_value() != layout.scripts[i].has_value())
                    throw std::runtime_error("original symbols and ROM have different NULL slots");
        }
        for (std::size_t i = 0; i < layout.scripts.size(); ++i)
        {
            auto &where = layout.scripts[i];
            output_table.slots.push_back(
                where ? std::optional<std::string>(named_table ? *named_table->slots[i]
                                                               : script_name(i))
                      : std::nullopt);
            if (id && *id != i)
                continue;
            if (!where)
            {
                entries.push_back({ i, std::nullopt });
                continue;
            }
            Bytes riff(bytes.begin() + where->offset,
                       bytes.begin() + where->offset + where->riff_length);
            Bytes backing(bytes.begin() + where->offset, bytes.end());
            entries.push_back({ i, decode_script(riff, backing) });
        }
        if (id && *id >= layout.scripts.size())
            throw std::runtime_error("script ID is outside the pointer table");
    }
    else
    {
        auto at = offset ? normalize_rom_offset(*offset) : 0;
        if (at > bytes.size())
            throw std::runtime_error("offset is outside input");
        Bytes backing(bytes.begin() + at, bytes.end());
        entries.push_back({ 0, decode_script(backing) });
        output_table.slots.push_back(script_name(0));
    }
    fs::path root, script_dir;
    if (destination)
    {
        root = args.flag("all") ? *destination : destination->parent_path();
        if (root.empty())
            root = ".";
        script_dir = args.flag("all") && args.flag("script-c") ? root / "script" : root;
        fs::create_directories(script_dir);
    }
    const auto include = [&](const fs::path &file)
    {
        return "#include \"" + file.lexically_relative(script_dir).generic_u8string() + "\"\n";
    };
    bool raw = scope.callables.empty();
    std::string includes;
    if (args.flag("script-c"))
    {
        auto split = target->find('_');
        includes = "#define GAME_" + target->substr(0, split) + "\n#define ROM_REGION_" +
                   target->substr(split + 1) + "\n";
        if (destination)
        {
            auto headers = root / "include";
            fs::create_directories(headers);
            std::map<fs::path, fs::path> files;
            if (constant_headers)
                collect_headers(files, names, *constant_headers);
            if (constant_headers && callable_headers)
                collect_headers(files, names, *callable_headers);
            for (const auto &[name, input] : files)
            {
                auto output = headers / name;
                fs::create_directories(output.parent_path());
                write_text(output, read_text(input));
            }
            write_text(headers / names.constants,
                       constants ? constant_source
                                 : "/* Neutral export has no original named constants. */\n");
            write_text(headers / names.callables,
                       constant_headers && callable_headers ? library_source : callable_header(scope));
            write_text(headers / names.scripts, render_script_table(output_table));
            includes += include(headers / names.constants);
            includes += include(headers / names.callables);
            includes += include(headers / names.scripts) + "\n";
        }
        else if (constants || library || script_table)
        {
            if (constants)
                includes += "#include \"" + assembler_path(*constants) + "\"\n";
            if (library)
                includes += "#include \"" + assembler_path(*library) + "\"\n";
            if (script_table)
                includes += "#include \"" + assembler_path(*script_table) + "\"\n";
            includes += '\n';
        }
    }
    else if (constants && library)
        includes = "#include \"" + assembler_path(*library) + "\"\n\n";
    for (auto &entry : entries)
    {
        const auto name = output_table.slots[entry.id].value_or(script_name(entry.id));
        std::string text = includes;
        if (!entry.script)
            text += "/* Script slot " + std::to_string(entry.id) + " is NULL. */\n";
        else if (raw)
        {
            if (args.flag("script-c"))
            {
                if (!destination)
                    text += "script(" + std::to_string(entry.id) + ") ";
                text += "void " + name + "(void)\n{\n    script_ir\n    {\n";
            }
            else
                text += "script " + std::to_string(entry.id) + " " + name + "\n{\n    ir\n    {\n";
            text += format_ir(*entry.script, 2, map ? &*map : nullptr) + "    }\n}\n";
        }
        else
        {
            std::vector<std::optional<std::string>> text_names;
            std::map<std::string, ValueType> local_types;
            if (symbols && entry.id < symbols->slots.size() && symbols->slots[entry.id])
            {
                auto &symbol = *symbols->slots[entry.id];
                for (auto &name : symbol.texts)
                    text_names.push_back(name);
                // Text and script names stand alone. Local type hints use the constant domains.
                if (constants)
                {
                    for (const auto &local : symbol.local_types)
                    {
                        if (!scope.user_types.count(local.second))
                            throw std::runtime_error("symbol metadata references unknown local type");
                        local_types[local.first] = ValueType(local.second);
                    }
                }
            }
            auto body = decompile_script(*entry.script, scope, name, text_names, local_types);
            if (args.flag("script-c"))
            {
                std::string table;
                auto code = format_script_c(name, body, map ? &*map : nullptr,
                                          destination ? std::nullopt
                                                      : std::optional<Integer>(Integer(entry.id)),
                                          split_text ? &table : nullptr);
                if (!table.empty())
                {
                    auto header = root / "text" / (name + ".h");
                    fs::create_directories(header.parent_path());
                    write_text(header, table);
                    text += include(header) + "\n";
                }
                text += code;
            }
            else
                text += format_legacy(Integer(entry.id), name, body, map ? &*map : nullptr);
        }
        if (entry.script && args.flag("print-ir"))
            text += '\n' + ir_comment(*entry.script, map ? &*map : nullptr);
        if (args.flag("all"))
            write_text(script_dir / (name + (args.flag("script-c") ? ".script.c" : ".script")), text);
        else
            output(args, text);
    }
}

int run(const std::vector<std::string> &input)
{
    auto args = arguments(input);
    if (args.flag("version"))
    {
        std::cout << "fomtscript 0.2.0 (C++17)\n";
        return 0;
    }
    if (args.command.empty() || args.flag("help"))
    {
        help();
        return 0;
    }
    if (args.command == "generate-script-table")
    {
        if (args.positional.size() != 3)
            throw std::runtime_error("generate-script-table requires SYMBOLS GAME_REGION OUTPUT");
        Options opts;
        define_target(opts, args.positional[1]);
        auto symbols = parse_text_name_table(read_text(fs::u8path(args.positional[0])), opts);
        write_text(fs::u8path(args.positional[2]),
                   render_script_table(symbols.script_table(), false));
    }
    else if (args.command == "generate-symbols")
    {
        if (args.positional.size() != 7)
            throw std::runtime_error(
                "generate-symbols requires six ROM paths and OUTPUT_DIRECTORY");
        std::vector<fs::path> roms;
        for (std::size_t i = 0; i < 6; ++i)
            roms.push_back(fs::u8path(args.positional[i]));
        generate_symbol_tables(roms, fs::u8path(args.positional[6]));
    }
    else if (args.command == "analyse-callable-shapes")
    {
        if (args.positional.size() != 1)
            throw std::runtime_error("analyse-callable-shapes requires one input ROM");
        output(args, analyse_callable_shapes(read_binary(fs::u8path(args.positional[0]))));
    }
    else if (args.command == "compile")
        compile(args);
    else if (args.command == "import")
        import_rom(args);
    else if (args.command == "bundle")
    {
        if (args.positional.size() != 1 || !args.path("output"))
            throw std::runtime_error("bundle requires source directory and -o output directory");
        auto layout = args.values.count("layout") ? args.values.at("layout") : "packed";
        if (layout != "packed" && layout != "split")
            throw std::runtime_error("bundle layout must be packed or split");
        bundle(
            request(args, fs::u8path(args.positional[0])), *args.path("output"), layout == "split");
    }
    else if (args.command == "decompile")
        decompile(args);
    else
        throw std::runtime_error("unknown command: " + args.command);
    return 0;
}

} // namespace
} // namespace fomtscript

int main(int argc, char **argv)
{
    try
    {
        std::vector<std::string> input;
#ifdef _WIN32
        int count = 0;
        auto wide = CommandLineToArgvW(GetCommandLineW(), &count);
        if (!wide)
            throw std::runtime_error("cannot decode Windows command line");
        try
        {
            for (int i = 0; i < count; ++i)
            {
                auto length = WideCharToMultiByte(
                    CP_UTF8, WC_ERR_INVALID_CHARS, wide[i], -1, nullptr, 0, nullptr, nullptr);
                if (!length)
                    throw std::runtime_error("invalid Unicode command-line argument");
                std::string text(std::size_t(length), '\0');
                WideCharToMultiByte(CP_UTF8,
                                    WC_ERR_INVALID_CHARS,
                                    wide[i],
                                    -1,
                                    text.data(),
                                    length,
                                    nullptr,
                                    nullptr);
                text.pop_back();
                input.push_back(std::move(text));
            }
        }
        catch (...)
        {
            LocalFree(wide);
            throw;
        }
        LocalFree(wide);
        (void)argc;
        (void)argv;
#else
        for (int i = 0; i < argc; ++i)
            input.emplace_back(argv[i]);
#endif
        return fomtscript::run(input);
    }
    catch (const std::exception &error)
    {
        std::cerr << "error: " << error.what() << '\n';
        return 1;
    }
}
