#ifndef GUARD_REGION_H
#define GUARD_REGION_H

#if (defined(REGION_US) + defined(REGION_JP)) != 1
#error "Define exactly one of REGION_US or REGION_JP"
#endif

#ifndef FOMT_BASE_DIR
#if defined(REGION_US)
#define FOMT_BASE_DIR us
#elif defined(REGION_JP)
#define FOMT_BASE_DIR jp
#endif
#endif

#define FOMT_LANGUAGE_DIR FOMT_BASE_DIR

#define FOMT_TEXT_INCLUDE_PATH(region, file) <text/region/file>
#define FOMT_TEXT_INCLUDE_EXPAND(region, file) FOMT_TEXT_INCLUDE_PATH(region, file)
#define FOMT_TEXT_INCLUDE(file) FOMT_TEXT_INCLUDE_EXPAND(FOMT_LANGUAGE_DIR, file)
#define FOMT_BASE_TEXT_INCLUDE(file) FOMT_TEXT_INCLUDE_EXPAND(FOMT_BASE_DIR, file)

#endif // GUARD_REGION_H
