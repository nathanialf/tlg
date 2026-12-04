/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_hks.h"

/* derived name: reads the reader's argument as a float: a number (tag 3)
 * is stored (0 outside the frame); anything else leaves the value as it
 * was */
void FUN_00c8d380(ArgumentReader00c8c290 *reader, float *value)
{
    if (typeAtUnchecked(reader->state, reader->index) == 3)
        *value = numberAtUnchecked(reader->state, reader->index);
}
