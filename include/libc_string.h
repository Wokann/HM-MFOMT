#ifndef LIBC_STRING_H
#define LIBC_STRING_H

/*
 * Copyright (c) 1994, 1997 Cygnus Solutions.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms are permitted
 * provided that the above copyright notice and this paragraph are
 * duplicated in all such forms and that any documentation,
 * advertising materials, and other materials related to such
 * distribution and use acknowledge that the software was developed
 * at Cygnus Solutions. Cygnus Solutions may not be used to
 * endorse or promote products derived from this software without
 * specific prior written permission.
 * THIS SOFTWARE IS PROVIDED ``AS IS'' AND WITHOUT ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, WITHOUT LIMITATION, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

 */

#define LIBC_STRING_WORD_BYTES sizeof(long)
#define LIBC_STRING_BLOCK_BYTES (LIBC_STRING_WORD_BYTES * 4)
#define LIBC_STRING_PAIR_UNALIGNED(x, y) \
    (((long)(x) & (LIBC_STRING_WORD_BYTES - 1)) | ((long)(y) & (LIBC_STRING_WORD_BYTES - 1)))
#define LIBC_STRING_WORD_ALIGNED(x) (((long)(x) & (LIBC_STRING_WORD_BYTES - 1)) == 0)
#define LIBC_STRING_HAS_ZERO_BYTE(x) (((x) - 0x01010101) & ~(x) & 0x80808080)

#endif // LIBC_STRING_H
