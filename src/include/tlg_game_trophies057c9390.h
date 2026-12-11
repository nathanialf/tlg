/* src/include/tlg_game_trophies057c9390.h: the counts of the trophies whose
 * parts are counted (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_TROPHIES057C9390_H
#define TLG_GAME_TROPHIES057C9390_H

#include <stddef.h>

#include "tlg_game_array.h"

/* derived names: the record at +0x30 of the record at +0x108 of the object
 * the pointer at 0x57c9390 holds: an array of counts for each trophy whose
 * parts are counted, named by the trophy string its script function hands
 * FUN_00a1cb50 with it (FUN_001b3120 "TROPHY_All_Hints", FUN_001b33b0
 * "TROPHY_Head_in_All_Holes", FUN_001b3220 "TROPHY_All_Barrels_Eaten",
 * FUN_001b3500 "TROPHY_Touch_All_Gryphons", FUN_00a932b0 by its index). The
 * rest is not traced. */
struct Trophies057c9390 { /* derived name */
    u8 unknown0[0x98];
    Array05943280<int> hints; /* +0x98 */
    u8 unknownb0[0x20];
    Array05943280<int> holes;    /* +0xd0 */
    Array05943280<int> barrels;  /* +0xe8 */
    Array05943280<int> gryphons; /* +0x100 */
};

static_assert(offsetof(Trophies057c9390, holes) == 0xd0 &&
                  offsetof(Trophies057c9390, gryphons) == 0x100,
              "Trophies057c9390");

/* derived name: the count at `index` raised; an index past the counts is
 * reported with the trophy's name (FUN_01331840 into a 0x1000-byte buffer);
 * the first time a part is counted the number counted goes to FUN_00a1cd10
 * with the trophy, and when no part is left uncounted the trophy is given
 * (FUN_00cb5f90) */
void FUN_00a1cb50(Array05943280<int> *counts, int index, const char *trophy);

/* derived name: the same over the game progress's counts (the count at
 * `index` raised, `cmp edx, ecx; jbe` then `lea esi, [rax+1]` at 0xa19117;
 * an index past the counts reported with the name through FUN_01331840 at
 * 0xa191f6); not written yet */
void FUN_00a190f0(Array05943280<int> *counts, int index, const char *trophy);

#endif
