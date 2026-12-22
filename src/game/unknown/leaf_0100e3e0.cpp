/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_aimslot00fef530.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_clamp.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_float2.h"
#include "tlg_game_frame.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_pointingcamera.h"
#include "tlg_game_pointingcamparam.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: what is added to a joint's position and to its rotation, the
 * rotation as three angles (FUN_01015050 hands them to FUN_0020c3b0,
 * 0x1015672) */
struct Offset0100e3e0 { /* derived name */
    Float4 position;    /* +0x0 */
    Float4 rotation;    /* +0x10 */
};

/* derived name: the pointing camera's frame: the last two of the eight
 * vectors of its object at +0x190 (its +0x2e0 and +0x2f0) */
static inline JointFrame013eb0a0 pointingFrame()
{
    const PointingCamera *camera =
        static_cast<PointingCamera *>(D_57c9390->cameras40->camera(3).get());
    JointFrame013eb0a0 frame;
    _mm_store_ps(&frame.position.x, camera->object190.unknown150.vector());
    _mm_store_ps(&frame.rotation.x, camera->object190.unknown160.xyzw.vector());
    return frame;
}

/* derived name: the mean of the points' values at a place, each weighted by
 * the inverse of its distance raised to a power; zero without points. The
 * place is handed as two values (z's square is added last, 0x100e67e); a
 * point's position is copied before the differences (its z the first
 * register, 0x100e653). Both calls are in line (0x100e601, 0x100e783) */
static inline Float4 valueAt(const Array05943280<Ref00503fb0<ValueAtPoint>> &points, float x,
                             float y, float power)
{
    if (points.size() == 0)
        return Float4(0.0f, 0.0f, 0.0f, 0.0f);
    Float4 sum(0.0f, 0.0f, 0.0f, 0.0f);
    float total = 1e-5f;
    for (unsigned i = 0; i < points.size(); ++i) {
        const ValueAtPoint *point = points.at(i).get();
        if (!point->enable)
            continue;
        const Float4A at = point->pos;
        const float dx = x - at.x;
        const float dy = y - at.y;
        const float distance = sqrtf(dx * dx + dy * dy + at.z * at.z);
        const float weight = 1.0f / (distance > 0.0f ? powf(distance, power) : 1e-5f);
        const Float4 part(point->value.x * weight, point->value.y * weight, point->value.z * weight,
                          0.0f);
        sum.x += part.x;
        sum.y += part.y;
        sum.z += part.z;
        total += weight;
    }
    const float scale = 1.0f / total;
    return Float4(sum.x * scale, sum.y * scale, sum.z * scale, 0.0f);
}

/* derived name: the way the camera looks, as its two angles in a joint's
 * space, each a part of a right angle. Both rotations by reference: their
 * addresses are made before the first call (0x100e470, 0x100e478). The
 * joint's x axis is made and not read (0x100e47f) */
static inline void lookPlace(Float2 &place, const Frame016c1128 &joint, const Float4A &camera)
{
    axisX(joint.unknown10.xyzw);
    const AxisValue01353470 back = axisZ(camera);
    const Float4A forward(-back.x, -back.y, -back.z, back.w);
    const Float4A local = directionInto(joint, forward);
    const float side = clampTo(atan2f(local.z, local.x) * 57.295776f, -90.0f, 90.0f);
    const float up = clampTo(
        -(atan2f(forward.y, sqrtf(forward.x * forward.x + forward.z * forward.z)) * 57.295776f),
        -90.0f, 90.0f);
    place.x = side / 90.0f;
    place.y = up / 90.0f;
}

/* derived name: what the parameters add to a joint while the pointing camera
 * is used: the way the camera looks is taken into the joint's frame, its two
 * angles as parts of a right angle are the place the values are asked for
 * (two lanes, their zeros y before x, 0x100e45a; the middle while neither
 * of the model's two weights is above zero). The joint's x axis is made and
 * not read (0x100e47f) */
void FUN_0100e3e0(Offset0100e3e0 *out, const FadeModel013d4610 *model, const Frame016c1128 &joint,
                  const PointingCamParam *param)
{
    out->position = Float4(0.0f, 0.0f, 0.0f, 0.0f);
    out->rotation = Float4(0.0f, 0.0f, 0.0f, 0.0f);
    const JointFrame013eb0a0 camera = pointingFrame();
    Float2 place(0.0f, 0.0f);
    if (model->unknown2d4 >= 1e-5f || model->unknown2d0 >= 1e-5f) {
        lookPlace(place, joint, camera.rotation);
    }
    const float power = param->interpolationFactor;
    out->rotation = valueAt(param->addRotations, place.x, place.y, power);
    out->position = valueAt(param->addPositions, place.x, place.y, power);
}
