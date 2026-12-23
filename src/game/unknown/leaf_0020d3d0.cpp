/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_heaps057c9f40.h"
#include "tlg_game_node.h"

/* derived name: the heaps of the jobs that work on the mesh sections, one for
 * each (FUN_001bd010 makes them, 0x1be030): the function reaches the array
 * directly, so it is the file's own object (D17). The array's append over
 * this class has this one caller, and the link inlines it here, where the
 * append over a class other units append too stays a call (FUN_0138e360) */
static Array05943280<Ref00503fb0<Object016b8bb0>> D_57c9f58;

void FUN_0020d3d0(const Ref00503fb0<Object016b8bb0> &heap) /* derived name */
{
    D_57c9f58.push(heap);
}
