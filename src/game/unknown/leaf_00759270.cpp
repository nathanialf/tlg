/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clamp.h"
#include "tlg_game_direction.h"
#include "tlg_game_object01367690.h"
#include "tlg_game_request00759270.h"
#include "tlg_libc.h"
#include "tlg_math.h"

void FUN_0075cc60(const Float4A &from, const Float4A &to, float x, float y, float z,
                  Float4A *nearest, float *distance);                  /* derived name */
float FUN_0075cee0(const Float4A &rotation, const Float4A &direction); /* derived name */

/* derived name: a vector made of unit length in place, zero where it is shorter than 0.00001, its w
 * kept, and the length it had: normalizeOrZero() of leaf_007540e0.cpp with the choice of
 * makeUnitOrZero() (leaf_0079a690.cpp). The w stands in the vector ahead of the length (0x758faf) */
static inline float normalizeOrZero(Float4A &v)
{
    const float length = lengthOf(v);
    const bool tiny = length < 0.00001f;
    const Vec4 lengths = _mm_set1_ps(length);
    const Vec4 divisor = tiny ? _mm_set1_ps(1.0f) : lengths;
    setXYZ(v.unaligned(), _mm_div_ps(_mm_setr_ps(v.x, v.y, v.z, v.w), divisor), Vector4().v, tiny);
    return length;
}

/* derived names: the member filled for the edge `edge` at `index`: `a` whole (0x758f34), the edge's
 * two ends from the lower to the higher (0x758f0b to 0x758f85), the edge's direction (0x758f91), the
 * way's direction and length (0x758f54 to 0x759060), how far `d` stands off the way (0x758eb5) and,
 * laid flat, off `a` (0x759078 to 0x7590c0), how far the way's point nearest to `c` stands above it
 * (0x7590cb) and from both ends (0x7590ef to 0x75917d), and how far the lower end's distance is from
 * a half step (0x759190 to 0x759205) */
void Object01367690::FUN_00758e20(Member01367690 *target, int index, const PathPoint00b0bbf0 *edge,
                                  const Float4A &a, const Float4A &b, const Float4A &c,
                                  const Float4A &d)
{
    const Float4A from(edge->position.unaligned());
    const Float4A to(edge->end.unaligned());
    Float4A nearest;
    float distance;
    FUN_0075cc60(from, to, d.x, d.y, d.z, 0, &distance);
    FUN_0075cc60(from, to, c.x, c.y, c.z, &nearest, 0);
    const bool rising = to.y > from.y;
    const WayEnds01367690 ends((rising ? from : to).unaligned(), (rising ? to : from).unaligned());
    target->unknown0 = a;
    target->ends = ends;
    target->unknown30 = edge->direction;
    target->unknown40 = ends.to - ends.from;
    target->unknown60 = normalizeOrZero(target->unknown40);
    target->unknown64[0] = distance;
    const float acrossX = d.x - a.x;
    const float acrossZ = d.z - a.z;
    target->unknown64[1] = sqrtf(acrossX * acrossX + acrossZ * acrossZ);
    target->unknown64[3] = nearest.y - c.y;
    target->unknown64[4] = lengthOf(ends.to - nearest);
    target->unknown64[5] = lengthOf(ends.from - nearest);
    const float rest = clampBetween(fmodf(target->unknown64[5], step) / step, 0.0f, 1.0f);
    const float shifted = clampBetween(rest + (rest >= 0.5f ? -0.5f : 0.5f), 0.0f, 1.0f);
    target->unknown64[2] = step * (0.5f - shifted);
    target->unknown50 = 1;
    target->edgeFlags = edge->flags;
    target->unknown58 = index;
    target->unknown7c = FUN_0075cee0(b, edge->direction);
    target->unknown80 = edge->node->unknown140.xyzw;
}

/* derived names: FUN_00758e20 with the same arguments, then the edge at
 * `index` walked from twice, once up and once down (the way from the edge's
 * own rise), each answer stored in the target. The first request ends before
 * the second is made: its array is freed at 0x7593ef to 0x759428, and the
 * second stands in the same place of the frame (0x75947e) */
void Object01367690::FUN_00759270(Member01367690 *target, int index, const PathPoint00b0bbf0 *ends,
                                  const Float4A &a, const Float4A &b, const Float4A &c,
                                  const Float4A &d)
{
    FUN_00758e20(target, index, ends, a, b, c, d);
    const PathPoint00b0bbf0 &edge = edges[index];
    {
        Request00759270 request;
        request.index = index;
        request.upward = edge.end.y >= edge.position.y;
        request.point = target->unknown0;
        request.flags = id;
        request.reach = reach;
        FUN_007a5aa0(edges, &request);
        target->unknown64[4] = request.found;
    }
    {
        Request00759270 request;
        request.index = index;
        request.upward = edge.end.y < edge.position.y;
        request.point = target->unknown0;
        request.flags = id;
        request.reach = reach;
        FUN_007a5aa0(edges, &request);
        target->unknown64[5] = request.found;
    }
}
