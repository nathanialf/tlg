/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_lanedistance.h"
#include "tlg_libc.h"

/* derived name: how far one point is from another, their lanes handed in one by one. Inlined at the link
 * in FUN_007a4c40 (0x7a4ced to 0x7a4d44, 0x7a4d83 to 0x7a4dc9), FUN_007a4fa0 (0x7a5039 to 0x7a508e,
 * 0x7a50aa to 0x7a50ee) and FUN_007a5aa0 (0x7a5b31 to 0x7a5b88) */
float distanceBetweenPoints(float fromX, float fromY, float fromZ, float toX, float toY, float toZ)
{
    const float dx = fromX - toX;
    const float dy = fromY - toY;
    const float dz = fromZ - toZ;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}
