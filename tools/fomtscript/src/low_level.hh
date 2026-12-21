#ifndef FOMTSCRIPT_LOW_LEVEL_HH
#define FOMTSCRIPT_LOW_LEVEL_HH

#include "lexer.hh"

namespace fomtscript
{
Script parse_ir(Tokens &tokens);
std::string format_ir(const Script &script, unsigned indent = 0, const Charmap *map = nullptr);
} // namespace fomtscript
#endif
