/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record0136ad80.h"

/* FUN_0136ad80: the record's constructor (tlg_game_record0136ad80.h). */
Record0136ad80::Record0136ad80()
{
    edge = 0;
    unknown4 = 1;
    id = 0;
    unknownc = 0.0f;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
    target.w = 1.0f;
    unknown20 = 0;
    lower = -180.0f;
    upper = 180.0f;
    unknown2c = 0;
    values.clear(64);
}
