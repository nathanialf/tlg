/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00215f30: the array assignment's copy loop (pre-screen 68/116: the base keeps the index in ecx and raises the reference in line); 4/116 in the module, not worked there. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_collection00214e10.h"
#include "tlg_game_node.h"

/* derived name: a collection of kind 2 takes a copy of the array: its query's
 * array assigned from it (the assignment inlined: the elements released,
 * the capacity made the count, each reference copied) */
void FUN_00215f30(Object00214e10 *self,
                  const Array01343a80<Ref00503fb0<Object016b9108>> &objects) /* derived name */
{
    if (self->unknown8 == 2)
        self->held120->references18 = objects;
}
