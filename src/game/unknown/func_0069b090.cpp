/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_direction.h"
#include "tlg_game_fixcamera.h"
#include "tlg_game_frameturn.h"
#include "tlg_game_jointpoint.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a96d0.h"
#include "tlg_game_pointingcamera.h"
#include "tlg_game_rotation.h"
#include "tlg_game_rotationaxis.h"
#include "tlg_game_segment0135ead0.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0069b090 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 5 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c627c[41];
extern const char D_15c62a5[40];
extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_58143b0(D_15cb5dd, false);
Name D_58143b4(D_15cb5e6, false);
Name D_58143b8(D_15c627c);
Name D_58143bc(D_15c62a5);
Name D_58143c0(D_15ca420, false);

/* PointingCamera's constructor (tlg_game_pointingcamera.h): Object016c7d08
 * with index 3, the members in their order, the three objects at +0x530 by
 * their constructor (FUN_00615670), then slot 5, Init, through the vtable */
PointingCamera::PointingCamera(const Name &name)
    : Object016c7d08(name, 3), step(0), unknown308(0), unknown30c(0.0f), unknown310(0),
      unknown330(0.0f, 0.0f, 0.0f, 0.0f), isChasePulse(0), isImpactPulse(0),
      unknown4e0(0.0f, 0.0f, 0.0f, 0.0f), unknown4f0(0.0f, 0.0f, 0.0f, 0.0f),
      unknown500(0.0f, 0.0f, 0.0f, 0.0f), unknown510(0)
{
    Init();
}

extern Type00503fb0 *D_57d35a8; /* derived name: the type of PlayerAi2Ext */

/* derived name: the manager's "camera" (+0x98), the registered class Camera
 * (0x510 bytes), with the angle it sees and what it makes of it */
class Camera00691240 : public Object016b85e0 /* derived name */
{
  public:
    /* half a height of 43.3 over the half angle's tangent (0x6915d5) */
    void setFov(float degrees) /* derived name */
    {
        fov = degrees;
        focalLength = 21.65f / tanf(degrees * (3.14159265f / 360.0f));
    }

    u8 unknown238[0x1c8];
    float fov;         /* +0x400: derived name; in degrees */
    float focalLength; /* +0x404: derived name */
};

/* FUN_00691240: PointingCamera's slot 8 (tlg_game_pointingcamera.h): the
 * player's instruction found again and, with one, the step's work done; the
 * zoom's phase moved on (waiting, in, staying, out) and the angle it adds;
 * then the place and the rotation of the direction kept at +0x2c0 given to
 * the cameras' record and the angle to its camera, unless bit 10 of
 * "dbgFlags" keeps them */
// NONMATCHING: 978 bytes for 990, 60 of 194 instructions equal in place (linked mini, round 2980D, r814). The base jumps to
// slot 12 (0x691615) where ours calls it, and keeps the place in the frame's last slot (-0x80, 0x69147f), ours in its first.
void PointingCamera::slot8(const Source0061aeb0 *source)
{
    Object016b85e0 *node = cameras28->objects1e8[0];
    const Object016a96d0 *player =
        node ? static_cast<const Object016a96d0 *>(node->component(D_57d35a8)) : 0;
    instruction528 = player ? player->instruction570.get() : 0;
    if (!instruction528)
        return;
    FUN_00691620();
    FUN_00691910();
    const Object016cb5b8 *params = param();
    unknown32c += cameras28->unknown180;
    switch (unknown328) {
    case 0:
        unknown324 = 0.0f;
        break;
    case 1:
        if (unknown32c >= params->Zoom_waitTimer) {
            unknown328 = 2;
            unknown32c = 0.0f;
        }
        break;
    case 2: {
        float ratio = unknown32c / params->Zoom_inTimer;
        ratio = ratio < 1.0f ? ratio : 1.0f;
        if (zoomInCurve.get())
            ratio = zoomInCurve.get()->FUN_01331a00(ratio);
        unknown324 = ratio * params->Zoom_fovOfs;
        if (unknown32c >= params->Zoom_inTimer) {
            unknown328 = 3;
            unknown32c = 0.0f;
        }
        break;
    }
    case 3:
        if (unknown32c >= params->Zoom_stayTimer) {
            unknown328 = 4;
            unknown32c = 0.0f;
        }
        break;
    case 4: {
        float ratio = unknown32c / params->Zoom_outTimer;
        ratio = ratio < 1.0f ? ratio : 1.0f;
        if (zoomOutCurve.get())
            ratio = zoomOutCurve.get()->FUN_01331a00(ratio);
        else
            ratio = 1.0f - ratio;
        unknown324 = ratio * params->Zoom_fovOfs;
        if (unknown32c >= params->Zoom_outTimer) {
            unknown328 = 0;
            unknown32c = 0.0f;
        }
        break;
    }
    }
    const Float4 place(object190.unknown110);
    const Float4A direction(-object190.unknown130.x, -object190.unknown130.y,
                            -object190.unknown130.z, 1.0f);
    const float sine = -direction.y;
    const float pitch = asinf(sine < -1.0f ? -1.0f : (sine < 1.0f ? sine : 1.0f));
    const float yaw = atan2f(direction.x, direction.z);
    Float4A turned;
    FUN_0020c3b0(&turned, pitch * (180.0f / 3.14159265f), yaw * (180.0f / 3.14159265f), 0.0f);
    const Quaternion rotation(turned);
    if (step != 4) {
        object190.unknown150 = place;
        object190.unknown160 = rotation;
    }
    if (!(cameras28->dbgFlags & 0x400))
        cameras28->placeb0 = place;
    if (!(cameras28->dbgFlags & 0x400))
        cameras28->rotationc0 = rotation;
    if (!(cameras28->dbgFlags & 0x400))
        static_cast<Camera00691240 *>(cameras28->node98)->setFov(unknown31c + unknown324);
    slot12();
}

extern const char D_15cb254[8]; /* "jt_Neck" */

/* derived names: the object's sphere given the radius, then its segment set
 * from the one point to the other (the object and the second point are
 * worked out before the radius is looked at, 0x6916fb) */
static inline void follow(Object016cb318 &object, const Float4A &from, const Float4A &to,
                          float radius)
{
    object.setRadius(radius);
    setSegment(&object, from, to, 0x400, 0, 1);
}

/* the player's instruction's base position copied to the point at +0x280,
 * the third object at +0x530 set from the player's "jt_Neck" joint to it,
 * its sphere's radius the parameters' plus 0.01, then the point it gives
 * back, when it has one */
void PointingCamera::FUN_00691620()
{
    object190.unknownF0 = instruction528->position60;
    const Float4A neck = jointPoint(cameras28, 0, Name(D_15cb254));
    follow(members530[2], neck, object190.unknownF0, param()->Common_collRadius + 0.01f);
    if (members530[2].hasPoint()) {
        const Float4 point = members530[2].point();
        object190.unknownF0.set(point.x, point.y, point.z, point.w);
    }
}

/* FUN_006996b0: PointingCamera's slot 10 (tlg_game_pointingcamera.h): the
 * player's instruction found again and, with one, the camera started from
 * the source's place and rotation: the rod from the point at +0x280 to the
 * place (this file's VECTOR_Z where the two are one, 0x5814270), the
 * followers put where they lead, the mode chosen and the steps cleared */
void PointingCamera::slot10(const Source0061aeb0 *source)
{
    Object016b85e0 *node = cameras28->objects1e8[0];
    if (!node) {
        instruction528 = 0;
        return;
    }
    const Object016a96d0 *player = static_cast<const Object016a96d0 *>(node->component(D_57d35a8));
    if (!player) {
        instruction528 = 0;
        return;
    }
    instruction528 = player->instruction570.get();
    if (!instruction528)
        return;
    FUN_00691620();
    const Float4 place(source->unknown120);
    const Float4A rotation = source->unknown140;
    aimFrame(object190.frame80, object190.unknownF0, place);
    object190.frameB0.unknown0 = object190.frame80.unknown0;
    object190.frameB0.unknown10 = object190.frame80.unknown10;
    object190.frameB0.unknown20 = object190.frame80.unknown20;
    object90.setPlace(object190.unknownF0);
    object110.unknown10 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    object110.unknown10.x = object190.frame80.unknown20;
    object110.unknown20 = object110.unknown10;
    object110.unknown30 = object110.unknown10;
    object110.unknown40 = Record00639e80();
    object110.unknown78_0 = 3;
    mode = instruction528->unknown28c & 2;
    if (cameras28->unknown230 && cameras28->unknown230 == cameras28->objects1e8[1])
        mode |= 1;
    base68 = &param()->Base_Pointing + mode;
    step = 0;
    unknown308 = 0;
    unknown30c = 0.0f;
    object190.unknown110 = place;
    object190.unknown120 = place;
    const Float4A front = frontOf(rotation);
    object190.unknown130 = Float4A(-front.x, -front.y, -front.z, 1.0f);
    object190.unknown140 = object190.unknown130;
    object190.setPlace(object190.unknown130);
    unknown31c = source->unknown400;
    unknown320 = unknown31c;
    unknown328 = 0;
    unknown324 = 0.0f;
    isChasePulse = 0;
    isImpactPulse = 0;
    members530[0].setRadius(param()->Common_collRadius);
    members530[1].setRadius(param()->Common_collRadius);
}
