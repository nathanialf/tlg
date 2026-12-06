// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further
/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further
#include "tlg_game_array.h"
// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further
#include "tlg_libc.h"
// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further
#include "tlg_math.h"
// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further
#include "tlg_types.h"
// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further

// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further
/* derived names: a request of FUN_00786cb0's: a value at +0x18, the
// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further
 * turns it asks for at +0x28 (each a heading in degrees at +0x4, 90 at
// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further
 * +0x0, 1 at +0xc), two ints and a value from +0x40, a flag at +0xd0 and an
// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further
 * object at +0x110 */
// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further
struct Request007951c0 { /* derived name */
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    u8 unknown0[0x18];
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    float unknown18; /* +0x18 */
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    u8 unknown1c[0xc];
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    Array05943280<Float4A> turns; /* +0x28 */
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    int unknown40; /* +0x40 */
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    float unknown44; /* +0x44 */
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    int unknown48; /* +0x48 */
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    u8 unknown4c[0x84];
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    int unknownd0; /* +0xd0 */
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    u8 unknownd4[0x3c];
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    void *unknown110; /* +0x110 */
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further

    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    void
    set(const Float4 &rotation, const Float4 &direction, int first, int second, void *object,
        // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
        // constants are read from other pool entries there and the body differs; not looked at further
        float value, float other); /* derived name */
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
};

// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further

// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further
/* derived names: a point turned by a rotation (leaf_01343bb0.cpp) */
// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */
// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further

// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further
/* derived names: the request set: the direction turned back by the rotation
// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further
 * (its conjugate) gives the heading, atan2 of its x over its z in degrees
// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further
 * plus 90, the one turn asked for; then the other values */
// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further
void Request007951c0::set(
    const Float4 &rotation, const Float4 &direction, int first, int second,
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    void *object, float value, float other)
// NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
// constants are read from other pool entries there and the body differs; not looked at further
{
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    const Float4A forward(direction.x, direction.y, direction.z, direction.w);
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    Float4A local;
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    FUN_01343bb0(&local, forward, Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w));
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    const float heading = atan2f(local.x, local.z) * (180.0f / 3.14159265f) + 90.0f;
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    unknown18 = value;
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    turns.removeAll();
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    turns.push(Float4A(90.0f, heading, 0.0f, 1.0f));
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    unknown40 = first;
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    unknown44 = other;
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    unknown48 = second;
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    unknownd0 = 1;
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
    unknown110 = object;
    // NONMATCHING: equal single-unit (round 1183C), 7/113 in the whole module at the gate (land1196): its float
    // constants are read from other pool entries there and the body differs; not looked at further
}
