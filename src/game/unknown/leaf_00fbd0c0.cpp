/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_aim010c25d0.h"

// NONMATCHING: module only: equal single-unit (round 1711E); in the module the link inlines its
// callees (582 bytes against 177, land1712): the never-inline class (class K).
void FUN_00fbd0c0(Float4A *rotation, int axis, Turn00fbd0c0 *turn) /* derived name */
{
    const float lengthSquared = turn->x * turn->x + turn->y * turn->y;
    if (fabsf(lengthSquared) > 1e-10f) {
        const float inverse = lengthSquared >= 1e-30f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
        turn->sine = turn->y * inverse;
        turn->cosine = turn->x * inverse;
        FUN_00fbd3b0(rotation, turn->sine, turn->cosine, axis);
        turn->x = inverse * lengthSquared;
        turn->y = 0.0f;
    } else {
        turn->sine = 0.0f;
        turn->cosine = 1.0f;
    }
}
