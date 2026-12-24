#ifndef GUARD_REGION_H
#define GUARD_REGION_H

#if (defined(ROM_REGION_US) + defined(ROM_REGION_JP)) != 1
#error "Define exactly one of ROM_REGION_US or ROM_REGION_JP"
#endif

#include "config.h"

#define FOMT_TEXT_INCLUDE_PATH(language, file) <text/language/file>
#define FOMT_TEXT_INCLUDE_EXPAND(language, file) FOMT_TEXT_INCLUDE_PATH(language, file)
#define FOMT_TEXT_INCLUDE(file) FOMT_TEXT_INCLUDE_EXPAND(FOMT_LANGUAGE_DIR, file)

#endif // GUARD_REGION_H
