/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: the body a force of Object016b4880's kind acts on: its
 * position at +0x120 */
struct Body00b0a860 { /* derived name */
    u8 unknown0[0x120];
    float x, y, z; /* +0x120 */
};

/* derived names: the owner of a force: its body at +0x28, an axis at
 * +0x2110, and a point at +0x5b30 the force turns around while +0x5b24 is
 * set */
struct Owner00b0a860 { /* derived name */
    u8 unknown0[0x28];
    Body00b0a860 *body; /* +0x28 */
    u8 unknown30[0x20e0];
    float axisX, axisY, axisZ; /* +0x2110 */
    u8 unknown211c[0x3a08];
    int turning; /* +0x5b24 */
    u8 unknown5b28[0x8];
    float centreX, centreY, centreZ; /* +0x5b30 */
};

/* derived name: what gives the force its strength, at +0x84 */
struct Source00b0a860 { /* derived name */
    u8 unknown0[0x84];
    float strength; /* +0x84 */
};

/* derived names: what slot 4 of the forces' vtables is given: the owner,
 * the force's source and a scale, and the velocity it adds to at +0x30 */
struct Step00b0a860 {       /* derived name */
    Owner00b0a860 *owner;   /* +0x0 */
    Source00b0a860 *source; /* +0x8 */
    float scale;            /* +0x10 */
    u8 unknown14[0x1c];
    float velocityX, velocityY, velocityZ; /* +0x30 */
};

/* derived names: a class whose destructor does nothing, the vtable at
 * 0x16b4880 (stored by FUN_00704230, one of its seven forces): slot 0 the
 * complete destructor, slot 1 the deleting one (operator delete of the
 * object), slot 2 0x69a0, slot 3 an empty body (FUN_00b0a850), slot 4 the
 * push, slot 5 an empty body (FUN_00b0a9b0). */
class Object00b0a830 /* derived name */
{
  public:
    virtual ~Object00b0a830();
    virtual void destroy();                       /* derived name; 0x69a0 */
    virtual void slot3();                         /* derived name; FUN_00b0a850 */
    virtual void apply(Step00b0a860 *step) const; /* derived name */
    virtual void slot5();                         /* derived name; FUN_00b0a9b0 */
};

Object00b0a830::~Object00b0a830() {}

/* derived name: a push around the owner's axis: the direction across the
 * axis and the owner's offset from its centre on the ground plane, the axis
 * crossed with it again, times the source's strength and the step's scale,
 * taken from the velocity; nothing without the body or while the owner is not
 * turning */
// The push is the axis crossed with the unit direction, taken from the velocity: axisY is the first lane
// the last block reads (0xb0a95f has the direction's x ahead of it, 0xb0a953 to 0xb0a95b the axis ahead),
// and the velocity is read behind the three lanes of the push. The strength times the scale is made once,
// behind the push (0xb0a96b, after 0xb0a963 and 0xb0a967), and is the second factor of each lane (0xb0a970,
// 0xb0a974, 0xb0a98a)
// NONMATCHING: 323 bytes of 323, 63/67 (round 2504E): the registers of two sums and of their stores: the x sum
// (0xb0a978, 0xb0a993) is xmm4 in the base and xmm2 here, the y sum (0xb0a98e, 0xb0a998) xmm2 and xmm3 here.
// With each lane changed in place: 56/67, the x lane stored ahead of the y sum
void Object00b0a830::apply(Step00b0a860 *step) const
{
    const Owner00b0a860 *owner = step->owner;
    if (!owner)
        return;
    const Body00b0a860 *body = owner->body;
    const int turning = owner->turning;
    if (!body || !turning)
        return;
    const float centreX = owner->centreX;
    const float centreZ = owner->centreZ;
    const Source00b0a860 *source = step->source;
    const float scale = step->scale;
    const float dx = centreX - body->x;
    const float dy = 0.0f;
    const float dz = centreZ - body->z;
    const float strength = source ? source->strength : 0.0f;
    const float sx = owner->axisY * dz - owner->axisZ * dy;
    const float sy = owner->axisZ * dx - owner->axisX * dz;
    const float sz = owner->axisX * dy - owner->axisY * dx;
    const float lengthSquared = sx * sx + sy * sy + sz * sz;
    const float unit = lengthSquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    const float nx = sx * unit;
    const float ny = sy * unit;
    const float nz = sz * unit;
    const float pushX = owner->axisY * nz - ny * owner->axisZ;
    const float pushY = owner->axisZ * nx - nz * owner->axisX;
    const float pushZ = owner->axisX * ny - nx * owner->axisY;
    const float force = strength * scale;
    const float velocityX = step->velocityX - pushX * force;
    const float velocityY = step->velocityY - pushY * force;
    const float velocityZ = step->velocityZ - pushZ * force;
    step->velocityX = velocityX;
    step->velocityY = velocityY;
    step->velocityZ = velocityZ;
}
