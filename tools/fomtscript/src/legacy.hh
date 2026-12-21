#ifndef FOMTSCRIPT_LEGACY_HH
#define FOMTSCRIPT_LEGACY_HH

#include "script_c.hh"

namespace fomtscript
{
struct LegacyContext
{
    ConstScope scope;
    std::vector<NamedScript> scripts;
};
LegacyContext parse_legacy(std::string_view source,
                           const Charmap *map = nullptr,
                           const ConstScope &scope = {},
                           bool allow_scripts = true);
} // namespace fomtscript
#endif
