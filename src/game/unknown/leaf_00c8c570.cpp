/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_hks.h"

/* derived name: the argument's type decides: with value names a string is
 * looked up by them unless their int at +0x8 is set; without, a number is
 * truncated and a boolean (any value but nil and false) made 1 or 0 (0
 * outside the frame). Any other type leaves the value as it was. */
void FUN_00c8c570(ArgumentReader00c8c290 *reader, int *value, ValueNames00c8c570 *names)
{
    const int type = typeAtUnchecked(reader->state, reader->index);
    if (names) {
        if (type == 4) {
            const char *string = stringAtUnchecked(reader->state, reader->index);
            if (!names->unknown8)
                *value = names->find(string);
        }
    } else if (type == 1) {
        *value = booleanAtUnchecked(reader->state, reader->index);
    } else if (type == 3) {
        *value = (int)numberAtUnchecked(reader->state, reader->index);
    }
}
