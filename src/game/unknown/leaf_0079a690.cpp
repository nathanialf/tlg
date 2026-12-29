/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_libc.h"

#include "tlg_game_direction.h"
#include "tlg_game_object016ad868.h"
#include "tlg_game_part0134af20.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_simd.h"

extern const Type00503fb0 *D_5946a58; /* derived name: RigidBodyExt's type */

/* derived name: -1 for a float whose sign bit is set, else 1 */
static inline int signOf(float value)
{
    union {
        float f;
        int i;
    } bits;

    bits.f = value;
    return (bits.i >> 31) | 1;
}

/* derived name: slot 17 (FUN_0079a690): when the body's int at +0x20e8 is
 * set, the body's offset is this object's point at +0x110 less the
 * pose's position, and +0x100 is marked; when the body's int at +0x20e0
 * is set, the direction at +0x140 is moved toward the body's at +0x2100 by
 * the rate at +0x134, made unit (zero when shorter than 1e-5) and copied to
 * the body's +0x2110; else the RigidBodyExt of the pose's node adds its
 * upward velocity times the pose's float at +0x4 to the body's total,
 * which starts from zero again when the two differ in sign */
void Object016ad868::slot17(Pose0077bac0 *pose)
{
    CustomProxyExt *body = unknown68;
    if (body->sensors.recordC0.isDetectLanding) {
        Float4A offset = unknown110;
        offset.x -= pose->standing.x;
        offset.y -= pose->standing.y;
        offset.z -= pose->standing.z;
        body->sensors.recordC0.point50 = offset;
        unknown100 = 1;
    }
    if (body->sensors.recordC0.isDetect) {
        const Float4A target = body->sensors.recordC0.point20;
        const float rate = unknown134;
        const Float4A direction = unknown140;
        unknown140 = lerpPoint(target, direction, rate);
        makeUnitOrZero(unknown140);
        body->sensors.recordC0.point30 = unknown140;
    } else if (Object016b85e0 *node = pose->node30) {
        if (RigidBodyExt *rigidBody = static_cast<RigidBodyExt *>(node->component(D_5946a58))) {
            const float step = pose->unknown4 * rigidBody->velocity.y;
            if (signOf(body->sensors.recordC0.unknown1e8) != signOf(step))
                body->sensors.recordC0.unknown1e8 = 0.0f;
            body->sensors.recordC0.unknown1e8 += step;
        }
    }
}
