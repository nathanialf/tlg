/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01368c90.h"

Object0021e350::~Object0021e350()
{
    FUN_0021f190();
    results.clear();
}

void Box013398d0::extend(float x, float y, float z) /* derived name */
{
    low.x = low.x < x ? low.x : x;
    low.y = low.y < y ? low.y : y;
    low.z = low.z < z ? low.z : z;
    high.x = high.x > x ? high.x : x;
    high.y = high.y > y ? high.y : y;
    high.z = high.z > z ? high.z : z;
}

void Box013398d0::setAround(const Float4A &place, const Float4A &half) /* derived name */
{
    const float x = place.x;
    const float y = place.y;
    const float z = place.z;
    const Float4A least(x - half.x, y - half.y, z - half.z, 1.0f);
    const Float4A most(x + half.x, y + half.y, z + half.z, 1.0f);
    low = least;
    high = most;
}
