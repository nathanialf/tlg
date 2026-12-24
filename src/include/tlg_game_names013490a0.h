/* src/include/tlg_game_names013490a0.h: a record of nine names (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_NAMES013490A0_H
#define TLG_GAME_NAMES013490A0_H

#include "tlg_game_name.h"

/* derived names: a range of values of a link (48 bytes; Object016c72b8 holds
 * an array of them, the script's "Ai2RegisterCondorTransitionMarker",
 * FUN_00295010, appends one): from `low` up to `high` (a negative high has no
 * bound: 99999), and nine names in the places of the link's own nine, each
 * with its bit in the flags when the range has it (0x295331 to 0x295337: the
 * bit of the index set, 0x295396: the name at +0xc by the same index). Its
 * destructor is FUN_013490a0 (leaf_013490a0.cpp), the last name first. */
struct Names013490a0 { /* derived name */

    /* zeroed whole (0x295150 and 0x295159, 32 bytes each, from +0x0 and +0x10) */
    Names013490a0() : low(0), high(0), flags(0) {}

    ~Names013490a0();

    int low;        /* +0x0 */
    int high;       /* +0x4 */
    unsigned flags; /* +0x8: bit i, the range has the name at i */
    Name names[9];  /* +0xc */
};

#endif
