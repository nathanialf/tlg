/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_makeunit.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_libc.h"
#include "tlg_math.h"

// NONMATCHING: 1027 bytes for 966, 191 of 213 instructions in the base's order, 32 equal (round 2892F, in
// a mini). Both makeUnitLength() sites are the base's. Left: the largest turn to each side, which the
// base keeps in its slot (0x51f371, 0x51f37a, 0x51f587, 0x51f5b7, 0x51f60f) and the build in a register,
// and the two bounds' constants (0x51f471, 0x51f526), here loaded one after the other's place
/* derived names: walks a path's points from `point` and finds the first
 * between `from` and `to` along it where the way on the ground has turned by
 * `limit` degrees: from the direction at `from`, or from the furthest turn to
 * one side to the furthest to the other. Writes how far along that is and the
 * turn, less than zero to the one side, and gives 1; 0 where the path turns
 * less */
int FUN_0051f2d0(const PathPoint0051b980 *point, float *distance, float *angle, float from,
                 float to, float limit)
{
    if (to >= 0.0f) {
        float along = 0.0f;
        Float4 ahead(0.0f, 0.0f, 0.0f, 0.0f);
        float left = 0.0f;
        float right = 0.0f;
        for (; point; point = static_cast<const PathPoint0051b980 *>(point->next0)) {
            if (along >= from) {
                if (along - point->length10 >= from) {
                    Float4A direction(point->direction30);
                    direction.y = 0.0f;
                    makeUnitLength(direction);
                    const float cosine =
                        ahead.x * direction.x + ahead.y * direction.y + ahead.z * direction.z;
                    const float side = ahead.z * direction.x - ahead.x * direction.z;
                    const float bounded = cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f);
                    const float turn =
                        acosf(bounded < -1.0f ? -1.0f : (bounded < 1.0f ? bounded : 1.0f)) *
                        57.295776f;
                    if (side >= 0.0f) {
                        if (turn > right)
                            right = turn;
                    } else {
                        if (turn > left)
                            left = turn;
                    }
                    if (turn >= limit || left + right >= limit) {
                        *distance = along;
                        *angle = turn * (side >= 0.0f ? 1.0f : -1.0f);
                        return 1;
                    }
                } else {
                    ahead = point->direction30;
                    ahead.y = 0.0f;
                    makeUnitLength(ahead);
                }
            }
            along += point->length10;
            if (along > to)
                break;
        }
    }
    return 0;
}
