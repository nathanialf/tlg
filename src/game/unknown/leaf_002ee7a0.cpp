/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_float4a_sums.h"
#include "tlg_game_object0134b370.h"
#include "tlg_game_object016b2930.h"
#include "tlg_libc.h"

/* derived names: the place an AI's path toward `to` comes to `distance` short
 * of its end, measured on the ground along the path, and the way the path
 * leaves its start turned about (from its second point to its first, level).
 * The path is searched on the AI's navmesh with its weights and the word at
 * +0x430; its first and last points are put back to the two ends asked for.
 * A path shorter than `distance` is carried on behind its start. 0 without a
 * path. Called seven times by FUN_002e9ef0. */
// NONMATCHING: 834 bytes for 836, 64 of 189 instructions the base's by position (round 2926D, linked mini), the
// list's element read by lanes. Left: the step in the last stretch (0x2ee9b1 to 0x2eea09)
int FUN_002ee7a0(Object016b2930 *ai, const Float4A &to, const Float4A &from, Float4A &place,
                 Float4A &direction, float distance)
{
    Object0134b370 path(from, to, 0);
    path.unknown50 = Float4A(2.0f, 10.0f, 2.0f, 1.0f);
    path.unknown60 = Float4A(2.0f, 10.0f, 2.0f, 1.0f);
    path.setPointer(&ai->weights);
    path.unknown38 = ai->unknown430;
    path.setRadius(0.2f);
    FUN_00912740(ai->navmesh.get(), &path);
    if (path.points().size() < 2 || path.unknown100Value())
        return 0;
    path.points().at(0) = Vector4(from);
    path.points().at(path.points().size() - 1) = Vector4(to);
    const Vector4 *points = &path.points().at(0);
    Float4A reached(from.unaligned());
    const Float4A first(lane(points[0].v, 0), lane(points[0].v, 1), lane(points[0].v, 2),
                        lane(points[0].v, 3));
    const float backX = first.x - lane(points[1].v, 0);
    const float backZ = first.z - lane(points[1].v, 2);
    const float backSquared = backX * backX + backZ * backZ;
    const float backScale = backSquared - 1e-10f > 0.0f ? 1.0f / sqrtf(backSquared) : 0.0f;
    Float4A back(first);
    back.x = backScale * backX;
    back.y = 0.0f;
    back.z = backScale * backZ;
    float walked = 0.0f;
    for (int i = path.points().size() - 1; i != 0; --i) {
        const float x = lane(points[i - 1].v, 0) - lane(points[i].v, 0);
        const float z = lane(points[i - 1].v, 2) - lane(points[i].v, 2);
        const float squared = x * x + z * z;
        const float length = sqrtf(squared);
        walked += length;
        if (walked >= distance) {
            const float scale = squared - 1e-10f > 0.0f ? 1.0f / length : 0.0f;
            const Float4A step(scale * x, 0.0f, scale * z, 0.0f);
            const Float4A corner(lane(points[i].v, 0), lane(points[i].v, 1), lane(points[i].v, 2),
                                 lane(points[i].v, 3));
            reached = corner + step * length + step * (distance - walked);
            break;
        }
    }
    if (walked < distance) {
        const float left = distance - walked;
        reached = first + back * left;
    }
    place = reached;
    direction = back;
    return 1;
}
