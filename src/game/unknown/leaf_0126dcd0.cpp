/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_object00774560.h"

/* derived names: the point of the line through origin towards (cx, cy, cz)
 * closest to the line from (ax, ay, az) to (bx, by, bz), written through out
 * with origin's fourth word; 0 (out untouched) when either line is shorter
 * than 1e-30 squared or the two are parallel within 1e-5. The base holds the
 * body once per unit that uses it: this one is the copy FUN_0125b040
 * calls (leaf_00f85680.cpp holds another). */
int FUN_0126dcd0(Float4A &out, float ax, float ay, float az, float bx, float by, float bz,
                 const Float4A &origin, float cx, float cy, float cz) /* derived name */
{
    Vector0077bac0 along = Vector0077bac0(bx, by, bz) - Vector0077bac0(ax, ay, az);
    const float length2 = lengthSquared(along.x, along.y, along.z);
    if (length2 < 1e-30f)
        return 0;
    Vector0077bac0 toward =
        Vector0077bac0(cx, cy, cz) - Vector0077bac0(origin.x, origin.y, origin.z);
    const float towardLength2 = lengthSquared(toward.x, toward.y, toward.z);
    if (towardLength2 < 1e-30f)
        return 0;
    along = 1.0f / sqrtf(length2) * along;
    toward = 1.0f / sqrtf(towardLength2) * toward;
    const float cosine = dot(toward.x, toward.y, toward.z, along.x, along.y, along.z);
    const float denominator = 1.0f - cosine * cosine;
    if (denominator < 1e-5f)
        return 0;
    const Vector0077bac0 between = Vector0077bac0(origin) - Vector0077bac0(ax, ay, az);
    const float onAlong = dot(between.x, between.y, between.z, along.x, along.y, along.z);
    const float onToward = dot(between.x, between.y, between.z, toward.x, toward.y, toward.z);
    out = origin + (cosine * onAlong - onToward) / denominator * toward;
    return 1;
}
