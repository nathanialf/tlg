/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: the point `offset` into `point` of the path (FUN_0051e210's
 * twin: callers FUN_0051a040 three times, FUN_010913b0), written into `out`
 * (no `mov rax, rdi` at either return: a reference, not a returned value):
 * the position moved along the point's own direction, the direction turned
 * toward the next point's (normalised) by the share of the length covered,
 * then normalised, links, length and step 0 (step stored last, 0x51e844).
 * With no point, the path's end (`ahead`: the tail) copied whole and
 * carried on along its direction (backward when not ahead: the -1 / 1
 * table at 0x1557710), length and step -1 (one qword store).
 * NONMATCHING: 0/139 (round 2000S, on the old model). The end's copy is the
 * point's copy constructor (16 bytes of links, the qword at +0x10, the
 * padding at +0x18 skipped, then eight lanes one by one, 0x51e868 to
 * 0x51e8c7), where `out = *end` is the assignment (the point as one 16-byte
 * move); the models are one since round 2002S. Lead: FUN_0051e210's draft
 * (the blend through the vector operators, the direction's dword reads). */
void FUN_0051e6c0(PathPoint0051b980 &out, const Object016ab1d8 *path,
                  const PathPoint0051b980 *point, int ahead, float offset)
{
    if (point) {
        float x = point->direction30.x;
        float y = point->direction30.y;
        float z = point->direction30.z;
        if (const PathPoint0051b980 *next = static_cast<const PathPoint0051b980 *>(point->next0)) {
            const Float4A &to = next->direction30;
            const float toSquared = to.x * to.x + to.y * to.y + to.z * to.z;
            float scale = 0.0f;
            if (toSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f)
                scale = 1.0f / sqrtf(toSquared);
            const float share = offset / point->length10; /* derived name */
            x = x + (to.x * scale - x) * share;
            y = y + (to.y * scale - y) * share;
            z = z + (to.z * scale - z) * share;
        }
        out.next0 = 0;
        out.previous8 = 0;
        out.length10 = 0.0f;
        out.point = Float4(point->point.x + point->direction30.x * offset,
                           point->point.y + point->direction30.y * offset,
                           point->point.z + point->direction30.z * offset, point->point.w);
        const float lengthSquared = x * x + y * y + z * z;
        float scale = 0.0f;
        if (lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f)
            scale = 1.0f / sqrtf(lengthSquared);
        out.direction30 = Float4(x * scale, y * scale, z * scale, point->direction30.w);
        out.step14 = 0.0f;
        return;
    }
    const PathPoint0051b980 *end = ahead ? path->tail288 : path->head280;
    out = *end;
    const float along = offset * (ahead ? 1.0f : -1.0f); /* derived name */
    out.point =
        Float4(out.point.x + out.direction30.x * along, out.point.y + out.direction30.y * along,
               out.point.z + out.direction30.z * along, out.point.w);
    out.length10 = -1.0f;
    out.step14 = -1.0f;
}
