/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object009690d0.h"

/* derived names: the object's five lists of counted references at +0x1e8,
 * +0x200, +0x218, +0x230 and +0x248 are given a new size: nothing when the
 * first already has it; else each is cleared to that capacity
 * (FUN_0138c8d0 with the size, `mov esi, r14d`: the array's clear(unsigned)
 * called with a size that is not a constant, five times), its count set and
 * its entries nulled; with a size of 0 the last four are cleared with 0.
 * Then the 0x210-byte object at +0x5b0 is created when there is none (the
 * vtable 0x16b9290). The object is Object009690d0's target
 * (tlg_game_object009690d0.h). */
// NONMATCHING: only the five lists' clear to the new capacity is written
// (the counts, the nulled entries and the object at +0x5b0 are not).
void FUN_00cca460(Target009690d0 *target, unsigned size)
{
    if (target->slots1e8.size() == size)
        return;
    target->slots1e8.clear(size);
    target->slots200.clear(size);
    target->slots218.clear(size);
    target->slots230.clear(size);
    target->slots248.clear(size);
}
