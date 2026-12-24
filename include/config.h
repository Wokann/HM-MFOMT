#ifndef GUARD_CONFIG_H
#define GUARD_CONFIG_H

// Uncomment to use C implementations that do not match the original ROM.
//#define NONMATCHING

// Uncomment to enable optional fixes for retail game bugs.
//#define BUGFIX

// Share game logic across languages and enable the original bug fixes.
//#define I18N

#if defined(I18N) && !defined(BUGFIX)
#define BUGFIX
#endif

#endif // GUARD_CONFIG_H
