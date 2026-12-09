/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"

/* derived names: FUN_00c149a0 appends an index to an array unless the
 * array holds it already (tlg_game_array.h's addUnique over int), out of
 * line: the array's own member, instantiated here until its callers are
 * written, FUN_00c14850 and FUN_00d4a7a0 (int: FUN_00c14850 passes its
 * unsigned counter as a temporary, stored just before the call). Both are
 * needed: with one caller in the module the link inlines the member into it
 * and deletes it (round 559D: FUN_00c14850 written alone held it inlined;
 * with a second caller it was equal). */
// NONMATCHING: equal as a single unit since round 1653E (69 instructions, 220 bytes: the template
// assigns a trivially copied element); no row until FUN_00d4a7a0, the second caller, is written:
// with FUN_00c14850 alone in the module the link inlines the member and deletes it (round 559D).
template void Array05943280<int>::addUnique(const int &);
