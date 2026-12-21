#ifndef FOMTSCRIPT_SYMBOLS_HH
#define FOMTSCRIPT_SYMBOLS_HH

#include "io.hh"
#include <vector>

namespace fomtscript
{
void generate_symbol_tables(const std::vector<fs::path> &roms, const fs::path &output);
} // namespace fomtscript
#endif
