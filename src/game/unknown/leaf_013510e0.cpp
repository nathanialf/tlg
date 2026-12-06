/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"

/* FUN_013510e0: a run of Object016cade0 commands copied into the command queue
 * under its lock (tlg_game_object01388080.h's push of a run), called by
 * FUN_004a3870, FUN_0072e720, FUN_008380b0 and more. The queue's own unit is not found. */
template void CommandQueue05938c40::push<Object016cade0>(const Object016cade0 *, u32);
