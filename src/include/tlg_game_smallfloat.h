/* src/include/tlg_game_smallfloat.h: the widths of the small floats a
 * float is packed into (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_SMALLFLOAT_H
#define TLG_GAME_SMALLFLOAT_H

#include "tlg_types.h"

/* derived names: the sign's, the exponent's and the mantissa's bits of a
 * small float (an entry of the table at 0x15256a0, indexed by a component's
 * format: 10 and 11 are (0, 5, 5) and (0, 5, 6), 16 the half (1, 5, 10)) */
struct SmallFloatFormat01329790 { /* derived name */
    u8 signBits;
    u8 exponentBits;
    u8 mantissaBits;
};

/* derived name: a float packed into a small float of the given widths
 * (leaf_01329790.cpp) */
u32 FUN_01329790(int signBits, int exponentBits, int mantissaBits, float value);

#endif
