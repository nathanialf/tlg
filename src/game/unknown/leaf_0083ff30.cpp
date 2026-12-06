/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aed28.h"

/* derived names: slot 45 of the class at 0x16aed28: nothing (0) while bit 0
 * of the flags at +0x4f8 is set or the transparency at +0x50c is not above
 * zero; else the point taken through the node's transform at +0xb0 (its
 * fourth column the divisor), then tested by slot 43 when bit 3 is set, else
 * by slot 44 with 1 (1 when it answers 1, else 0), the answer times the
 * transparency */
// NONMATCHING: 52/77 single-unit, 373 bytes as the base's (round 1183C, 2 compiles): the divisor's sum is
// regrouped (xa + yb) + (zc + d) where the base keeps d's add last, after y*b + (x*a + z*c) (the MachineCombiner's
// choice, cookbook 3265; the base also loads z first), and the last product's operands are the other way round
// (the base reads the reloaded transparency first: perhaps a product in each arm, sunk)
float Object016aed28::slot45(const Float4A &point)
{
    if (unknown4f8 & 1)
        return 0.0f;
    const float transparency = unknown50c;
    if (transparency <= 0.0f)
        return 0.0f;
    const Float4A *m = transformB0;
    const float inverse = 1.0f / (point.x * m[0].w + point.y * m[1].w + point.z * m[2].w + m[3].w);
    const Float4A local((point.x * m[0].x + point.y * m[1].x + point.z * m[2].x + m[3].x) * inverse,
                        (point.x * m[0].y + point.y * m[1].y + point.z * m[2].y + m[3].y) * inverse,
                        (point.x * m[0].z + point.y * m[1].z + point.z * m[2].z + m[3].z) * inverse,
                        1.0f);
    float value;
    if (unknown4f8 & 8)
        value = slot43(local);
    else
        value = slot44(local, 1) == 1 ? 1.0f : 0.0f;
    return value * transparency;
}
