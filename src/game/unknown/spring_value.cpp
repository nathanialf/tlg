/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_spring_value.h"

/* No copy of this function is placed: its one caller, FUN_00590420, has it
 * in line from the link. */
float SpringValue590420::force(float in) const
{
    const float offset = in - position;
    return stiffness * offset;
}
