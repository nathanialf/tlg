/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_part0134af20.h"

/* derived names: the four 0xb0-byte members at +0xc0 of the object put
 * back to empty (tlg_game_part0134af20.h's reset, in line). The owner is not
 * traced. */

struct Object00373200 { /* derived name */
    u8 unknown0[0xc0];
    Member013455b0 entries[4]; /* +0xc0 */
};

void FUN_00373200(Object00373200 *self) /* derived name */
{
    for (int i = 0; i < 4; ++i)
        self->entries[i].reset();
}
