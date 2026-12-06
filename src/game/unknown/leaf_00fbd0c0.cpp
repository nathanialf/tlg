/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_aim010c25d0.h"

/* derived names: a turn given as a direction in a plane; the direction's
 * sine and cosine are taken, the rotation turned by them about the axis,
 * and the direction left as its length along x. A direction too short
 * leaves the rotation as it is, the turn none. */
struct Turn00fbd0c0 { /* derived name */
    float x;          /* +0x0 */
    float y;          /* +0x4 */
    float sine;       /* +0x8 */
    float cosine;     /* +0xc */
};

// NONMATCHING: sine and cosine products take the inverse first (Reassociate ranks the inverse phi above the entry loads); the base has the coordinate first
void FUN_00fbd0c0(Float4A *rotation, int axis, Turn00fbd0c0 *turn) /* derived name */
{
    const float x = turn->x;
    const float y = turn->y;
    const float lengthSquared = x * x + y * y;
    if (fabsf(lengthSquared) > 1e-10f) {
        const float inverse = lengthSquared >= 1e-30f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
        turn->sine = y * inverse;
        turn->cosine = x * inverse;
        FUN_00fbd3b0(rotation, turn->sine, turn->cosine, axis);
        turn->x = inverse * lengthSquared;
        turn->y = 0.0f;
    } else {
        turn->sine = 0.0f;
        turn->cosine = 1.0f;
    }
}
