/* src/include/tlg_game_triangle0021e060.h: where a way meets a triangle (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TRIANGLE0021E060_H
#define TLG_GAME_TRIANGLE0021E060_H

#include "tlg_game_array01368c90.h"
#include "tlg_math.h"

/* derived name: 1 when the way from one point to another meets the triangle a, b, c, whose plane is
 * handed over beside its corners, and the place it does (0: not asked for, 0x21e32a). `frontOnly`
 * not 0: only a way that comes from the side the plane's normal points to, one that starts or ends
 * in the plane included; 0: a way through it from either side (0x21e099, 0x21e0e2 to 0x21e10b). Its
 * one call hands the way's end over for the answer too (0x133c382) */
int FUN_0021e060(const Vector01063ac0 *a, const Vector01063ac0 *b, const Vector01063ac0 *c,
                 const Vector01063ac0 *plane, const Float4A *from, const Float4A *to, Float4A *met,
                 int frontOnly);

/* derived name: the place of a triangle nearest to a point, written to the first argument, and which
 * part of it that is: 1 its face, 2 an edge, 3 a corner (0x21dc6b, 0x21df7e, 0x21e02d); neither is
 * written where the point is out of the triangle's reach, but for the origin the place begins as
 * (0x21dbb8). The triangle is a query's record: both callers hand one over (0x20906c, 0x21f459) and
 * its plane is read (0x21dbc0). No value is handed back: rax holds the stack's guard at the return
 * (0x21e034) */
void FUN_0021da40(Float4A *nearest, const Record00220c10 *triangle, const Float4A &point,
                  int *part);

/* derived name: a point's x, y and z set, its w kept: the three values are formed before the first is
 * stored (0x21dc04 to 0x21dc0c, 0x21dc1c; 0x21dc10 to 0x21dc18, 0x21dc26). Defined in
 * leaf_0021f350.cpp beside FUN_0021da40, which moves its own two ends by it, and in line at the link
 * in FUN_00208ba0 (0x20917c to 0x20918e, 0x2092c5 to 0x2092d7) */
void setPoint(Float4A &position, float x, float y, float z);

/* derived name: a direction turned a quarter about the vertical, level. Defined in leaf_0029e4a0.cpp;
 * in line there in FUN_0029e630, and at the link in FUN_00a6d870 (0xa6db67 to 0xa6db91: the unit did
 * not know its y to be 0, inferred from the order of the sum at 0xa6db81 to 0xa6db8d) */
Float4A sideOf(Float4A direction);

/* derived name: a direction or its opposite, the one that does not go against a way. Defined in
 * leaf_0029e4a0.cpp; in line at the link in FUN_00a6d870 (0xa6db81 to 0xa6dbca): the way is the
 * first factor of each product there (0xa6db81, 0xa6db85), so its lanes were read behind the
 * direction's; that it is a function of another file is INFERRED from that. FUN_00a67170 turns its
 * direction in its own body (0xa67b17 to 0xa67bbf) */
Float4A turnedToward(const Float4A &direction, const Float4A &way);

/* derived name: the way from a point to a corner */
static inline Float4A wayTo(const Vector01063ac0 &corner, const Float4A &point)
{
    return Float4A(corner.x - point.x, corner.y - point.y, corner.z - point.z, corner.w);
}

#endif
