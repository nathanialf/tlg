/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_jointpoint.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_pointingcamera.h"
#include "tlg_game_rotation.h"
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
    object190.unknownF0 = instruction528->basePos;
    const Float4A neck = jointPoint(cameras28, 0, Name(D_15cb254));
    follow(members530[2], neck, object190.unknownF0, param()->Common_collRadius + 0.01f);
    if (members530[2].hasPoint()) {
        const Float4 point = members530[2].point();
        object190.unknownF0.set(point.x, point.y, point.z, point.w);
    }
}
