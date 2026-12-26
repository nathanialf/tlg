/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00215f30: 112 of 116 aligned, 457 of 441 bytes: 0x216043 copies the array's address once ahead of the branch, here each arm does (r10d for r9d, r9 for r8). */
#include "tlg_game_array01343a80.h"
#include "tlg_game_collection00214e10.h"
#include "tlg_game_node.h"

/* derived name: a collection of kind 2 takes a copy of the array: its query's
 * array assigned from it (the assignment inlined: the elements released,
 * the capacity made the count, each reference copied) */
void FUN_00215f30(Object00214e10 *self,
                  const RefArray0134f620<Counted00760920> &objects) /* derived name */
{
    if (self->unknown8 == 2)
        self->held120->references18 = objects;
}
