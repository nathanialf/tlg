/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_record0140b510.h"

/* FUN_0140b510 */
Record0140b510::Record0140b510(unsigned count) : unknown0(0), unknown4(0), unknown8(0)
{
    values.resize(count);
    for (u8 i = 0; i < count; ++i)
        values[i] = 0;
}
