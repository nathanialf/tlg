/* src/include/tlg_game_shiftedenumeration.h: the base of the tables whose
 * values are a few bits of a word (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_SHIFTEDENUMERATION_H
#define TLG_GAME_SHIFTEDENUMERATION_H

#include "tlg_game_enumeration00e78f90.h"

/* derived names: kind 3 of the base, which the script's tables call shifted:
 * a value is `bits` bits of a word of four bytes, `shift` bits up. FUN_0069d690
 * makes nine of them for the fields of one word (0x6a1404 to 0x6a1685), each
 * with a vtable of its own (0x16ce728 to 0x16ce8e8): shift and bits 0 and 6,
 * 6 and 3, 9 to 13 and 1, 14 and 2, 16 and 5, the count 1 << bits in all.
 * INFERRED from the order of the stores, the same at the nine and at
 * FUN_0085eb50's 0x8643d0: the bits (+0x18) stand ahead of the vptr of the
 * class made, so a class between it and the base sets them. No vtable of
 * this one is stored in the base */
class ShiftedEnumeration : public Enumeration00e78f90 /* derived name */
{
  public:
    ShiftedEnumeration(int shift_, int bits_)
        : Enumeration00e78f90(3, sizeof(u32)), shift(shift_), bits(bits_)
    {
    }

    int shift; /* +0x14 */
    int bits;  /* +0x18 */
};

#endif
