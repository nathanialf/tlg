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
 * axis and the owner's offset from its centre on the ground plane, crossed
 * with the axis again, times the source's strength and the step's scale,
 * added to the velocity; nothing without the body or while the owner is not
 * turning */
// NONMATCHING: 4/67 single-file, 318 bytes against 323 (round 674B): the stores at the end and the force's product
// at its first use are the base's; the base loads the int at +0x5b24 into edx and tests it (a second use, cookbook
// 1224, not found here; the build compares memory) and loads the source before the two differences, after which
// the registers differ throughout
void Object00b0a830::apply(Step00b0a860 *step) const
{
    const Owner00b0a860 *owner = step->owner;
    if (!owner || !owner->body || !owner->turning)
        return;
    const float dx = owner->centreX - owner->body->x;
    const float dy = 0.0f;
    const float dz = owner->centreZ - owner->body->z;
    const Source00b0a860 *source = step->source;
    const float scale = step->scale;
    const float strength = source ? source->strength : 0.0f;
    const float ax = owner->axisX;
    const float ay = owner->axisY;
    const float az = owner->axisZ;
    const float sx = ay * dz - az * dy;
    const float sy = az * dx - ax * dz;
    const float sz = ax * dy - ay * dx;
    const float lengthSquared = sx * sx + sy * sy + sz * sz;
    const float unit = lengthSquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    const float nx = sx * unit;
    const float ny = sy * unit;
    const float nz = sz * unit;
    const float velocityX = step->velocityX + (ny * az - nz * ay) * strength * scale;
    const float velocityY = step->velocityY + (nz * ax - nx * az) * strength * scale;
    const float velocityZ = step->velocityZ + (nx * ay - ny * ax) * strength * scale;
    step->velocityX = velocityX;
    step->velocityY = velocityY;
    step->velocityZ = velocityZ;
}
