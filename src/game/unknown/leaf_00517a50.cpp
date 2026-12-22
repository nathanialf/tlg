/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"

/* derived names: the point at `t` of the cubic Bezier curve from `from` to
 * `to` whose inner control points are a third of each end's tangent away
 * (the first tangent added at `from`, the second taken off at `to`), and
 * the curve's derivative there; both take `from`'s w. Called by
 * FUN_0112bcd0, FUN_013304f0 and FUN_01405660. */
// NONMATCHING: 2/104, 445 bytes for 489: the weights and sums are the base's (Reassociate factors them the
// same way: t2 * (3 - t) - 3t + 1, (t - t2) * 3t), but the schedule and allocation differ from the second
// instruction (the base copies t to xmm9 and makes t2, t3 first, then all six scaled tangents, spilling
// two to the red zone); the base keeps the control points live across the first stores and is 44 bytes longer.
// Round 2178C (read, not compiled): the two tangents are references the link promotes (leaf_01405660.cpp's note).
void FUN_00517a50(Float4 *point, Float4 *tangent, const Float4Data *from, const Float4Data *to,
                  float fromX, float fromY, float fromZ, float toX, float toY, float toZ,
                  float t) /* derived name */
{
    const float third = 0.3333f;
    const float x1 = from->x + fromX * third;
    const float y1 = from->y + fromY * third;
    const float z1 = from->z + fromZ * third;
    const float x2 = to->x - toX * third;
    const float y2 = to->y - toY * third;
    const float z2 = to->z - toZ * third;
    const float t2 = t * t;
    const float t3 = t2 * t;

    const float b0 = -t3 + 3.0f * t2 - 3.0f * t + 1.0f;
    const float b1 = 3.0f * t3 - 6.0f * t2 + 3.0f * t;
    const float b2 = -3.0f * t3 + 3.0f * t2;
    const float b3 = t3;
    *point = Float4(from->x * b0 + x1 * b1 + x2 * b2 + to->x * b3,
                    from->y * b0 + y1 * b1 + y2 * b2 + to->y * b3,
                    from->z * b0 + z1 * b1 + z2 * b2 + to->z * b3, from->w);

    const float d0 = -3.0f * t2 + 6.0f * t - 3.0f;
    const float d1 = 9.0f * t2 - 12.0f * t + 3.0f;
    const float d2 = -9.0f * t2 + 6.0f * t;
    const float d3 = 3.0f * t2;
    *tangent = Float4(from->x * d0 + x1 * d1 + x2 * d2 + to->x * d3,
                      from->y * d0 + y1 * d1 + y2 * d2 + to->y * d3,
                      from->z * d0 + z1 * d1 + z2 * d2 + to->z * d3, from->w);
}
