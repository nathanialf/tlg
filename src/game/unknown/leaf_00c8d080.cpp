/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

/* derived name: reads the reader's argument as a 64-bit value: a string
 * through strtoul (any base), a number converted unsigned (no string or 0
 * outside the frame); anything else leaves the value as it was */
void FUN_00c8d080(ArgumentReader00c8c290 *reader, long *value)
{
    const int type = typeAtUnchecked(reader->state, reader->index);
    if (type == 3)
        *value = (unsigned long)numberAtUnchecked(reader->state, reader->index);
    else if (type == 4)
        *value = _Stoul(stringAtUnchecked(reader->state, reader->index), 0, 0);
}
