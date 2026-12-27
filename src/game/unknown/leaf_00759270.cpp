/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clamp.h"
#include "tlg_game_direction.h"
#include "tlg_game_fade013e7030.h"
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

/* two addresses are chosen (0x78e8f0, 0x78e8f4), then each point is copied whole (0x78e8fc and
 * 0x78e900, 0x78f3dc): in line at the link in func_00790530.cpp's two functions */
WayEnds01367690 WayEnds01367690::ordered(const Float4A &first, const Float4A &second, bool forward)
{
    return WayEnds01367690((forward ? first : second).unaligned(),
                           (forward ? second : first).unaligned());
}

/* derived name: in line at the link in func_00790530.cpp's FUN_0078e160 (0x78e7ef to 0x78e7ff) and
 * FUN_0078ef00, whose reference direction is handed on by its address: its lanes stay integers up to
 * here (0x78f1b9 to 0x78f1cd) */
float alongSide(const Float4A &direction, const Float4 &side)
{
    return direction.x * side.x + direction.y * side.y + direction.z * side.z;
}

/* derived name: how far along the way between `ends` the plane whose normal is `side`, `offset`
 * along it, cuts it, as a share of the way; nothing or all, by the end nearer to `point`, where it
 * does not. In line at the link in FUN_0078e160 (0x78e56b to 0x78e68d, 0x78e906 to 0x78ea43) and
 * FUN_0078ef00 (func_00790530.cpp) */
void shareOfWay(float *share, const Float4 &side, float offset, const Float4A &point,
                const WayEnds01367690 &ends)
{
    const float fromSide = side.x * ends.from.x + side.y * ends.from.y + side.z * ends.from.z;
    const float fromOff = fromSide - offset;
    if (offPlane(side, ends.to, offset) * fromOff <= 0.0f) {
        const float way = offPlane(side, ends.to, fromSide);
        if (fabsf(way) > 0.00001f) {
            /* held between nothing and all (0x78e5ef and 0x78e5f7, 0x78e9ac and 0x78e9b4) */
            *share = fade013e7030::clamp(-fromOff / way, 0.0f, 1.0f);
            return;
        }
    }
    const float fromX = ends.from.x - point.x;
    const float fromY = ends.from.y - point.y;
    const float fromZ = ends.from.z - point.z;
    const float toX = ends.to.x - point.x;
    const float toY = ends.to.y - point.y;
    const float toZ = ends.to.z - point.z;
    *share = sqrtf(toX * toX + toY * toY + toZ * toZ) >
                     sqrtf(fromX * fromX + fromY * fromY + fromZ * fromZ)
                 ? 0.0f
                 : 1.0f;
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
    const PathPoint00b0bbf0 &edge = route.edges[index];
    {
        Request00759270 request;
        request.index = index;
        request.upward = edge.end.y >= edge.position.y;
        request.point = target->unknown0;
        request.flags = id;
        request.reach = reach;
        FUN_007a5aa0(route.edges, &request);
        target->unknown64[4] = request.found;
    }
    {
        Request00759270 request;
        request.index = index;
        request.upward = edge.end.y < edge.position.y;
        request.point = target->unknown0;
        request.flags = id;
        request.reach = reach;
        FUN_007a5aa0(route.edges, &request);
        target->unknown64[5] = request.found;
    }
}
