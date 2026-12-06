/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"

/* FUN_0136a5a0: a run of Object016cb850 commands copied into the command queue
 * under its lock (tlg_game_object01388080.h's push of a run), called by
 * FUN_00729190, FUN_00729f90, FUN_00759ff0 and FUN_00a092d0. The queue's own unit is not found. */
template void CommandQueue05938c40::push<Object016cb850>(const Object016cb850 *, u32);
