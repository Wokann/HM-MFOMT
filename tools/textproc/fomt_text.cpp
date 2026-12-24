#include <algorithm>
#include <cctype>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

using Bytes = std::vector<std::uint8_t>;

std::string Trim(const std::string &value)
{
    const auto first = value.find_first_not_of(" \t");
    if (first == std::string::npos)
        return "";

    const auto last = value.find_last_not_of(" \t");
    return value.substr(first, last - first + 1);
}

bool IsHexDigit(char value)
{
    return std::isxdigit(static_cast<unsigned char>(value)) != 0;
}

std::uint8_t ParseHexByte(char high, char low)
{
    const std::string text{high, low};
    return static_cast<std::uint8_t>(std::stoul(text, nullptr, 16));
}

std::string HexByte(std::uint8_t value)
{
    static constexpr char kDigits[] = "0123456789ABCDEF";
    std::string result = "00";
    result[0] = kDigits[value >> 4];
    result[1] = kDigits[value & 0x0F];
    return result;
}

std::string HexWord(std::uint16_t value)
{
    return HexByte(static_cast<std::uint8_t>(value >> 8))
        + HexByte(static_cast<std::uint8_t>(value));
}

std::string ReadTextFile(const std::filesystem::path &path)
{
    std::ifstream input(path, std::ios::binary);
    if (!input)
        throw std::runtime_error("cannot read '" + path.string() + "'");

    std::ostringstream buffer;
    buffer << input.rdbuf();
    return buffer.str();
}

Bytes ReadBinaryFile(const std::filesystem::path &path)
{
    std::ifstream input(path, std::ios::binary);
    if (!input)
        throw std::runtime_error("cannot read '" + path.string() + "'");

    return Bytes(std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>());
}

void EnsureParentDirectory(const std::filesystem::path &path)
{
    const auto parent = path.parent_path();
    if (!parent.empty())
        std::filesystem::create_directories(parent);
}

void WriteTextFile(const std::filesystem::path &path, const std::string &contents)
{
    EnsureParentDirectory(path);
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    if (!output)
        throw std::runtime_error("cannot write '" + path.string() + "'");
    output << contents;
    if (!output)
        throw std::runtime_error("cannot write '" + path.string() + "'");
}

void WriteBinaryFile(const std::filesystem::path &path, const Bytes &contents)
{
    EnsureParentDirectory(path);
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    if (!output)
        throw std::runtime_error("cannot write '" + path.string() + "'");
    output.write(reinterpret_cast<const char *>(contents.data()), static_cast<std::streamsize>(contents.size()));
    if (!output)
        throw std::runtime_error("cannot write '" + path.string() + "'");
}

bool IsMacroNameStart(char value)
{
    return value == '_' || std::isalpha(static_cast<unsigned char>(value)) != 0;
}

bool IsMacroNameContinue(char value)
{
    return value == '_' || std::isalnum(static_cast<unsigned char>(value)) != 0;
}

std::set<std::string> CharmapDefines(const std::string &region)
{
    std::string normalized;
    normalized.reserve(region.size());
    for (char value : region)
        normalized += static_cast<char>(std::toupper(static_cast<unsigned char>(value)));

    if (normalized != "JP" && normalized != "US" && normalized != "EU" && normalized != "DE")
        throw std::runtime_error("unsupported charmap region '" + region
            + "'; expected JP, US, EU, or DE");
    return { "LANGUAGE_" + normalized, "ROM_REGION_" + normalized };
}

std::string LineError(std::size_t number, const std::string &message)
{
    return "line " + std::to_string(number) + ": " + message;
}

class CharmapConditionParser {
public:
    CharmapConditionParser(const std::string &source, const std::set<std::string> &defines,
        std::size_t line_number)
        : source_(source), defines_(defines), line_number_(line_number)
    {
    }

    bool Parse()
    {
        const bool value = ParseOr();
        SkipWhitespace();
        if (offset_ != source_.size())
            throw std::runtime_error(LineError(line_number_, "unexpected condition text '"
                + source_.substr(offset_) + "'"));
        return value;
    }

private:
    bool ParseOr()
    {
        bool value = ParseAnd();
        while (Consume("||")) {
            const bool right = ParseAnd();
            value = value || right;
        }
        return value;
    }

    bool ParseAnd()
    {
        bool value = ParseUnary();
        while (Consume("&&")) {
            const bool right = ParseUnary();
            value = value && right;
        }
        return value;
    }

    bool ParseUnary()
    {
        if (Consume("!"))
            return !ParseUnary();
        if (Consume("(")) {
            const bool value = ParseOr();
            if (!Consume(")"))
                throw std::runtime_error(LineError(line_number_, "missing ')' in condition"));
            return value;
        }
        if (ConsumeWord("defined")) {
            const bool parenthesized = Consume("(");
            const std::string name = ParseMacroName();
            if (parenthesized && !Consume(")"))
                throw std::runtime_error(LineError(line_number_, "missing ')' after defined"));
            return defines_.count(name) != 0;
        }
        return defines_.count(ParseMacroName()) != 0;
    }

    std::string ParseMacroName()
    {
        SkipWhitespace();
        if (offset_ == source_.size() || !IsMacroNameStart(source_[offset_]))
            throw std::runtime_error(LineError(line_number_, "expected macro name"));
        const std::size_t start = offset_++;
        while (offset_ < source_.size() && IsMacroNameContinue(source_[offset_]))
            ++offset_;
        return source_.substr(start, offset_ - start);
    }

    bool Consume(const std::string_view token)
    {
        SkipWhitespace();
        if (source_.compare(offset_, token.size(), token) != 0)
            return false;
        offset_ += token.size();
        return true;
    }

    bool ConsumeWord(const std::string_view token)
    {
        SkipWhitespace();
        if (source_.compare(offset_, token.size(), token) != 0)
            return false;
        const std::size_t after = offset_ + token.size();
        if (after < source_.size() && IsMacroNameContinue(source_[after]))
            return false;
        offset_ = after;
        return true;
    }

    void SkipWhitespace()
    {
        while (offset_ < source_.size()
            && std::isspace(static_cast<unsigned char>(source_[offset_])) != 0)
            ++offset_;
    }

    const std::string &source_;
    const std::set<std::string> &defines_;
    std::size_t line_number_;
    std::size_t offset_ = 0;
};

enum class CharmapDirective {
    None,
    If,
    Ifdef,
    Ifndef,
    Elif,
    Else,
    Endif,
};

CharmapDirective ReadCharmapDirective(const std::string &trimmed, std::string *arguments)
{
    if (trimmed.empty() || trimmed.front() != '#')
        return CharmapDirective::None;

    std::size_t at = 1;
    while (at < trimmed.size() && (trimmed[at] == ' ' || trimmed[at] == '\t'))
        ++at;
    const std::size_t start = at;
    while (at < trimmed.size() && std::isalpha(static_cast<unsigned char>(trimmed[at])) != 0)
        ++at;
    const std::string name = trimmed.substr(start, at - start);
    *arguments = Trim(trimmed.substr(at));

    if (name == "if")
        return CharmapDirective::If;
    if (name == "ifdef")
        return CharmapDirective::Ifdef;
    if (name == "ifndef")
        return CharmapDirective::Ifndef;
    if (name == "elif")
        return CharmapDirective::Elif;
    if (name == "else")
        return CharmapDirective::Else;
    if (name == "endif")
        return CharmapDirective::Endif;
    return CharmapDirective::None;
}

struct CharmapConditional {
    std::size_t line_number;
    bool parent_active;
    bool branch_taken;
    bool active;
    bool saw_else;
};

class Charmap {
public:
    static Charmap Parse(const std::string &source,
        const std::set<std::string> &defines = {})
    {
        Charmap result;
        std::istringstream lines(source);
        std::string line;
        std::size_t line_number = 0;
        std::vector<CharmapConditional> conditionals;

        while (std::getline(lines, line)) {
            ++line_number;
            if (!line.empty() && line.back() == '\r')
                line.pop_back();

            const std::string trimmed = Trim(line);
            const bool parent_active = conditionals.empty() || conditionals.back().active;
            std::string arguments;
            const CharmapDirective directive = ReadCharmapDirective(trimmed, &arguments);
            if (directive != CharmapDirective::None) {
                switch (directive) {
                case CharmapDirective::If: {
                    const bool condition = CharmapConditionParser(arguments, defines, line_number).Parse();
                    conditionals.push_back({ line_number, parent_active, condition,
                        parent_active && condition, false });
                    break;
                }
                case CharmapDirective::Ifdef:
                case CharmapDirective::Ifndef: {
                    if (arguments.empty() || !IsMacroNameStart(arguments.front())
                        || !std::all_of(arguments.begin() + 1, arguments.end(), IsMacroNameContinue)) {
                        throw std::runtime_error(LineError(line_number, "expected macro name"));
                    }
                    const bool condition = (defines.count(arguments) != 0)
                        == (directive == CharmapDirective::Ifdef);
                    conditionals.push_back({ line_number, parent_active, condition,
                        parent_active && condition, false });
                    break;
                }
                case CharmapDirective::Elif: {
                    if (conditionals.empty())
                        throw std::runtime_error(LineError(line_number, "unmatched #elif"));
                    CharmapConditional &conditional = conditionals.back();
                    if (conditional.saw_else)
                        throw std::runtime_error(LineError(line_number, "#elif after #else"));
                    const bool condition = CharmapConditionParser(arguments, defines, line_number).Parse();
                    conditional.active = conditional.parent_active && !conditional.branch_taken && condition;
                    conditional.branch_taken = conditional.branch_taken || condition;
                    break;
                }
                case CharmapDirective::Else: {
                    if (!arguments.empty())
                        throw std::runtime_error(LineError(line_number, "#else does not take arguments"));
                    if (conditionals.empty())
                        throw std::runtime_error(LineError(line_number, "unmatched #else"));
                    CharmapConditional &conditional = conditionals.back();
                    if (conditional.saw_else)
                        throw std::runtime_error(LineError(line_number, "duplicate #else"));
                    conditional.saw_else = true;
                    conditional.active = conditional.parent_active && !conditional.branch_taken;
                    conditional.branch_taken = true;
                    break;
                }
                case CharmapDirective::Endif:
                    if (!arguments.empty())
                        throw std::runtime_error(LineError(line_number, "#endif does not take arguments"));
                    if (conditionals.empty())
                        throw std::runtime_error(LineError(line_number, "unmatched #endif"));
                    conditionals.pop_back();
                    break;
                case CharmapDirective::None:
                    break;
                }
                continue;
            }
            if (!parent_active || trimmed.empty() || trimmed.front() == '#')
                continue;

            const auto equals = line.find('=');
            if (equals == std::string::npos)
                throw std::runtime_error(LineError(line_number, "expected HEX=TEXT"));

            const std::string hex = Trim(line.substr(0, equals));
            const std::string text = line.substr(equals + 1);
            if (hex.empty() || hex.size() % 2 != 0
                || !std::all_of(hex.begin(), hex.end(), IsHexDigit)) {
                throw std::runtime_error(LineError(line_number, "invalid hexadecimal byte sequence '" + hex + "'"));
            }

            // Character maps use an empty right-hand side for unassigned slots.
            if (text.empty())
                continue;

            Bytes bytes;
            bytes.reserve(hex.size() / 2);
            for (std::size_t at = 0; at < hex.size(); at += 2)
                bytes.push_back(ParseHexByte(hex[at], hex[at + 1]));

            if (std::find(bytes.begin(), bytes.end(), 0) != bytes.end()) {
                throw std::runtime_error(LineError(
                    line_number, "00 is reserved for the FOMT string terminator"));
            }
            if (result.decode_.count(bytes) != 0)
                throw std::runtime_error(LineError(line_number, "byte sequence '" + hex + "' is defined more than once"));

            result.max_bytes_ = std::max(result.max_bytes_, bytes.size());
            result.max_text_bytes_ = std::max(result.max_text_bytes_, text.size());
            if (bytes.size() > 1) {
                auto &lengths = result.multibyte_lengths_[bytes.front()];
                if (std::find(lengths.begin(), lengths.end(), bytes.size()) == lengths.end()) {
                    lengths.push_back(bytes.size());
                    std::sort(lengths.begin(), lengths.end());
                }
            }

            if (result.encode_.count(text) != 0)
                result.ambiguous_text_.insert(text);
            else
                result.encode_.emplace(text, bytes);
            result.decode_.emplace(std::move(bytes), text);
        }

        if (!conditionals.empty()) {
            throw std::runtime_error("unterminated conditional block opened on line "
                + std::to_string(conditionals.back().line_number));
        }

        if (result.decode_.empty())
            throw std::runtime_error("charmap does not contain any assigned entries");
        return result;
    }

    Bytes EncodeText(const std::string &source) const
    {
        Bytes output;
        std::size_t at = 0;
        while (at < source.size()) {
            if (source.compare(at, 2, "\\x") == 0) {
                if (at + 4 > source.size() || !IsHexDigit(source[at + 2]) || !IsHexDigit(source[at + 3])) {
                    throw std::runtime_error("malformed raw byte escape at byte " + std::to_string(at) + ": expected \\xNN");
                }
                const std::uint8_t byte = ParseHexByte(source[at + 2], source[at + 3]);
                output.push_back(byte);
                at += 4;
                continue;
            }

            const std::vector<std::uint8_t> *match = nullptr;
            std::size_t match_length = 0;
            for (const auto &[text, bytes] : encode_) {
                if (text.size() <= match_length || text.size() > source.size() - at)
                    continue;
                if (source.compare(at, text.size(), text) == 0) {
                    match = &bytes;
                    match_length = text.size();
                }
            }

            if (match == nullptr) {
                const std::size_t snippet_length = std::min<std::size_t>(4, source.size() - at);
                throw std::runtime_error(
                    "source text contains an unmapped sequence at byte " + std::to_string(at)
                    + ": '" + source.substr(at, snippet_length) + "'");
            }
            output.insert(output.end(), match->begin(), match->end());
            at += match_length;
        }
        return output;
    }

    std::vector<std::uint16_t> EncodeGlyphWords(const std::string &source) const
    {
        std::vector<std::uint16_t> output;
        std::size_t at = 0;
        while (at < source.size()) {
            if (source.compare(at, 2, "\\x") == 0) {
                if (at + 4 > source.size() || !IsHexDigit(source[at + 2]) || !IsHexDigit(source[at + 3])) {
                    throw std::runtime_error("malformed raw byte escape at byte " + std::to_string(at)
                        + ": expected \\xNN");
                }
                output.push_back(ParseHexByte(source[at + 2], source[at + 3]));
                at += 4;
                continue;
            }

            const std::vector<std::uint8_t> *match = nullptr;
            std::size_t match_length = 0;
            for (const auto &[text, bytes] : encode_) {
                if (text.size() <= match_length || text.size() > source.size() - at)
                    continue;
                if (source.compare(at, text.size(), text) == 0) {
                    match = &bytes;
                    match_length = text.size();
                }
            }

            if (match == nullptr) {
                const std::size_t snippet_length = std::min<std::size_t>(4, source.size() - at);
                throw std::runtime_error(
                    "source text contains an unmapped sequence at byte " + std::to_string(at)
                    + ": '" + source.substr(at, snippet_length) + "'");
            }
            if (match->empty() || match->size() > 2)
                throw std::runtime_error("glyph text requires one- or two-byte charmap entries");

            const std::uint16_t word = match->size() == 1
                ? (*match)[0]
                : static_cast<std::uint16_t>((static_cast<std::uint16_t>((*match)[0]) << 8)
                    | (*match)[1]);
            output.push_back(word);
            at += match_length;
        }
        return output;
    }

    std::string DecodeText(const Bytes &source) const
    {
        std::string output;
        std::size_t at = 0;
        while (at < source.size()) {
            const std::string *match = nullptr;
            std::size_t match_length = 0;
            const std::size_t maximum = std::min(max_bytes_, source.size() - at);
            for (std::size_t count = maximum; count != 0; --count) {
                const Bytes candidate(source.begin() + static_cast<std::ptrdiff_t>(at),
                    source.begin() + static_cast<std::ptrdiff_t>(at + count));
                const auto found = decode_.find(candidate);
                if (found != decode_.end() && ambiguous_text_.count(found->second) == 0) {
                    match = &found->second;
                    match_length = count;
                    break;
                }
            }

            if (match != nullptr) {
                if (*match == "\\")
                    output += "\\x" + HexByte(source[at]);
                else
                    output += *match;
                at += match_length;
                continue;
            }

            const std::size_t raw_length = RawSequenceLength(source, at);
            for (std::size_t offset = 0; offset < raw_length; ++offset)
                output += "\\x" + HexByte(source[at + offset]);
            at += raw_length;
        }
        return output;
    }

    std::size_t EntryCount() const
    {
        return decode_.size();
    }

private:
    static std::string LineError(std::size_t number, const std::string &message)
    {
        return "charmap line " + std::to_string(number) + ": " + message;
    }

    std::size_t RawSequenceLength(const Bytes &source, std::size_t at) const
    {
        const std::size_t maximum = std::min(max_bytes_, source.size() - at);
        for (std::size_t count = maximum; count > 1; --count) {
            const Bytes candidate(source.begin() + static_cast<std::ptrdiff_t>(at),
                source.begin() + static_cast<std::ptrdiff_t>(at + count));
            if (decode_.count(candidate) != 0)
                return count;
        }

        const auto lengths = multibyte_lengths_.find(source[at]);
        if (lengths != multibyte_lengths_.end()) {
            for (const std::size_t length : lengths->second) {
                if (length <= source.size() - at)
                    return length;
            }
        }
        return 1;
    }

    std::map<Bytes, std::string> decode_;
    std::map<std::string, Bytes> encode_;
    std::set<std::string> ambiguous_text_;
    std::map<std::uint8_t, std::vector<std::size_t>> multibyte_lengths_;
    std::size_t max_bytes_ = 0;
    std::size_t max_text_bytes_ = 0;
};

bool IsValidLabel(const std::string &label)
{
    if (label.empty())
        return false;
    const auto first = static_cast<unsigned char>(label.front());
    if (!(std::isalpha(first) || label.front() == '_' || label.front() == '.'))
        return false;

    return std::all_of(label.begin() + 1, label.end(), [](char value) {
        const auto character = static_cast<unsigned char>(value);
        return std::isalnum(character) || value == '_' || value == '.';
    });
}

std::string ParseStringLiteral(const std::string &source, std::size_t line_number)
{
    const std::string literal = Trim(source);
    if (literal.size() < 2 || literal.front() != '"' || literal.back() != '"') {
        throw std::runtime_error("line " + std::to_string(line_number) + ": expected one quoted C++ string literal");
    }

    std::string output;
    for (std::size_t at = 1; at + 1 < literal.size(); ++at) {
        const char character = literal[at];
        if (character != '\\') {
            output.push_back(character);
            continue;
        }

        if (++at + 1 >= literal.size()) {
            throw std::runtime_error("line " + std::to_string(line_number) + ": trailing backslash in C++ string literal");
        }
        const char escaped = literal[at];
        if (escaped == '"' || escaped == '\\')
            output.push_back(escaped);
        else {
            // Controls such as \n and \p are intentionally resolved by the
            // selected charmap, rather than being hard-coded in this tool.
            output.push_back('\\');
            output.push_back(escaped);
        }
    }
    return output;
}

void EmitCppString(std::ostringstream &output, const std::string &declarator, const Bytes &bytes,
    const std::string &storage_class = "")
{
    output << storage_class << "char const " << declarator << " =\n";
    if (bytes.empty()) {
        output << "    \"\";\n\n";
        return;
    }

    for (std::size_t at = 0; at < bytes.size(); at += 16) {
        output << "    \"";
        const std::size_t end = std::min(at + 16, bytes.size());
        for (std::size_t index = at; index < end; ++index)
            output << "\\x" << HexByte(bytes[index]);
        output << '"';
        output << (end == bytes.size() ? ";\n\n" : "\n");
    }
}

void EmitGuideCppString(std::ostringstream &output, const std::string &label,
    const Bytes &bytes)
{
    // agbcp treats a const char array as its initializer literal when that
    // array decays inside a later pointer table.  A first-member wrapper
    // preserves the emitted symbol address while keeping pointer tables tied
    // to the named object rather than an anonymous initializer copy.
    output << "extern ReferenceGuideTextStorage<" << (bytes.size() + 1) << "> const "
           << label;
    output << " =\n{\n";
    if (bytes.empty()) {
        output << "    \"\"\n};\n\n";
        return;
    }

    for (std::size_t at = 0; at < bytes.size(); at += 16) {
        output << "    \"";
        const std::size_t end = std::min(at + 16, bytes.size());
        for (std::size_t index = at; index < end; ++index)
            output << "\\x" << HexByte(bytes[index]);
        output << '"' << (end == bytes.size() ? "\n};\n\n" : "\n");
    }
}


void EmitStaffCreditsCppString(std::ostringstream &output, const std::string &label,
    std::size_t storage_size, const Bytes &bytes)
{
    if (bytes.size() + 1 > storage_size) {
        throw std::runtime_error("staff-credit text '" + label
            + "' exceeds its aligned storage field");
    }

    // Source-derived fields include the C terminator and zero-fill up to the
    // next four-byte boundary. This output is inserted after the ordinary C
    // preprocessor, so use the compiler spelling rather than the ALIGN macro.
    output << "extern StaffCreditsTextStorage<" << storage_size << "> const " << label
           << " __attribute__((aligned(4))) =\n{\n";
    if (bytes.empty()) {
        output << "    \"\"\n};\n\n";
        return;
    }

    for (std::size_t at = 0; at < bytes.size(); at += 16) {
        output << "    \"";
        const std::size_t end = std::min(at + 16, bytes.size());
        for (std::size_t index = at; index < end; ++index)
            output << "\\x" << HexByte(bytes[index]);
        output << '"' << (end == bytes.size() ? "\n};\n\n" : "\n");
    }
}

void EmitCppStringRows(std::ostringstream &output, const std::string &declarator,
    const std::vector<Bytes> &rows, const std::string &storage_class = "")
{
    output << storage_class << "char const " << declarator << " =\n{\n";
    for (std::size_t row = 0; row < rows.size(); ++row) {
        output << "    \"";
        for (const std::uint8_t byte : rows[row])
            output << "\\x" << HexByte(byte);
        output << '"' << (row + 1 == rows.size() ? "\n" : ",\n");
    }
    output << "};\n\n";
}

std::size_t SourceLineNumber(const std::string &source, std::size_t at)
{
    return 1 + static_cast<std::size_t>(std::count(source.begin(), source.begin() + at, '\n'));
}

std::size_t FindCppQuotedLiteralEnd(const std::string &source, std::size_t begin,
    std::size_t line_number)
{
    if (begin >= source.size() || source[begin] != '"') {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": expected a quoted C++ string literal");
    }

    for (std::size_t at = begin + 1; at < source.size(); ++at) {
        if (source[at] == '\\') {
            if (++at == source.size()) {
                throw std::runtime_error("line " + std::to_string(line_number)
                    + ": trailing backslash in C++ string literal");
            }
            continue;
        }
        if (source[at] == '"')
            return at + 1;
    }

    throw std::runtime_error("line " + std::to_string(line_number)
        + ": unterminated C++ string literal");
}

std::size_t FindCppCharacterLiteralEnd(const std::string &source, std::size_t begin,
    std::size_t line_number)
{
    if (begin >= source.size() || source[begin] != '\'') {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": expected a C++ character literal");
    }

    for (std::size_t at = begin + 1; at < source.size(); ++at) {
        if (source[at] == '\\') {
            if (++at == source.size()) {
                throw std::runtime_error("line " + std::to_string(line_number)
                    + ": trailing backslash in C++ character literal");
            }
            continue;
        }
        if (source[at] == '\'')
            return at + 1;
    }

    throw std::runtime_error("line " + std::to_string(line_number)
        + ": unterminated C++ character literal");
}

bool IsCppIdentifierCharacter(char value)
{
    const unsigned char character = static_cast<unsigned char>(value);
    return std::isalnum(character) != 0 || value == '_';
}

bool StartsCppIdentifier(const std::string &source, std::size_t at, std::string_view name)
{
    return source.compare(at, name.size(), name) == 0
        && (at == 0 || !IsCppIdentifierCharacter(source[at - 1]))
        && (at + name.size() == source.size()
            || !IsCppIdentifierCharacter(source[at + name.size()]));
}

bool IsSectionSpecifierString(const std::string &source, std::size_t quote)
{
    // A section name is compiler metadata rather than authored game text.
    // This covers both SECTION("...") before ordinary CPP and GCC's expanded
    // __attribute__((section("..."))) form after it.  It intentionally checks
    // only the immediate argument, leaving an adjacent object initializer to
    // follow the normal text-encoding path.
    std::size_t at = quote;
    while (at > 0 && std::isspace(static_cast<unsigned char>(source[at - 1])) != 0)
        --at;
    if (at == 0 || source[at - 1] != '(')
        return false;
    --at;
    while (at > 0 && std::isspace(static_cast<unsigned char>(source[at - 1])) != 0)
        --at;

    const std::size_t identifier_end = at;
    while (at > 0 && IsCppIdentifierCharacter(source[at - 1]))
        --at;
    const std::string_view identifier(source.data() + at, identifier_end - at);
    return identifier == "section" || identifier == "SECTION";
}

bool IsCppLinkageSpecifierString(const std::string &source, std::size_t quote)
{
    // `extern "C"` and `extern "C++"` are C++ grammar, rather than game
    // text.  The source pass runs after macro expansion, so this also covers
    // the project's EXTERN_C wrapper from prelude.h.
    std::size_t at = quote;
    while (at > 0 && std::isspace(static_cast<unsigned char>(source[at - 1])) != 0)
        --at;

    const std::size_t identifier_end = at;
    while (at > 0 && IsCppIdentifierCharacter(source[at - 1]))
        --at;
    return source.compare(at, identifier_end - at, "extern") == 0
        && (at == 0 || !IsCppIdentifierCharacter(source[at - 1]));
}

std::size_t FindInlineAssemblyEnd(const std::string &source, std::size_t begin)
{
    // Inline assembler strings are compiler syntax, not FOMT game text.  In
    // particular, an assembler macro may contain "\\name", which must stay a
    // literal backslash followed by name rather than becoming the FOMT \n
    // control.  Copy the complete asm(...) expression unchanged.
    std::size_t at = begin;
    if (StartsCppIdentifier(source, at, "asm"))
        at += 3;
    else if (StartsCppIdentifier(source, at, "__asm__"))
        at += 7;
    else
        return std::string::npos;

    while (at < source.size() && std::isspace(static_cast<unsigned char>(source[at])) != 0)
        ++at;
    for (;;) {
        if (StartsCppIdentifier(source, at, "volatile"))
            at += 8;
        else if (StartsCppIdentifier(source, at, "__volatile__"))
            at += 12;
        else if (StartsCppIdentifier(source, at, "goto"))
            at += 4;
        else if (StartsCppIdentifier(source, at, "__goto__"))
            at += 8;
        else
            break;
        while (at < source.size() && std::isspace(static_cast<unsigned char>(source[at])) != 0)
            ++at;
    }
    if (at == source.size() || source[at] != '(')
        return std::string::npos;

    std::size_t depth = 0;
    for (; at < source.size(); ++at) {
        if (source.compare(at, 2, "//") == 0) {
            const std::size_t newline = source.find('\n', at + 2);
            at = newline == std::string::npos ? source.size() : newline;
            continue;
        }
        if (source.compare(at, 2, "/*") == 0) {
            const std::size_t close = source.find("*/", at + 2);
            if (close == std::string::npos) {
                throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
                    + ": unterminated C/C++ block comment inside asm");
            }
            at = close + 1;
            continue;
        }
        if (source[at] == '"') {
            at = FindCppQuotedLiteralEnd(source, at, SourceLineNumber(source, at)) - 1;
            continue;
        }
        if (source[at] == '\'') {
            at = FindCppCharacterLiteralEnd(source, at, SourceLineNumber(source, at)) - 1;
            continue;
        }
        if (source[at] == '(') {
            ++depth;
        } else if (source[at] == ')' && --depth == 0) {
            return at + 1;
        }
    }
    throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, begin))
        + ": unterminated inline asm expression");
}

std::size_t FindCppDirectiveEnd(const std::string &source, std::size_t at)
{
    if (source[at] != '#')
        return std::string::npos;

    const std::size_t line_begin = source.rfind('\n', at);
    const std::size_t first_column = line_begin == std::string::npos ? 0 : line_begin + 1;
    if (!std::all_of(source.begin() + static_cast<std::ptrdiff_t>(first_column),
            source.begin() + static_cast<std::ptrdiff_t>(at), [](const char value) {
                return std::isspace(static_cast<unsigned char>(value)) != 0;
            })) {
        return std::string::npos;
    }

    const std::size_t newline = source.find('\n', at + 1);
    return newline == std::string::npos ? source.size() : newline + 1;
}

void ValidatePageBreakLayout(const std::string &source)
{
    bool previous_literal_was_page_break = false;
    std::size_t previous_page_break_line = 0;
    for (std::size_t at = 0; at < source.size();) {
        if (const std::size_t end = FindCppDirectiveEnd(source, at); end != std::string::npos) {
            at = end;
            continue;
        }
        if (source.compare(at, 2, "//") == 0) {
            const std::size_t newline = source.find('\n', at + 2);
            at = newline == std::string::npos ? source.size() : newline + 1;
            continue;
        }
        if (source.compare(at, 2, "/*") == 0) {
            const std::size_t close = source.find("*/", at + 2);
            if (close == std::string::npos) {
                throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
                    + ": unterminated C++ block comment");
            }
            at = close + 2;
            continue;
        }
        if (const std::size_t inline_asm_end = FindInlineAssemblyEnd(source, at);
            inline_asm_end != std::string::npos) {
            at = inline_asm_end;
            continue;
        }
        if (source[at] == '\'') {
            at = FindCppCharacterLiteralEnd(source, at, SourceLineNumber(source, at));
            continue;
        }
        if (source[at] != '"') {
            ++at;
            continue;
        }

        const std::size_t line_number = SourceLineNumber(source, at);
        const std::size_t end = FindCppQuotedLiteralEnd(source, at, line_number);
        const std::string text = ParseStringLiteral(source.substr(at, end - at), line_number);
        const std::size_t page_break = text.find("\\p");

        if (page_break != std::string::npos && page_break + 2 != text.size()) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": \\p must end its quoted string literal");
        }
        if (previous_literal_was_page_break && text.empty()) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": an empty string literal may not follow a \\p page break");
        }
        if (previous_literal_was_page_break && line_number == previous_page_break_line) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": text after \\p must start on the next source line");
        }
        previous_literal_was_page_break = page_break != std::string::npos;
        previous_page_break_line = line_number;
        at = end;
    }
}

std::string EmitInlineCppStringLiteral(const Bytes &bytes)
{
    std::ostringstream output;
    if (bytes.empty())
        return "\"\"";

    for (std::size_t at = 0; at < bytes.size(); at += 16) {
        output << '"';
        const std::size_t end = std::min(at + 16, bytes.size());
        for (std::size_t index = at; index < end; ++index)
            output << "\\x" << HexByte(bytes[index]);
        output << '"';
    }
    return output.str();
}

bool ContainsNonAscii(const std::string &value)
{
    return std::any_of(value.begin(), value.end(), [](const char character) {
        return static_cast<unsigned char>(character) >= 0x80;
    });
}

Bytes EncodeCppSourceStringLiteral(const std::string &literal, const Charmap &charmap,
    std::size_t line_number)
{
    if (literal.size() < 2 || literal.front() != '"' || literal.back() != '"') {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": expected one quoted C/C++ string literal");
    }

    // Parse only C escapes whose byte value must remain literal.  FOMT text
    // controls such as \p, \r, \n, and {Press} stay in mapped_text and are
    // resolved by charmap.txt.  In particular, C source "\\\\A" represents a
    // literal backslash plus A; the backslash must not combine with the A (or
    // a following n/p) into another FOMT control during map lookup.
    Bytes output;
    std::string mapped_text;
    const auto append_mapped = [&]() {
        if (mapped_text.empty())
            return;
        const Bytes mapped = charmap.EncodeText(mapped_text);
        output.insert(output.end(), mapped.begin(), mapped.end());
        mapped_text.clear();
    };
    const auto append_raw = [&](std::uint8_t byte) {
        append_mapped();
        output.push_back(byte);
    };

    for (std::size_t at = 1; at + 1 < literal.size(); ++at) {
        const char character = literal[at];
        if (character != '\\') {
            mapped_text.push_back(character);
            continue;
        }

        if (++at + 1 >= literal.size()) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": trailing backslash in C/C++ string literal");
        }
        const char escaped = literal[at];
        switch (escaped) {
        case '\\':
            append_raw(0x5C);
            break;
        case '"':
            append_raw(0x22);
            break;
        case '\'':
            append_raw(0x27);
            break;
        case '?':
            append_raw(0x3F);
            break;
        case 'a':
            append_raw(0x07);
            break;
        case 'b':
            append_raw(0x08);
            break;
        case 'f':
            append_raw(0x0C);
            break;
        case 'v':
            append_raw(0x0B);
            break;
        case '0': case '1': case '2': case '3':
        case '4': case '5': case '6': case '7': {
            std::uint8_t value = static_cast<std::uint8_t>(escaped - '0');
            std::size_t digits = 1;
            while (digits < 3 && at + 1 < literal.size() - 1
                && literal[at + 1] >= '0' && literal[at + 1] <= '7') {
                value = static_cast<std::uint8_t>((value << 3) | (literal[++at] - '0'));
                ++digits;
            }
            append_raw(value);
            break;
        }
        case 'x':
            if (at + 2 >= literal.size() - 1
                || !IsHexDigit(literal[at + 1]) || !IsHexDigit(literal[at + 2])) {
                throw std::runtime_error("line " + std::to_string(line_number)
                    + ": expected \\xNN raw byte escape");
            }
            append_raw(ParseHexByte(literal[at + 1], literal[at + 2]));
            at += 2;
            break;
        default:
            // This includes the project-defined \p control.  Standard \n,
            // \r, and \t are intentionally map-driven too, so their actual
            // byte spelling is centrally defined in charmap.txt.
            mapped_text.push_back('\\');
            mapped_text.push_back(escaped);
            break;
        }
    }
    append_mapped();
    return output;
}

std::vector<std::uint16_t> EncodeCppSourceGlyphLiteral(const std::string &literal,
    const Charmap &charmap, std::size_t line_number)
{
    if (literal.size() < 2 || literal.front() != '"' || literal.back() != '"') {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": expected one quoted C/C++ string literal");
    }

    std::vector<std::uint16_t> output;
    std::string mapped_text;
    const auto append_mapped = [&]() {
        if (mapped_text.empty())
            return;
        const std::vector<std::uint16_t> mapped = charmap.EncodeGlyphWords(mapped_text);
        output.insert(output.end(), mapped.begin(), mapped.end());
        mapped_text.clear();
    };
    const auto append_raw = [&](std::uint8_t byte) {
        append_mapped();
        output.push_back(byte);
    };

    for (std::size_t at = 1; at + 1 < literal.size(); ++at) {
        const char character = literal[at];
        if (character != '\\') {
            mapped_text.push_back(character);
            continue;
        }

        if (++at + 1 >= literal.size()) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": trailing backslash in C/C++ string literal");
        }
        const char escaped = literal[at];
        switch (escaped) {
        case '\\':
            append_raw(0x5C);
            break;
        case '"':
            append_raw(0x22);
            break;
        case '\'':
            append_raw(0x27);
            break;
        case '?':
            append_raw(0x3F);
            break;
        case 'a':
            append_raw(0x07);
            break;
        case 'b':
            append_raw(0x08);
            break;
        case 'f':
            append_raw(0x0C);
            break;
        case 'v':
            append_raw(0x0B);
            break;
        case '0': case '1': case '2': case '3':
        case '4': case '5': case '6': case '7': {
            std::uint8_t value = static_cast<std::uint8_t>(escaped - '0');
            std::size_t digits = 1;
            while (digits < 3 && at + 1 < literal.size() - 1
                && literal[at + 1] >= '0' && literal[at + 1] <= '7') {
                value = static_cast<std::uint8_t>((value << 3) | (literal[++at] - '0'));
                ++digits;
            }
            append_raw(value);
            break;
        }
        case 'x':
            if (at + 2 >= literal.size() - 1
                || !IsHexDigit(literal[at + 1]) || !IsHexDigit(literal[at + 2])) {
                throw std::runtime_error("line " + std::to_string(line_number)
                    + ": expected \\xNN raw byte escape");
            }
            append_raw(ParseHexByte(literal[at + 1], literal[at + 2]));
            at += 2;
            break;
        default:
            mapped_text.push_back('\\');
            mapped_text.push_back(escaped);
            break;
        }
    }
    append_mapped();
    return output;
}

std::string EmitGlyphWordElements(const std::vector<std::uint16_t> &words)
{
    std::ostringstream output;
    for (std::size_t index = 0; index < words.size(); ++index) {
        if (index != 0)
            output << ", ";
        output << "0x" << HexWord(words[index]);
    }
    return output.str();
}

std::string EmitByteElements(const Bytes &bytes)
{
    std::ostringstream output;
    for (std::size_t index = 0; index < bytes.size(); ++index) {
        if (index != 0)
            output << ", ";
        output << "0x" << HexByte(bytes[index]);
    }
    return output.str();
}

std::size_t SkipCppSourceTrivia(const std::string &source, std::size_t at)
{
    while (at < source.size()) {
        if (std::isspace(static_cast<unsigned char>(source[at])) != 0) {
            ++at;
        } else if (source.compare(at, 2, "/*") == 0) {
            const std::size_t close = source.find("*/", at + 2);
            if (close == std::string::npos)
                throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
                    + ": unterminated C/C++ block comment");
            at = close + 2;
        } else {
            const std::size_t previous_newline = source.rfind('\n', at);
            const std::size_t first_column = previous_newline == std::string::npos ? 0 : previous_newline + 1;
            const bool directive = source[at] == '#' && std::all_of(
                source.begin() + static_cast<std::ptrdiff_t>(first_column),
                source.begin() + static_cast<std::ptrdiff_t>(at), [](char value) {
                    return std::isspace(static_cast<unsigned char>(value)) != 0;
                });
            if (!directive && source.compare(at, 2, "//") != 0)
                break;
            const std::size_t newline = source.find('\n', at + 1);
            at = newline == std::string::npos ? source.size() : newline + 1;
        }
    }
    return at;
}

// A u8 or u16 array whose braced initializer contains quoted literals is
// authored as readable regional text.  It is not valid input for agbcp by
// itself: this generic pass lowers each literal to game-font bytes or words.
// A literal does not imply a terminator; an owning table writes a normal `0`
// element when the native data needs one.
bool TryCompileEncodedArrayInitializer(const std::string &source, const Charmap &charmap,
    std::size_t &at, std::ostringstream &output)
{
    constexpr std::string_view kConst = "const";
    constexpr std::string_view kByteType = "u8";
    constexpr std::string_view kWordType = "u16";

    std::string_view element_type;
    if (StartsCppIdentifier(source, at, kByteType)) {
        element_type = kByteType;
    } else if (StartsCppIdentifier(source, at, kWordType)) {
        element_type = kWordType;
    } else {
        return false;
    }

    // Look ahead through trivia without dropping it from the copied prefix.
    std::size_t cursor = SkipCppSourceTrivia(source, at + element_type.size());
    if (!StartsCppIdentifier(source, cursor, kConst))
        return false;
    cursor = SkipCppSourceTrivia(source, cursor + kConst.size());
    if (cursor == source.size()
        || (std::isalpha(static_cast<unsigned char>(source[cursor])) == 0 && source[cursor] != '_')) {
        return false;
    }
    do {
        ++cursor;
    } while (cursor < source.size()
        && (std::isalnum(static_cast<unsigned char>(source[cursor])) != 0 || source[cursor] == '_'));

    cursor = SkipCppSourceTrivia(source, cursor);
    if (cursor == source.size() || source[cursor] != '[')
        return false;
    do {
        const std::size_t close = source.find(']', cursor + 1);
        if (close == std::string::npos)
            throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, cursor))
                + ": unterminated encoded array dimension");
        cursor = SkipCppSourceTrivia(source, close + 1);
    } while (cursor < source.size() && source[cursor] == '[');

    // Attributes may follow the array declarator.  They contain no initializer
    // braces, so seek only the assignment that starts the direct array body.
    while (cursor < source.size() && source[cursor] != '=') {
        if (source[cursor] == ';' || source[cursor] == '{')
            return false;
        cursor = SkipCppSourceTrivia(source, cursor + 1);
    }
    if (cursor == source.size())
        return false;
    cursor = SkipCppSourceTrivia(source, cursor + 1);
    if (cursor == source.size() || source[cursor] != '{')
        return false;

    output << source.substr(at, cursor - at + 1);
    ++cursor;
    std::size_t brace_depth = 1;
    bool in_encoded_literal_sequence = false;
    bool after_encoded_literal = false;
    while (cursor < source.size()) {
        if (source[cursor] == '#') {
            const std::size_t previous_newline = source.rfind('\n', cursor);
            const std::size_t first_column = previous_newline == std::string::npos ? 0 : previous_newline + 1;
            if (std::all_of(source.begin() + static_cast<std::ptrdiff_t>(first_column),
                    source.begin() + static_cast<std::ptrdiff_t>(cursor), [](char value) {
                        return std::isspace(static_cast<unsigned char>(value)) != 0;
                    })) {
                const std::size_t newline = source.find('\n', cursor + 1);
                const std::size_t end = newline == std::string::npos ? source.size() : newline + 1;
                output << source.substr(cursor, end - cursor);
                cursor = end;
                continue;
            }
        }
        if (source.compare(cursor, 2, "//") == 0) {
            const std::size_t newline = source.find('\n', cursor + 2);
            const std::size_t end = newline == std::string::npos ? source.size() : newline + 1;
            output << source.substr(cursor, end - cursor);
            cursor = end;
            continue;
        }
        if (source.compare(cursor, 2, "/*") == 0) {
            const std::size_t close = source.find("*/", cursor + 2);
            if (close == std::string::npos) {
                throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, cursor))
                    + ": unterminated C/C++ block comment");
            }
            const std::size_t end = close + 2;
            output << source.substr(cursor, end - cursor);
            cursor = end;
            continue;
        }
        if (source[cursor] == '\'') {
            if (in_encoded_literal_sequence && !after_encoded_literal) {
                throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, cursor))
                    + ": a direct encoded array cannot contain an empty literal sequence");
            }
            in_encoded_literal_sequence = false;
            after_encoded_literal = false;
            const std::size_t end = FindCppCharacterLiteralEnd(source, cursor,
                SourceLineNumber(source, cursor));
            output << source.substr(cursor, end - cursor);
            cursor = end;
            continue;
        }
        if (source[cursor] == '"') {
            // CPP may insert file markers between adjacent string tokens.
            // They still form one numeric initializer sequence after lowering.
            in_encoded_literal_sequence = true;
            const std::size_t line_number = SourceLineNumber(source, cursor);
            const std::size_t end = FindCppQuotedLiteralEnd(source, cursor, line_number);
            if (element_type == kWordType) {
                const std::vector<std::uint16_t> words = EncodeCppSourceGlyphLiteral(
                    source.substr(cursor, end - cursor), charmap, line_number);
                if (!words.empty()) {
                    if (after_encoded_literal)
                        output << ", ";
                    output << EmitGlyphWordElements(words);
                    after_encoded_literal = true;
                }
            } else {
                const Bytes bytes = EncodeCppSourceStringLiteral(
                    source.substr(cursor, end - cursor), charmap, line_number);
                if (!bytes.empty()) {
                    if (after_encoded_literal)
                        output << ", ";
                    output << EmitByteElements(bytes);
                    after_encoded_literal = true;
                }
            }
            cursor = end;
            continue;
        }
        if (std::isspace(static_cast<unsigned char>(source[cursor])) == 0) {
            if (in_encoded_literal_sequence && !after_encoded_literal) {
                throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, cursor))
                    + ": a direct encoded array cannot contain an empty literal sequence");
            }
            in_encoded_literal_sequence = false;
            after_encoded_literal = false;
        }
        if (source[cursor] == '{') {
            ++brace_depth;
        } else if (source[cursor] == '}') {
            --brace_depth;
            if (brace_depth == 0) {
                output << source[cursor++];
                at = cursor;
                return true;
            }
        }
        output << source[cursor++];
    }

    throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
        + ": unterminated direct encoded array initializer");
}

// A staff-credit sequence has deliberately non-C++ authoring syntax, but its
// lowered fields must live at a chosen physical point inside an ordinary .cc
// owner.  The normal source command receives this context only for that owner;
// all other C/C++ sources keep the same generic path.
struct StaffCreditsInlineInput {
    std::string source;
};

std::string CompileInlineStaffCredits(const StaffCreditsInlineInput &input,
    const Charmap &charmap);

bool TryCompileStaffCreditsMarker(const std::string &source, const Charmap &charmap,
    const StaffCreditsInlineInput *staff_credits, std::size_t &at,
    std::ostringstream &output)
{
    constexpr std::string_view kMarker = "FOMT_STAFF_CREDITS";
    if (!StartsCppIdentifier(source, at, kMarker))
        return false;

    std::size_t cursor = at + kMarker.size();
    while (cursor < source.size()
        && std::isspace(static_cast<unsigned char>(source[cursor])) != 0) {
        ++cursor;
    }
    if (cursor == source.size() || source[cursor] != '(')
        return false;
    ++cursor;
    while (cursor < source.size()
        && std::isspace(static_cast<unsigned char>(source[cursor])) != 0) {
        ++cursor;
    }
    if (cursor == source.size() || source[cursor] != ')') {
        throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
            + ": FOMT_STAFF_CREDITS takes no arguments");
    }
    ++cursor;
    while (cursor < source.size()
        && std::isspace(static_cast<unsigned char>(source[cursor])) != 0) {
        ++cursor;
    }
    if (cursor == source.size() || source[cursor] != ';') {
        throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
            + ": FOMT_STAFF_CREDITS must end with ';'");
    }
    if (staff_credits == nullptr) {
        throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
            + ": FOMT_STAFF_CREDITS requires its regional source");
    }

    output << CompileInlineStaffCredits(*staff_credits, charmap);
    at = cursor + 1;
    return true;
}

Bytes PadGuideTextStorage(const Bytes &text)
{
    // A source string has one implicit terminator.  Keep its physical object
    // four-byte aligned without exposing a capacity in the maintained source.
    constexpr std::size_t kAlignment = 4;
    Bytes storage = text;
    const std::size_t size_with_terminator = storage.size() + 1;
    const std::size_t padding = (kAlignment - (size_with_terminator % kAlignment)) % kAlignment;
    storage.insert(storage.end(), padding, 0);
    return storage;
}

std::string RepeatGuideText(const std::string &unit, std::size_t count)
{
    std::string result;
    result.reserve(unit.size() * count);
    for (std::size_t index = 0; index < count; ++index)
        result += unit;
    return result;
}

std::string GuideLineLabel(const std::string &page, std::size_t index,
    const std::string &text)
{
    const std::string stem = page.front() == 'g' ? page.substr(1) : page;
    if (index == 0)
        return "gText_" + stem + "_Title";

    if (text.empty())
        return "gText_ReferenceGuide_EmptyLine";

    // These are layout primitives rather than content belonging to a book.
    // Keep their names global so every page directly points at one semantic
    // object when the original ROM shares the same address.
    const std::string ideographic_space = "\xE3\x80\x80";
    const std::string fullwidth_hyphen = "\xEF\xBC\x8D";
    if (text == ideographic_space)
        return "gText_ReferenceGuide_IndentedEmptyLine";
    if (text == RepeatGuideText(ideographic_space, 14))
        return "gText_ReferenceGuide_PaddedEmptyLine";
    if (text == RepeatGuideText(fullwidth_hyphen, 14))
        return "gText_ReferenceGuide_SectionDivider";
    if (text == RepeatGuideText(".", 28))
        return "gText_ReferenceGuide_RecipeSectionDivider";

    std::string number = std::to_string(index);
    if (index < 10)
        number.insert(number.begin(), '0');
    return "gText_" + stem + "_Line" + number;
}

// CPP has already selected the regional headers and configuration. The
// directory is ordinary C++ and stays in source order. Defer the article
// block so its storage follows the directory, in the order of the includes.
struct GuideStorage {
    std::map<Bytes, std::string> labels;
    std::string declarations;
    std::size_t begin = std::string::npos;
    std::size_t end = 0;

    bool CompileArticle(const std::string &source, const Charmap &charmap,
        std::size_t &at, std::ostringstream &output)
    {
        constexpr std::string_view type = "ReferenceGuide";
        if (!StartsCppIdentifier(source, at, type))
            return false;

        std::size_t pos = SkipCppSourceTrivia(source, at + type.size());
        if (pos == source.size() || !IsMacroNameStart(source[pos]))
            return false;
        const std::size_t start = pos;
        while (pos < source.size() && IsCppIdentifierCharacter(source[pos]))
            ++pos;
        const std::string name = source.substr(start, pos - start);
        const auto Take = [&](char token) {
            pos = SkipCppSourceTrivia(source, pos);
            if (pos == source.size() || source[pos] != token)
                return false;
            ++pos;
            return true;
        };
        if (!Take('=') || !Take('{'))
            return false;

        if (begin == std::string::npos) {
            begin = output.tellp();
            declarations = "template <unsigned int Size>\n"
                           "struct ReferenceGuideTextStorage { char bytes[Size]; };\n";
        }
        declarations += "extern ReferenceGuide " + name + ";\n";

        std::vector<std::string> rows;
        std::size_t index = 0;
        while (!Take('}')) {
            if (StartsCppIdentifier(source, pos, "nullptr")) {
                pos += std::string_view("nullptr").size();
                rows.emplace_back("0");
            } else if (Take('0')) {
                rows.emplace_back("0");
            } else {
                std::string text;
                if (pos == source.size() || source[pos] != '"')
                    throw std::runtime_error(name + ": expected a string or null pointer at row "
                        + std::to_string(rows.size()));
                do {
                    const std::size_t line = SourceLineNumber(source, pos);
                    const std::size_t next = FindCppQuotedLiteralEnd(source, pos, line);
                    text += ParseStringLiteral(source.substr(pos, next - pos), line);
                    pos = SkipCppSourceTrivia(source, next);
                } while (pos < source.size() && source[pos] == '"');

                Bytes bytes;
                try {
                    bytes = charmap.EncodeText(text);
                } catch (const std::runtime_error &error) {
                    throw std::runtime_error(name + ", row " + std::to_string(rows.size())
                        + ": " + error.what());
                }
                const auto entry = labels.emplace(bytes, GuideLineLabel(name, index++, text));
                const std::string &label = entry.first->second;
                if (entry.second)
                    EmitGuideCppString(output, label, PadGuideTextStorage(bytes));
                rows.push_back(label + ".bytes");
            }
            if (!Take(',')) {
                if (Take('}'))
                    break;
                throw std::runtime_error(name + ": expected ',' or '}' after row "
                    + std::to_string(rows.size() - 1));
            }
        }
        if (!Take(';') || rows.empty() || rows.front() == "0" || rows.back() != "0")
            throw std::runtime_error(name + ": expected a title and a final null pointer");

        output << "extern ReferenceGuide " << name << " = {\n";
        for (const auto &row : rows)
            output << "    " << row << ",\n";
        output << "};\n";
        end = output.tellp();
        at = pos;
        return true;
    }

    std::string Finish(std::string source) const
    {
        if (begin == std::string::npos)
            return source;

        // Leave CPP's file entry/exit markers paired in the original stream.
        // Only the article definitions and intervening ROM data move.
        std::istringstream block(source.substr(begin, end - begin));
        std::ostringstream articles;
        std::ostringstream result;
        result << source.substr(0, begin) << declarations;
        std::string line;
        while (std::getline(block, line)) {
            if (!line.empty() && line.front() == '#')
                result << line << '\n';
            else
                articles << line << '\n';
        }
        result << source.substr(end) << '\n' << articles.str();
        return result.str();
    }
};

std::string CompileCppSourceText(const std::string &source, const Charmap &charmap,
    const StaffCreditsInlineInput *staff_credits = nullptr)
{
    // The ordinary preprocessor has already selected the included text.
    // Only recognized text declarations need special storage or encoding.
    ValidatePageBreakLayout(source);

    GuideStorage guides;
    std::ostringstream output;
    for (std::size_t at = 0; at < source.size();) {
        // Keep CPP line markers and source directives intact. The compiler
        // needs the original file boundaries for interface/implementation
        // pragmas; header/source input before CPP also retains its directives.
        if (const std::size_t end = FindCppDirectiveEnd(source, at); end != std::string::npos) {
            output << source.substr(at, end - at);
            at = end;
            continue;
        }
        if (source.compare(at, 2, "//") == 0) {
            const std::size_t newline = source.find('\n', at + 2);
            const std::size_t end = newline == std::string::npos ? source.size() : newline + 1;
            output << source.substr(at, end - at);
            at = end;
            continue;
        }
        if (source.compare(at, 2, "/*") == 0) {
            const std::size_t close = source.find("*/", at + 2);
            if (close == std::string::npos) {
                throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
                    + ": unterminated C/C++ block comment");
            }
            const std::size_t end = close + 2;
            output << source.substr(at, end - at);
            at = end;
            continue;
        }
        if (const std::size_t inline_asm_end = FindInlineAssemblyEnd(source, at);
            inline_asm_end != std::string::npos) {
            output << source.substr(at, inline_asm_end - at);
            at = inline_asm_end;
            continue;
        }
        if (source[at] == '\'') {
            const std::size_t end = FindCppCharacterLiteralEnd(source, at,
                SourceLineNumber(source, at));
            output << source.substr(at, end - at);
            at = end;
            continue;
        }
        if (guides.CompileArticle(source, charmap, at, output))
            continue;
        if (TryCompileEncodedArrayInitializer(source, charmap, at, output))
            continue;
        if (TryCompileStaffCreditsMarker(source, charmap, staff_credits, at, output))
            continue;
        if (source[at] != '"') {
            output << source[at++];
            continue;
        }

        const std::size_t line_number = SourceLineNumber(source, at);
        const std::size_t end = FindCppQuotedLiteralEnd(source, at, line_number);
        const std::string literal = source.substr(at, end - at);
        if (IsSectionSpecifierString(source, at) || IsCppLinkageSpecifierString(source, at)) {
            output << literal;
            at = end;
            continue;
        }
        try {
            output << EmitInlineCppStringLiteral(
                EncodeCppSourceStringLiteral(literal, charmap, line_number));
        } catch (const std::runtime_error &error) {
            // Host/compiler implementation strings may use a standard C escape
            // for which FOMT has no text control.  Preserve those unchanged.
            // A UTF-8 source character, however, must never reach agbcp
            // unconverted: it is necessarily authored regional game text.
            if (ContainsNonAscii(literal)) {
                throw std::runtime_error("source text at line " + std::to_string(line_number)
                    + ": " + error.what());
            }
            output << literal;
        }
        at = end;
    }
    return guides.Finish(output.str());
}

bool HasStructuredTextInitializer(const std::string &source)
{
    std::istringstream lines(source);
    std::string line;
    while (std::getline(lines, line)) {
        const std::string trimmed = Trim(line);
        if (trimmed.empty() || trimmed.rfind("//", 0) == 0 || trimmed[0] == '#')
            continue;
        if (trimmed.rfind("char const ", 0) == 0
            || trimmed.rfind("extern char const ", 0) == 0) {
            continue;
        }
        const std::size_t equals = trimmed.find('=');
        if (equals != std::string::npos && trimmed.find('{', equals + 1) != std::string::npos)
            return true;
    }
    return false;
}

std::string CompileCppStructuredTextSource(const std::string &source, const Charmap &charmap)
{
    std::ostringstream output;
    output << "// Generated by fomt-text.  Do not edit.\n\n";

    std::size_t brace_depth = 0;
    bool direct_text_declaration = false;
    bool direct_text_initializer = false;
    bool encoded_text = false;
    for (std::size_t at = 0; at < source.size();) {
        const std::size_t line_begin = source.rfind('\n', at);
        const std::size_t first_column = line_begin == std::string::npos ? 0 : line_begin + 1;
        const bool after_line_whitespace = std::all_of(
            source.begin() + static_cast<std::ptrdiff_t>(first_column),
            source.begin() + static_cast<std::ptrdiff_t>(at), [](char value) {
                return std::isspace(static_cast<unsigned char>(value)) != 0;
            });
        if (after_line_whitespace && source.compare(at, sizeof("char const ") - 1, "char const ") == 0)
            direct_text_declaration = true;
        if (source[at] == '#'
            && after_line_whitespace) {
            const std::size_t newline = source.find('\n', at + 1);
            const std::size_t end = newline == std::string::npos ? source.size() : newline + 1;
            output << source.substr(at, end - at);
            at = end;
            continue;
        }
        if (source.compare(at, 2, "//") == 0) {
            const std::size_t newline = source.find('\n', at + 2);
            const std::size_t end = newline == std::string::npos ? source.size() : newline + 1;
            output << source.substr(at, end - at);
            at = end;
            continue;
        }
        if (source.compare(at, 2, "/*") == 0) {
            const std::size_t close = source.find("*/", at + 2);
            if (close == std::string::npos) {
                throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
                    + ": unterminated C++ block comment");
            }
            const std::size_t end = close + 2;
            output << source.substr(at, end - at);
            at = end;
            continue;
        }
        if (source[at] == '"') {
            const std::size_t line_number = SourceLineNumber(source, at);
            const std::size_t end = FindCppQuotedLiteralEnd(source, at, line_number);
            if (brace_depth == 0 && !direct_text_initializer) {
                output << source.substr(at, end - at);
            } else {
                Bytes bytes;
                try {
                    bytes = charmap.EncodeText(ParseStringLiteral(source.substr(at, end - at), line_number));
                } catch (const std::runtime_error &error) {
                    throw std::runtime_error("structured text at line "
                        + std::to_string(line_number) + ": " + error.what());
                }
                output << EmitInlineCppStringLiteral(bytes);
                encoded_text = true;
            }
            at = end;
            continue;
        }
        if (source[at] == '\'') {
            const std::size_t end = FindCppCharacterLiteralEnd(source, at, SourceLineNumber(source, at));
            output << source.substr(at, end - at);
            at = end;
            continue;
        }
        if (source[at] == '{') {
            ++brace_depth;
        } else if (source[at] == '}') {
            if (brace_depth == 0) {
                throw std::runtime_error("line " + std::to_string(SourceLineNumber(source, at))
                    + ": unmatched closing brace in structured text source");
            }
            --brace_depth;
        } else if (source[at] == '=' && direct_text_declaration) {
            direct_text_initializer = true;
        } else if (source[at] == ';' && direct_text_declaration) {
            direct_text_declaration = false;
            direct_text_initializer = false;
        }
        output << source[at++];
    }

    if (brace_depth != 0)
        throw std::runtime_error("structured text source has an unmatched opening brace");
    if (!encoded_text)
        throw std::runtime_error("structured text source has no string literal inside an initializer");
    return output.str();
}

std::size_t ParsePositiveDecimal(const std::string &source, std::size_t line_number,
    const std::string &description)
{
    if (source.empty() || !std::all_of(source.begin(), source.end(), [](char value) {
            return std::isdigit(static_cast<unsigned char>(value)) != 0;
        })) {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": " + description + " must be a positive decimal integer");
    }

    const std::size_t value = static_cast<std::size_t>(std::stoul(source));
    if (value == 0) {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": " + description + " must be greater than zero");
    }
    return value;
}

struct TextDeclarator {
    std::string label;
    std::string emitted;
    std::string storage_class;
    bool is_fixed_width = false;
    std::size_t fixed_width = 0;
    bool is_fixed_rows = false;
    std::size_t row_count = 0;
    std::size_t row_width = 0;
};

TextDeclarator ParseTextDeclarator(const std::string &source, std::size_t line_number)
{
    const std::size_t first_open = source.find('[');
    if (first_open == std::string::npos) {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": text declaration must use a char array");
    }

    TextDeclarator result;
    result.label = Trim(source.substr(0, first_open));
    if (!IsValidLabel(result.label)) {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": invalid text label '" + result.label + "'");
    }

    const std::size_t first_close = source.find(']', first_open + 1);
    if (first_close == std::string::npos) {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": unterminated first array dimension");
    }

    const std::string first_dimension = Trim(source.substr(first_open + 1, first_close - first_open - 1));
    std::size_t after_dimensions = first_close + 1;
    if (first_dimension.empty()) {
        const std::string attributes = Trim(source.substr(after_dimensions));
        result.emitted = result.label + "[]" + (attributes.empty() ? "" : " " + attributes);
        return result;
    }

    const std::size_t first_width = ParsePositiveDecimal(first_dimension, line_number, "fixed text width");
    if (after_dimensions >= source.size() || source[after_dimensions] != '[') {
        result.is_fixed_width = true;
        result.fixed_width = first_width;
        const std::string attributes = Trim(source.substr(after_dimensions));
        result.emitted = result.label + "[" + std::to_string(result.fixed_width) + "]"
            + (attributes.empty() ? "" : " " + attributes);
        return result;
    }
    const std::size_t second_close = source.find(']', after_dimensions + 1);
    if (second_close == std::string::npos) {
        throw std::runtime_error("line " + std::to_string(line_number)
            + ": unterminated fixed-row width");
    }

    result.row_count = first_width;
    result.row_width = ParsePositiveDecimal(
        Trim(source.substr(after_dimensions + 1, second_close - after_dimensions - 1)),
        line_number, "fixed-row width");
    result.is_fixed_rows = true;
    const std::string attributes = Trim(source.substr(second_close + 1));
    result.emitted = result.label + "[" + std::to_string(result.row_count) + "]["
        + std::to_string(result.row_width) + "]" + (attributes.empty() ? "" : " " + attributes);
    return result;
}

std::vector<std::string> ExtractIncludeDirectives(const std::string &source)
{
    std::vector<std::string> includes;
    std::istringstream lines(source);
    std::string line;
    while (std::getline(lines, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        const std::string trimmed = Trim(line);
        if (trimmed.rfind("#include", 0) == 0)
            includes.push_back(trimmed);
    }
    return includes;
}

std::string StripLineComment(const std::string &source)
{
    bool in_string = false;
    bool escaped = false;
    for (std::size_t index = 0; index < source.size(); ++index) {
        const char value = source[index];
        if (in_string) {
            if (escaped)
                escaped = false;
            else if (value == '\\')
                escaped = true;
            else if (value == '"')
                in_string = false;
            continue;
        }
        if (value == '"') {
            in_string = true;
            continue;
        }
        if (value == '/' && index + 1 < source.size() && source[index + 1] == '/')
            return source.substr(0, index);
    }
    return source;
}

// Staff credits are maintained as one visible scrolling sequence rather than
// as separately named storage fields. First appearance determines physical
// field order; equal encoded rows share one field and pointer. The retail ROM
// confirms this rule and four-byte field alignment in all four regions.
struct StaffCreditsSource {
    std::vector<std::string> lines;
};

bool IsStaffCreditsSource(const std::string &source)
{
    return source.find("END_FOMT_STAFF_CREDITS") != std::string::npos;
}

StaffCreditsSource ParseStaffCreditsSource(const std::string &source)
{
    StaffCreditsSource result;
    bool started = false;
    bool closed = false;
    std::istringstream lines(source);
    std::string line;
    std::size_t line_number = 0;

    while (std::getline(lines, line)) {
        ++line_number;
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        const std::string trimmed = Trim(StripLineComment(line));
        if (trimmed.empty())
            continue;

        if (!started) {
            if (trimmed != "FOMT_STAFF_CREDITS") {
                throw std::runtime_error("line " + std::to_string(line_number)
                    + ": expected FOMT_STAFF_CREDITS at the start of the staff credits");
            }
            started = true;
            continue;
        }

        if (closed) {
            throw std::runtime_error("line " + std::to_string(line_number)
                + ": text after END_FOMT_STAFF_CREDITS");
        }
        if (trimmed == "END_FOMT_STAFF_CREDITS") {
            closed = true;
            continue;
        }
        result.lines.push_back(ParseStringLiteral(trimmed, line_number));
    }

    if (!started)
        throw std::runtime_error("staff-credit source has no FOMT_STAFF_CREDITS marker");
    if (!closed)
        throw std::runtime_error("staff-credit source has no END_FOMT_STAFF_CREDITS marker");
    if (result.lines.empty())
        throw std::runtime_error("staff-credit source has no visible rows");
    return result;
}

struct StaffCreditsRomLayout {
    std::uint32_t text_start;
    std::uint32_t table_start;
};

StaffCreditsRomLayout StaffCreditsLayoutForRegion(const std::string &region)
{
    if (region == "JP")
        return {0x000FB938, 0x000FBC88};
    if (region == "US")
        return {0x000FC0A4, 0x000FC4B4};
    if (region == "EU")
        return {0x000FC0F0, 0x000FC500};
    if (region == "DE")
        return {0x000FC7B0, 0x000FCBC0};
    throw std::runtime_error("staff-credit compilation requires region JP, US, EU, or DE");
}

std::uint32_t ReadLittleEndian32(const Bytes &source, std::size_t offset,
    const std::string &description)
{
    if (offset > source.size() || source.size() - offset < 4)
        throw std::runtime_error(description + " extends past the baseline ROM");
    return static_cast<std::uint32_t>(source[offset])
        | (static_cast<std::uint32_t>(source[offset + 1]) << 8)
        | (static_cast<std::uint32_t>(source[offset + 2]) << 16)
        | (static_cast<std::uint32_t>(source[offset + 3]) << 24);
}

struct StaffCreditsTextField {
    std::uint32_t address;
    std::size_t storage_size;
};

struct StaffCreditsBaseline {
    std::vector<std::uint32_t> row_addresses;
    std::vector<StaffCreditsTextField> fields;
    std::uint32_t table_end;
};

StaffCreditsBaseline ReadStaffCreditsBaseline(const Bytes &rom,
    const StaffCreditsRomLayout &layout)
{
    constexpr std::uint32_t kGbaRomBase = 0x08000000;
    if (layout.text_start >= layout.table_start || layout.table_start >= rom.size())
        throw std::runtime_error("invalid staff-credit baseline layout");

    StaffCreditsBaseline result;
    for (std::uint32_t offset = layout.table_start;; offset += 4) {
        const std::uint32_t pointer = ReadLittleEndian32(rom, offset,
            "staff-credit pointer table");
        if (pointer == 0) {
            result.table_end = offset + 4;
            break;
        }
        const std::uint32_t first = kGbaRomBase + layout.text_start;
        const std::uint32_t last = kGbaRomBase + layout.table_start;
        if (pointer < first || pointer >= last) {
            throw std::runtime_error("staff-credit pointer table references data outside its text pool");
        }
        result.row_addresses.push_back(pointer - kGbaRomBase);
    }
    if (result.row_addresses.empty())
        throw std::runtime_error("staff-credit pointer table has no rows");

    std::set<std::uint32_t> distinct_addresses(result.row_addresses.begin(),
        result.row_addresses.end());
    for (const std::uint32_t address : distinct_addresses) {
        const auto next = distinct_addresses.upper_bound(address);
        const std::uint32_t end = next == distinct_addresses.end()
            ? layout.table_start : *next;
        if (address >= end) {
            throw std::runtime_error("staff-credit text fields are not in ascending physical order");
        }
        const std::size_t storage_size = end - address;
        const auto first = rom.begin() + address;
        if (std::find(first, first + storage_size, 0) == first + storage_size) {
            throw std::runtime_error("staff-credit text field has no terminating zero");
        }
        result.fields.push_back({address, storage_size});
    }
    return result;
}

std::string StaffCreditsLineLabel(std::size_t source_line)
{
    std::string number = std::to_string(source_line);
    while (number.size() < 3)
        number.insert(number.begin(), '0');
    return "gText_StaffCredits_Line" + number;
}

struct StaffCreditsGeneratedField {
    Bytes bytes;
    std::string label;
};

std::string CompileStaffCredits(const std::string &source, const Charmap &charmap,
    bool standalone_output = true)
{
    const StaffCreditsSource credits = ParseStaffCreditsSource(source);
    std::map<Bytes, std::size_t> field_by_bytes;
    std::vector<StaffCreditsGeneratedField> fields;
    std::vector<std::size_t> row_fields;
    for (std::size_t row = 0; row < credits.lines.size(); ++row) {
        Bytes bytes;
        try {
            bytes = charmap.EncodeText(credits.lines[row]);
        } catch (const std::runtime_error &error) {
            throw std::runtime_error("staff-credit row " + std::to_string(row)
                + ": " + error.what());
        }

        const auto inserted = field_by_bytes.emplace(bytes, fields.size());
        if (inserted.second) {
            const std::string label = bytes.empty()
                ? "gText_StaffCredits_EmptyLine" : StaffCreditsLineLabel(row);
            fields.push_back({std::move(bytes), label});
        }
        row_fields.push_back(inserted.first->second);
    }

    std::ostringstream output;
    if (standalone_output) {
        // The standalone command writes a source file that will be passed
        // through CPP later, so its informational comment is safe there.
        output << "// Generated by fomt-text.  Do not edit.\n"
                  "#include \"staff_credits.hh\"\n\n";
    }
    for (const StaffCreditsGeneratedField &field : fields) {
        const std::size_t used_size = field.bytes.size() + 1;
        const std::size_t storage_size = used_size + (4 - used_size % 4) % 4;
        EmitStaffCreditsCppString(output, field.label, storage_size, field.bytes);
    }

    output << "extern char const * const gStaffCreditsLines[] = {\n";
    for (const std::size_t field : row_fields)
        output << "    " << fields[field].label << ".bytes,\n";
    // agbcp is pre-C++11; do not rely on prelude.h's nullptr compatibility
    // macro after lowering text into an already-preprocessed source stream.
    output << "    0,\n};\n";
    return output.str();
}

std::string CompileInlineStaffCredits(const StaffCreditsInlineInput &input,
    const Charmap &charmap)
{
    return CompileStaffCredits(input.source, charmap, false);
}

std::string QuoteFomtTextSource(const std::string &text)
{
    std::ostringstream output;
    output << '"';
    for (const char value : text) {
        if (value == '"')
            output << "\\\"";
        else if (value == '\n')
            output << "\\n";
        else if (value == '\r')
            output << "\\r";
        else
            output << value;
    }
    output << '"';
    return output.str();
}

std::string DecompileStaffCredits(const std::string &region, const Bytes &rom,
    const Charmap &charmap)
{
    const StaffCreditsBaseline baseline = ReadStaffCreditsBaseline(rom,
        StaffCreditsLayoutForRegion(region));
    std::map<std::uint32_t, std::string> text_by_address;
    for (const StaffCreditsTextField &field : baseline.fields) {
        const auto begin = rom.begin() + static_cast<std::ptrdiff_t>(field.address);
        const auto terminator = std::find(begin, begin + static_cast<std::ptrdiff_t>(field.storage_size), 0);
        if (terminator == begin + static_cast<std::ptrdiff_t>(field.storage_size)) {
            throw std::runtime_error("staff-credit text field has no terminating zero");
        }
        text_by_address.emplace(field.address, charmap.DecodeText(Bytes(begin, terminator)));
    }

    std::ostringstream output;
    output << "// Generated from the " << region << " baseline by fomt-text.\n"
              "// This is an editable fomt-text input, not a C++ translation unit.\n"
              "FOMT_STAFF_CREDITS\n";
    for (const std::uint32_t address : baseline.row_addresses)
        output << "    " << QuoteFomtTextSource(text_by_address.at(address)) << '\n';
    output << "END_FOMT_STAFF_CREDITS\n";
    return output.str();
}

std::string CompileCppTextInclude(const std::string &source, const Charmap &charmap)
{
    if (IsStaffCreditsSource(source))
        throw std::runtime_error("staff-credit source must be processed with the staff-credits command");
    ValidatePageBreakLayout(source);
    if (HasStructuredTextInitializer(source))
        return CompileCppStructuredTextSource(source, charmap);

    std::ostringstream output;
    output << "// Generated by fomt-text.  Do not edit.\n\n";
    const std::vector<std::string> includes = ExtractIncludeDirectives(source);
    for (const std::string &include : includes)
        output << include << '\n';
    if (!includes.empty())
        output << '\n';

    std::istringstream lines(source);
    std::string line;
    TextDeclarator current_declarator;
    std::string current_text;
    std::vector<Bytes> current_rows;
    bool has_current_declaration = false;
    bool current_has_string = false;
    bool current_string_emitted = false;
    bool copying_passthrough_declaration = false;
    std::size_t line_number = 0;

    const auto EmitCurrentString = [&]() {
        if (!has_current_declaration || !current_has_string || current_string_emitted)
            return;

        Bytes bytes;
        try {
            bytes = charmap.EncodeText(current_text);
        } catch (const std::runtime_error &error) {
            throw std::runtime_error("text label '" + current_declarator.label + "': " + error.what());
        }
        if (current_declarator.is_fixed_width
            && bytes.size() + 1 > current_declarator.fixed_width) {
            throw std::runtime_error("text label '" + current_declarator.label + "' encodes to "
                + std::to_string(bytes.size() + 1) + " bytes including its terminator; maximum is "
                + std::to_string(current_declarator.fixed_width));
        }
        EmitCppString(output, current_declarator.emitted, bytes,
            current_declarator.storage_class);
        current_string_emitted = true;
    };

    while (std::getline(lines, line)) {
        ++line_number;
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        const std::string trimmed = Trim(line);

        // Text modules may keep a ROM pointer word directly beside the text it
        // references.  It is ordinary C++, not text for the charmap to encode;
        // preserve the complete declaration so the compiler emits its relocation.
        if (copying_passthrough_declaration) {
            output << line << '\n';
            if (line.find(';') != std::string::npos)
                copying_passthrough_declaration = false;
            continue;
        }
        if (trimmed.empty() || trimmed.rfind("//", 0) == 0 || trimmed.front() == '#')
            continue;

        if (has_current_declaration && current_declarator.is_fixed_rows) {
            if (trimmed == "};") {
                if (current_rows.size() != current_declarator.row_count) {
                    throw std::runtime_error("line " + std::to_string(line_number) + ": text label '"
                        + current_declarator.label + "' has " + std::to_string(current_rows.size())
                        + " rows; expected " + std::to_string(current_declarator.row_count));
                }
                EmitCppStringRows(output, current_declarator.emitted, current_rows,
                    current_declarator.storage_class);
                has_current_declaration = false;
                current_rows.clear();
                continue;
            }

            std::string literal = trimmed;
            if (!literal.empty() && literal.back() == ',')
                literal = Trim(literal.substr(0, literal.size() - 1));
            const std::string text = ParseStringLiteral(literal, line_number);
            Bytes bytes;
            try {
                bytes = charmap.EncodeText(text);
            } catch (const std::runtime_error &error) {
                throw std::runtime_error("text label '" + current_declarator.label + "': " + error.what());
            }
            const bool has_explicit_terminator = std::find(bytes.begin(), bytes.end(), 0) != bytes.end();
            const std::size_t initialized_width = bytes.size() + (has_explicit_terminator ? 0 : 1);
            if (initialized_width > current_declarator.row_width) {
                throw std::runtime_error("line " + std::to_string(line_number) + ": text label '"
                    + current_declarator.label + "' row encodes to " + std::to_string(bytes.size() + 1)
                    + " bytes including its implicit terminator; maximum is "
                    + std::to_string(current_declarator.row_width));
            }
            if (current_rows.size() == current_declarator.row_count) {
                throw std::runtime_error("line " + std::to_string(line_number) + ": text label '"
                    + current_declarator.label + "' has more than "
                    + std::to_string(current_declarator.row_count) + " rows");
            }
            current_rows.push_back(std::move(bytes));
            continue;
        }

        constexpr char kDeclaration[] = "char const ";
        std::string declaration_line = trimmed;
        const bool is_extern_definition = declaration_line.rfind("extern ", 0) == 0;
        if (is_extern_definition)
            declaration_line = Trim(declaration_line.substr(sizeof("extern ") - 1));
        if (declaration_line.rfind(kDeclaration, 0) == 0) {
            if (has_current_declaration && !current_string_emitted) {
                throw std::runtime_error("line " + std::to_string(line_number) + ": text label '"
                    + current_declarator.label + "' has no terminating semicolon");
            }

            const std::string declaration = Trim(declaration_line.substr(sizeof(kDeclaration) - 1));
            const std::size_t equals = declaration.find('=');
            const std::string declarator = Trim(declaration.substr(0, equals));
            if (declarator.find('*') != std::string::npos) {
                output << line << '\n';
                if (line.find(';') == std::string::npos)
                    copying_passthrough_declaration = true;
                continue;
            }
            if (equals == std::string::npos) {
                throw std::runtime_error("line " + std::to_string(line_number)
                    + ": expected '=' in text declaration");
            }
            current_declarator = ParseTextDeclarator(declarator, line_number);
            current_declarator.storage_class = is_extern_definition ? "extern " : "";
            has_current_declaration = true;
            current_has_string = false;
            current_string_emitted = false;
            current_text.clear();
            current_rows.clear();

            const std::string initial_literal = Trim(declaration.substr(equals + 1));
            if (current_declarator.is_fixed_rows) {
                if (initial_literal != "{") {
                    throw std::runtime_error("line " + std::to_string(line_number) + ": fixed-row text label '"
                        + current_declarator.label + "' must begin with '{'");
                }
                continue;
            }
            if (!initial_literal.empty()) {
                bool terminated = false;
                std::string literal = initial_literal;
                if (literal.back() == ';') {
                    terminated = true;
                    literal = Trim(literal.substr(0, literal.size() - 1));
                }
                current_text = ParseStringLiteral(literal, line_number);
                current_has_string = true;
                if (terminated)
                    EmitCurrentString();
            }
            continue;
        }

        if (!trimmed.empty() && trimmed.front() == '"') {
            if (!has_current_declaration || current_string_emitted) {
                throw std::runtime_error("line " + std::to_string(line_number)
                    + ": string literal must follow an unfinished text declaration");
            }
            bool terminated = false;
            std::string literal = trimmed;
            if (literal.back() == ';') {
                terminated = true;
                literal = Trim(literal.substr(0, literal.size() - 1));
            }
            current_text += ParseStringLiteral(literal, line_number);
            current_has_string = true;
            if (terminated)
                EmitCurrentString();
            continue;
        }

        throw std::runtime_error("line " + std::to_string(line_number)
            + ": expected a char const text declaration or quoted string continuation");
    }

    if (has_current_declaration && current_declarator.is_fixed_rows) {
        throw std::runtime_error("text label '" + current_declarator.label
            + "' has no closing '};'");
    }
    if (has_current_declaration && !current_string_emitted) {
        if (!current_has_string)
            throw std::runtime_error("label '" + current_declarator.label + "' has no text string");
        throw std::runtime_error("label '" + current_declarator.label + "' has no terminating semicolon");
    }
    EmitCurrentString();
    return output.str();
}

void Require(bool condition, const std::string &message)
{
    if (!condition)
        throw std::runtime_error("self-test failed: " + message);
}

void SelfTest()
{
    const std::string map_source = "05={Press}\n0A=\\n\n0C=\\p\n0D=\\r\n20= \n41=A\n42=B\n43=C\n";
    const Charmap map = Charmap::Parse(map_source);
    Require(map.EncodeText("A\\nB\\xFE") == Bytes{0x41, 0x0A, 0x42, 0xFE},
        "named controls and explicit bytes do not encode");
    Require(map.DecodeText(Bytes{0x41, 0x0A, 0xFE}) == "A\\n\\xFE",
        "unknown bytes do not round-trip as escapes");
    const std::string regional_map =
        "# ordinary map comment\n"
        "#if defined(LANGUAGE_US) || defined(LANGUAGE_EU)\n"
        "B1=U\n"
        "#elif defined(LANGUAGE_JP)\n"
        "B1=J\n"
        "#endif\n";
    const Charmap us_map = Charmap::Parse(regional_map, CharmapDefines("US"));
    const Charmap jp_map = Charmap::Parse(regional_map, CharmapDefines("JP"));
    Require(us_map.EncodeText("U") == Bytes{0xB1}
            && jp_map.EncodeText("J") == Bytes{0xB1},
        "regional charmap conditionals did not select the requested mapping");
    Require(GuideLineLabel("example", 1, "") == "gText_ReferenceGuide_EmptyLine",
        "empty guide text did not use the global layout label");
    Require(GuideLineLabel("example", 1, "\xE3\x80\x80")
            == "gText_ReferenceGuide_IndentedEmptyLine",
        "indented empty guide text did not use the global layout label");
    Require(GuideLineLabel("example", 1, RepeatGuideText("\xEF\xBC\x8D", 14))
            == "gText_ReferenceGuide_SectionDivider",
        "guide divider did not use the global layout label");
    Require(GuideLineLabel("example", 0, "A")
            == "gText_example_Title",
        "guide title did not use the Title label");
    Require(GuideLineLabel("example", 5, "C")
            == "gText_example_Line05",
        "guide line labels did not retain their physical slot number");

    const std::string generated = CompileCppTextInclude(
        "char const gText_Test[] =\n"
        "    \"A\\n\"\n"
        "    \"B\";\n", map);
    Require(generated.find("char const gText_Test[]") != std::string::npos,
        "generated C++ text symbol is missing");
    Require(generated.find("\\x41\\x0A\\x42") != std::string::npos,
        "generated C++ text bytes are wrong");
    Require(generated.find(".align") == std::string::npos,
        "generated C++ text must not emit assembler alignment");

    const std::string generated_page_break = CompileCppTextInclude(
        "char const gText_PageBreak[] =\r\n"
        "    \"A{Press}\\p\"\r\n"
        "    \"B\";\r\n", map);
    Require(generated_page_break.find("\\x41\\x05\\x0C\\x42") != std::string::npos,
        "trailing page-break text did not encode");

    const std::string generated_text_reference = CompileCppTextInclude(
        "#include \"test.hh\"\n"
        "char const gText_TestReference[] = \"A\";\n"
        "char const * const gTestTextReference =\n"
        "    gText_TestReference;\n", map);
    Require(generated_text_reference.find("char const * const gTestTextReference =\n"
                                         "    gText_TestReference;") != std::string::npos,
        "text-reference pointer declaration was not preserved");

    const std::string generated_external_text = CompileCppTextInclude(
        "extern char const gText_External[] = \"A\";\n", map);
    Require(generated_external_text.find("extern char const gText_External[]")
            != std::string::npos,
        "external text definition lost its linkage");

    bool rejected_inline_page_break = false;
    try {
        static_cast<void>(CompileCppTextInclude(
            "char const gText_InlinePageBreak[] =\n"
            "    \"\\pA\";\n", map));
    } catch (const std::runtime_error &) {
        rejected_inline_page_break = true;
    }
    Require(rejected_inline_page_break, "inline page-break text was accepted");

    bool rejected_empty_page_break_line = false;
    try {
        static_cast<void>(CompileCppTextInclude(
            "char const gText_EmptyPageBreakLine[] =\n"
            "    \"\\p\"\n"
            "    \"\"\n"
            "    \"A\";\n", map));
    } catch (const std::runtime_error &) {
        rejected_empty_page_break_line = true;
    }
    Require(rejected_empty_page_break_line, "empty text after a page break was accepted");

    bool rejected_unsplit_page_break = false;
    try {
        static_cast<void>(CompileCppTextInclude(
            "char const gText_UnsplitPageBreak[] =\n"
            "    \"A\\p\" \"B\";\n", map));
    } catch (const std::runtime_error &) {
        rejected_unsplit_page_break = true;
    }
    Require(rejected_unsplit_page_break, "text after a page break stayed on the same source line");

    const std::string generated_inline = CompileCppTextInclude(
        "#include \"test.hh\"\n"
        "struct TestEntry { char name[8]; u32 value; };\n"
        "TestEntry const gTestEntries[] SECTION(\".rodata.test\") = {\n"
        "    { \"A\\n\" \"B\", 3 },\n"
        "};\n"
        "char const gText_TestStandalone[] SECTION(\".rodata.test\") = \"C\";\n", map);
    Require(generated_inline.find("TestEntry const gTestEntries[]") != std::string::npos,
        "structured text source did not preserve its C++ table declaration");
    Require(generated_inline.find("SECTION(\".rodata.test\")") != std::string::npos,
        "structured text source did not preserve its section declaration");
    Require(generated_inline.find("\\x41\\x0A") != std::string::npos
            && generated_inline.find("\\x42") != std::string::npos,
        "structured C++ text bytes are wrong");
    Require(generated_inline.find("gText_TestStandalone") != std::string::npos
            && generated_inline.find("\\x43") != std::string::npos,
        "structured source did not encode a direct text declaration");

    const std::string generic_source =
        "#include \"test.hh\"\n"
        "struct TestPointer { char const *text; };\n"
        "char const gText_Generic[] ALIGN(4) = \"A\\p\";\n"
        "TestPointer const gGenericPointers[] = { { gText_Generic } };\n"
        "char const * const gGenericTextReference = gText_Generic;\n";
    const std::string generated_generic = CompileCppSourceText(generic_source, map);
    Require(generated_generic.find("#include \"test.hh\"") != std::string::npos,
        "generic source pass changed a preprocessor directive");
    Require(generated_generic.find("ALIGN(4)") != std::string::npos,
        "generic source pass changed an explicit alignment attribute");
    Require(generated_generic.find("TestPointer const gGenericPointers[]") != std::string::npos,
        "generic source pass changed a non-text structure initializer");
    Require(generated_generic.find("\"\\x41\\x0C\"") != std::string::npos,
        "generic source pass did not encode a text control");

    const std::string generic_linkage_source =
        "extern \"C\" {\n"
        "char const gText_Linkage[] = \"A\";\n"
        "}\n";
    const std::string generated_linkage = CompileCppSourceText(generic_linkage_source, map);
    Require(generated_linkage.find("extern \"C\"") != std::string::npos,
        "generic source pass changed a C++ linkage specifier");
    Require(generated_linkage.find("gText_Linkage[] = \"\\x41\"") != std::string::npos,
        "generic source pass did not encode text inside a C++ linkage block");

    const Charmap glyph_map = Charmap::Parse(
        "20= \n30=0\n824F=\xEF\xBC\x90\n");
    const std::string generated_glyph = CompileCppSourceText(
        "u16 const gGlyph[] = { \"0 \xEF\xBC\x90\", 0 };\n", glyph_map);
    Require(generated_glyph.find("0x0030, 0x0020, 0x824F, 0") != std::string::npos,
        "direct u16 glyph text did not become mapped halfword codes");

    const std::string generated_glyph_sequence = CompileCppSourceText(
        "u16 const gGlyph[] = { \"0 \xEF\xBC\x90\" };\n", glyph_map);
    Require(generated_glyph_sequence.find("0x0030, 0x0020, 0x824F") != std::string::npos
            && generated_glyph_sequence.find("0x0000") == std::string::npos,
        "direct u16 glyph sequence unexpectedly added a terminator");

    const std::string generated_glyph_bytes = CompileCppSourceText(
        "u8 const gGlyphBytes[] = { \"0\\xBF\", 0 };\n", glyph_map);
    Require(generated_glyph_bytes.find("0x30, 0xBF, 0") != std::string::npos,
        "direct u8 glyph text did not become mapped byte codes");

    const std::string generic_section_source =
        "char const gText_Sectioned[] __attribute__((section(\".rodata.example\"))) = \"A\";\n";
    const std::string generated_generic_section =
        CompileCppSourceText(generic_section_source, map);
    Require(generated_generic_section.find("section(\".rodata.example\")") != std::string::npos,
        "generic source pass changed a compiler section name");
    Require(generated_generic_section.find("= \"\\x41\"") != std::string::npos,
        "generic source pass did not encode a sectioned game string");

    const std::string generic_inline_asm =
        "asm(\"    .global \\\\name\\n\");\n";
    Require(CompileCppSourceText(generic_inline_asm, map) == generic_inline_asm,
        "generic source pass changed an inline assembler string");

    const std::string generic_literal_backslash =
        "char const gText_Backslash[] = \"\\\\A\";\n";
    const std::string generated_literal_backslash =
        CompileCppSourceText(generic_literal_backslash, map);
    Require(generated_literal_backslash.find("\"\\x5C\\x41\"") != std::string::npos,
        "generic source pass treated a literal backslash as a text control prefix");

    const std::string guide = CompileCppSourceText(
        "typedef char const * const ReferenceGuide[];\n"
        "ReferenceGuide gFirst = {\"A\", \"B\", 0, \"C\", nullptr, };\n"
        "extern u32 const gap = 0;\n"
        "ReferenceGuide gOther = {\"A\", \"B\" \"C\", 0};\n"
        "char const * const * const directory[] = {gOther, gFirst};\n", map);
    const auto directory = guide.find("directory[] = {gOther, gFirst}");
    const auto first = guide.find("gText_First_Title =");
    const auto table = guide.find("extern ReferenceGuide gFirst =");
    const auto gap = guide.find("gap = 0;");
    const auto other = guide.find("extern ReferenceGuide gOther =");
    Require(directory < first && first < table && table < gap && gap < other
            && other != std::string::npos, "guide directory or article order changed");
    Require(guide.find("gText_First_Line01.bytes,\n    0,\n    gText_First_Line02.bytes,")
            != std::string::npos, "embedded guide terminator was lost");
    Require(guide.find("gText_First_Title.bytes,", other) != std::string::npos
            && guide.find("gText_Other_Title") == std::string::npos,
        "identical guide strings did not share their storage");
    for (const std::string bad : {"ReferenceGuide book = {\"A\"};",
             "ReferenceGuide book = {0};", "ReferenceGuide book = {\"A\", bad, 0};"}) {
        bool rejected = false;
        try {
            CompileCppSourceText(bad, map);
        } catch (const std::runtime_error &) {
            rejected = true;
        }
        Require(rejected, "malformed guide initializer accepted");
    }

    const std::string generated_credits = CompileStaffCredits(
        "FOMT_STAFF_CREDITS\n"
        "    \"A\"\n"
        "    \"\"\n"
        "    \"A\"\n"
        "    \"B\"\n"
        "    \"\"\n"
        "END_FOMT_STAFF_CREDITS\n", map);
    const std::size_t credit_first = generated_credits.find("gText_StaffCredits_Line000 __attribute__");
    const std::size_t credit_empty = generated_credits.find("gText_StaffCredits_EmptyLine __attribute__");
    const std::size_t credit_second = generated_credits.find("gText_StaffCredits_Line003 __attribute__");
    Require(credit_first != std::string::npos && credit_empty != std::string::npos
            && credit_second != std::string::npos && credit_first < credit_empty
            && credit_empty < credit_second,
        "staff-credit fields did not follow first appearance order");
    Require(generated_credits.find("StaffCreditsTextStorage<4> const gText_StaffCredits_Line000")
            != std::string::npos,
        "staff-credit field did not include its terminator and four-byte alignment");
    Require(generated_credits.find("gText_StaffCredits_Line002") == std::string::npos
            && generated_credits.find("gText_StaffCredits_Line000.bytes",
                   generated_credits.find("gText_StaffCredits_Line000.bytes") + 1)
                   != std::string::npos,
        "staff-credit duplicate row did not reuse the first text pointer");

    const std::string generated_rows = CompileCppTextInclude(
        "char const gText_TestRows[2][2] = {\n"
        "    \"A\",\n"
        "    \"B\"\n"
        "};\n", map);
    Require(generated_rows.find("char const gText_TestRows[2][2]") != std::string::npos,
        "generated fixed-row C++ text symbol is missing");
    Require(generated_rows.find("\\x41") != std::string::npos
            && generated_rows.find("\\x42") != std::string::npos,
        "generated fixed-row C++ text bytes are wrong");

    const std::string generated_padded_rows = CompileCppTextInclude(
        "char const gText_TestPaddedRows[2][4] = {\n"
        "    \"A\",\n"
        "    \"B\"\n"
        "};\n", map);
    Require(generated_padded_rows.find("char const gText_TestPaddedRows[2][4]")
            != std::string::npos,
        "generated zero-padded fixed-row C++ text symbol is missing");

    const std::string generated_embedded_terminator = CompileCppTextInclude(
        "char const gText_TestEmbeddedTerminator[1][3] = {\n"
        "    \"A\\x00B\"\n"
        "};\n", map);
    Require(generated_embedded_terminator.find("\\x41\\x00\\x42") != std::string::npos,
        "generated fixed-row C++ text lost its explicit terminator");

    const std::string generated_fixed_width = CompileCppTextInclude(
        "char const gText_TestFixed[4] =\n"
        "    \"A\";\n", map);
    Require(generated_fixed_width.find("char const gText_TestFixed[4]") != std::string::npos,
        "generated fixed-width C++ text declaration is missing");

    bool rejected_overflow = false;
    try {
        static_cast<void>(CompileCppTextInclude(
            "char const gText_TestOverflow[2] =\n"
            "    \"AB\";\n", map));
    } catch (const std::runtime_error &) {
        rejected_overflow = true;
    }
    Require(rejected_overflow, "fixed-width text overflow was accepted");

    bool rejected_unmapped = false;
    try {
        static_cast<void>(map.EncodeText("Z"));
    } catch (const std::runtime_error &) {
        rejected_unmapped = true;
    }
    Require(rejected_unmapped, "unmapped text was accepted");

}

const char *Usage()
{
    return "usage:\n"
           "  fomt-text self-test\n"
           "  fomt-text validate CHARMAP REGION\n"
           "  fomt-text encode CHARMAP REGION INPUT OUTPUT\n"
           "  fomt-text decode CHARMAP REGION INPUT OUTPUT\n"
           "  fomt-text source CHARMAP REGION INPUT OUTPUT [STAFF_CREDITS_SOURCE]\n"
           "  fomt-text cpp CHARMAP REGION INPUT OUTPUT\n"
           "  fomt-text staff-credits CHARMAP REGION INPUT OUTPUT\n"
           "  fomt-text staff-credits-decode CHARMAP REGION BASEROM OUTPUT\n";
}

int Run(int argc, char **argv)
{
    if (argc < 2)
        throw std::runtime_error(Usage());

    if (argc == 2 && std::string(argv[1]) == "self-test") {
        SelfTest();
        std::cout << "fomt-text: self-test passed\n";
        return 0;
    }
    if (argc == 4 && std::string(argv[1]) == "validate") {
        const Charmap charmap = Charmap::Parse(ReadTextFile(argv[2]), CharmapDefines(argv[3]));
        std::cout << "fomt-text: " << charmap.EntryCount() << " charmap entries validated\n";
        return 0;
    }
    if (argc == 6 && std::string(argv[1]) == "staff-credits") {
        const std::string region = argv[3];
        const Charmap charmap = Charmap::Parse(ReadTextFile(argv[2]), CharmapDefines(region));
        WriteTextFile(argv[5], CompileStaffCredits(ReadTextFile(argv[4]), charmap));
        return 0;
    }
    if (argc == 6 && std::string(argv[1]) == "staff-credits-decode") {
        const std::string region = argv[3];
        const Charmap charmap = Charmap::Parse(ReadTextFile(argv[2]), CharmapDefines(region));
        WriteTextFile(argv[5], DecompileStaffCredits(region, ReadBinaryFile(argv[4]), charmap));
        return 0;
    }
    const std::string command = argv[1];
    if (argc != 6 && !(argc == 7 && command == "source"))
        throw std::runtime_error(Usage());

    const Charmap charmap = Charmap::Parse(ReadTextFile(argv[2]), CharmapDefines(argv[3]));
    const std::filesystem::path input = argv[4];
    const std::filesystem::path output = argv[5];
    if (command == "encode") {
        std::string text = ReadTextFile(input);
        while (!text.empty() && (text.back() == '\r' || text.back() == '\n'))
            text.pop_back();
        WriteBinaryFile(output, charmap.EncodeText(text));
        return 0;
    }
    if (command == "decode") {
        WriteTextFile(output, charmap.DecodeText(ReadBinaryFile(input)));
        return 0;
    }
    if (command == "source") {
        StaffCreditsInlineInput staff_credits;
        StaffCreditsInlineInput const *staff_credits_input = nullptr;
        if (argc == 7) {
            staff_credits.source = ReadTextFile(argv[6]);
            staff_credits_input = &staff_credits;
        }
        WriteTextFile(output, CompileCppSourceText(ReadTextFile(input), charmap,
            staff_credits_input));
        return 0;
    }
    if (command == "cpp") {
        WriteTextFile(output, CompileCppTextInclude(ReadTextFile(input), charmap));
        return 0;
    }
    throw std::runtime_error(Usage());
}

} // namespace

int main(int argc, char **argv)
{
    try {
        return Run(argc, argv);
    } catch (const std::exception &error) {
        std::cerr << "fomt-text: " << error.what() << '\n';
        return 2;
    }
}
