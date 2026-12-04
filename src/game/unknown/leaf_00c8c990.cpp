/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_hks.h"

/* derived name: reads the reader's argument as a 64-bit value: a number
 * (tag 3) truncated to an int, then widened (`vcvttss2si eax; movsxd`),
 * 0 outside the frame; anything else leaves the value as it was */
void FUN_00c8c990(ArgumentReader00c8c290 *reader, s64 *value)
{
    if (typeAtUnchecked(reader->state, reader->index) == 3)
        *value = (int)numberAtUnchecked(reader->state, reader->index);
}
