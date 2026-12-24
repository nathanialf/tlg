/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_stream00c24ff0.h"

/* derived name: the stream padded to a multiple of 32 bytes. Called from
 * FUN_00cfcfe0. */
void FUN_00c24ff0(Stream00c24ff0 *self)
{
    self->padTo(32);
}
