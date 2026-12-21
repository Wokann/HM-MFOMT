#ifndef FOMTSCRIPT_DRIVER_HH
#define FOMTSCRIPT_DRIVER_HH

#include "io.hh"
#include "script_c.hh"

namespace fomtscript
{

struct SourceRequest
{
    fs::path input;
    std::optional<fs::path> library, script_table, constants, charmap;
    std::vector<std::string> defines;
    std::vector<fs::path> include_dirs;
    std::optional<fs::path> dep_target;
};
struct PreparedSource
{
    Preprocessed source;
    ConstScope scope;
    std::optional<ScriptTable> table;
    std::optional<Charmap> charmap;
};
struct CompiledSources
{
    std::string target;
    ScriptTable table;
    std::map<std::size_t, Bytes> scripts;
    std::map<std::size_t, std::vector<std::string>> text_names;
    std::vector<fs::path> dependencies;
};
struct HeaderNames
{
    std::string constants, callables, scripts;
};

Options source_options(const std::vector<std::string> &defines, std::string_view source);
void define_target(Options &options, const std::string &target);
std::optional<std::string> selected_target(const Options &options);
HeaderNames header_names(std::string_view target);
PreparedSource prepare_source(const SourceRequest &request, std::string_view source);
CompiledSources compile_sources(const SourceRequest &request);
void bundle(const SourceRequest &request, const fs::path &output, bool split);
std::string render_script_table(const ScriptTable &table, bool guarded = true);

} // namespace fomtscript
#endif
