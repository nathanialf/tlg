/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_front0042da30.h"
#include "tlg_game_object0136a700.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_libc.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00751590 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 4 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c627c[41];
extern const char D_15c62a5[40];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_58172e0(D_15cb5dd, false);
Name D_58172e4(D_15cb5e6, false);
Name D_58172e8(D_15c627c);
Name D_58172ec(D_15c62a5);

/* derived names: a rotation with its axis reversed (x, y and z negated, w
 * copied as it is) */
static inline Float4A conjugate(const Float4A &q) /* derived name */
{
    return Float4A(-q.x, -q.y, -q.z, q.w);
}

static const float EPSILON = 1e-5f; /* derived name */

/* derived name: a rotation's angles */
void FUN_0134ab60(Float4A *angles, const Float4A *rotation); /* derived name */

/* derived names: the heading of a direction seen from a rotation: the
 * direction made unit length (zero where its squared length is no more than
 * the epsilon squared, its w kept), turned back by the rotation, then the
 * turn from this file's z axis to it on the ground plane; the y of that
 * turn's angles */
float FUN_007517d0(const Float4A &direction, const Float4A &rotation) /* derived name */
{
    const float lengthSquared =
        direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
    const float x = direction.x;
    const float y = direction.y;
    const float z = direction.z;
    const float scale =
        lengthSquared - EPSILON * EPSILON > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    Float4A local;
    FUN_01343bb0(&local, Float4A(scale * x, scale * y, scale * z, direction.w),
                 conjugate(rotation));
    const Float4A ground(local.x, 0.0f, local.z, 0.0f);
    const Vector4 &axis = VECTOR_Z;
    const Float4A turned(Object0020d4b0(lane(axis.v, 0), lane(axis.v, 1), lane(axis.v, 2), ground.x,
                                        ground.y, ground.z)
                             .rotation.xyzw);
    Float4A angles;
    FUN_0134ab60(&angles, &turned);
    return angles.y;
}

/* derived names: what FUN_00751a30 is handed: the record whose nodes it
 * reads (FUN_00742080 passes its own, at +0x2020 of its owner) and the
 * rotation the headings are seen from */
struct Heading00751a30 {
    Object0136a700 *record;  /* +0x0 */
    const Float4A *rotation; /* +0x8 */
};

/* derived names: the heading, from 0 to 360 degrees, of one of the record's
 * nodes seen from the rotation: the direction the node's z axis points to,
 * turned back by the rotation, then the y of the angles of the turn from
 * this file's VECTOR_Z to it; 0 for an index the record does not have
 * (called twice by FUN_00742080) */
float FUN_00751a30(const Heading00751a30 *from, int index) /* derived name */
{
    if (index < 0 || unsigned(index) >= from->record->held538.size())
        return 0.0f;
    const Ref00503fb0<Object016b9108> held(from->record->held538.at(index));
    const Object016b85e0 *node = static_cast<const Object016b85e0 *>(held.get());
    const Float4A front = rotationFront(node->unknown140.xyzw);
    Float4A local;
    FUN_01343bb0(&local, front, conjugate(*from->rotation));
    const Vector4 &axis = VECTOR_Z;
    const Float4A turned(
        Object0020d4b0(lane(axis.v, 0), lane(axis.v, 1), lane(axis.v, 2), local.x, local.y, local.z)
            .rotation.xyzw);
    Float4A angles;
    FUN_0134ab60(&angles, &turned);
    const float heading = angles.y >= 0.0f ? angles.y : angles.y + 360.0f;
    return heading < 0.0f ? 0.0f : (heading < 360.0f ? heading : 360.0f);
}

/* the references' emptying is compiled once, in its own unit (leaf_0134f620.cpp) */
extern template void Array05943280<Ref00503fb0<Object016b9108>>::clear(unsigned);

/* derived name: FUN_0136a700: the records reset, the points the w axis and
 * the arrays emptied */
void Object0136a700::reset()
{
    record0.reset();
    recordC0.reset();
    wall.clearDetection();
    wall.point90 = VECTOR_W;
    wall.impulseRawMS = VECTOR_W;
    wall.impulseAppliedMS = VECTOR_W;
    collider.reset();
    captureCollider.reset();
    impactor.reset();
    volume.directionIsDetect = 0;
    volume.directionAngle = 0.0f;
    volume.crouchIsDetect = 0;
    volume.crouchAngle = 0.0f;
    volume.aimIsDetect = 0;
    volume.point20 = VECTOR_W;
    volume.aimBias = 0.0f;
    volume.nearestSensor = 0;
    volume.nearestSensorDistance = FLT_MAX;
    held538.clear(0);
    names550.clear(0);
}
