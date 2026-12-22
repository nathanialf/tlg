/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a request of FUN_00786cb0's: a value at +0x18, the
 * turns it asks for at +0x28 (each a heading in degrees at +0x4, 90 at
 * +0x0, 1 at +0xc), two ints and a value from +0x40, a flag at +0xd0 and an
 * object at +0x110 */
struct Request007951c0 { /* derived name */
    u8 unknown0[0x18];
    float unknown18; /* +0x18 */
    u8 unknown1c[0xc];
    Array05943280<Float4A> turns; /* +0x28 */
    int unknown40;                /* +0x40 */
    float unknown44;              /* +0x44 */
    int unknown48;                /* +0x48 */
    u8 unknown4c[0x84];
    int unknownd0; /* +0xd0 */
    u8 unknownd4[0x3c];
    void *unknown110; /* +0x110 */

    void set(const Float4 &rotation, const Float4 &direction, int first, int second, void *object,
             float value, float other); /* derived name */
};

/* derived names: a point turned by a rotation (leaf_01343bb0.cpp) */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */

/* derived names: the request set: the direction turned back by the rotation
 * (its conjugate) gives the heading, atan2 of its x over its z in degrees
 * plus 90, the one turn asked for; then the other values */
// NONMATCHING: equal single-unit; 7/113 in the whole module at the gate (land1196).
// The cause, measured in a mini (round 2164E): the link inlines FUN_01343bb0 (leaf_01343bb0.cpp) here once it is
// defined beside this unit, where the base calls it. Open with that function's own note
void Request007951c0::set(const Float4 &rotation, const Float4 &direction, int first, int second,
                          void *object, float value, float other)
{
    const Float4A forward(direction.x, direction.y, direction.z, direction.w);
    Float4A local;
    FUN_01343bb0(&local, forward, Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w));
    const float heading = atan2f(local.x, local.z) * (180.0f / 3.14159265f) + 90.0f;
    unknown18 = value;
    turns.removeAll();
    turns.push(Float4A(90.0f, heading, 0.0f, 1.0f));
    unknown40 = first;
    unknown44 = other;
    unknown48 = second;
    unknownd0 = 1;
    unknown110 = object;
}
