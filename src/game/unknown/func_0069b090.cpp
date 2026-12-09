/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_pointingcamera.h"
#include "tlg_game_rotation.h"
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
// NONMATCHING: 82 of 139, the size equal: VECTOR_W's eight copies read each 64-bit half right
// before its two stores in the base where setLanes reads both halves first (cookbook 18022, open);
// and +0x304/+0x330 are zeroed by memsets MemCpyOpt makes in PointingCamera's constructor (placed
// before the 3 at +0x3d4) where here Object016cb5f0's own constructor makes them (before +0x350).
PointingCamera::PointingCamera(const Name &name)
    : Object016c7d08(name, 3), unknown350(0), unknown4e0(0.0f, 0.0f, 0.0f, 0.0f),
      unknown4f0(0.0f, 0.0f, 0.0f, 0.0f), unknown500(0.0f, 0.0f, 0.0f, 0.0f), unknown510(0)
{
    Init();
}

extern const char D_15cb254[8]; /* "jt_Neck" */

/* derived names: the joint the name names in the model of the object in
 * the cameras' slot (leaf_00613440.cpp) */
Joint0148a5e0 *FUN_00613520(Cameras057c9390 *self, u32 slot, const Name *name); /* derived name */

/* derived names: sets up the object's path from the first point to the
 * second (1418 bytes, not written; the drawer of func_007253f0.cpp is the
 * same object): the kind, an owner, two ints */
void FUN_0135ead0(Object016cb318 *object, const Float4A &from, const Vec4 &to, const Float4A &up,
                  int kind, void *owner, int unknown, int unknown2); /* derived name */

/* derived names: the point of the joint the name names in the model of the
 * object in the cameras' slot, this file's VECTOR_W when there is none */
static inline Float4A jointPoint(Cameras057c9390 *cameras, u32 slot, const Name &name)
{
    Float4A point(reinterpret_cast<const Float4Data &>(VECTOR_W));
    if (Joint0148a5e0 *joint = FUN_00613520(cameras, slot, &name))
        point = joint->point1c0();
    return point;
}

/* derived names: the object's sphere given the radius, then its path set
 * from the one point to the other, this file's VECTOR_W the third */
static inline void follow(Object016cb318 &object, const Float4A &from, const Vec4 &to, float radius)
{
    object.setRadius(radius);
    FUN_0135ead0(&object, from, to,
                 Float4A(Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W))), 0x400, 0, 0,
                 1);
}

/* the player's instruction's base position copied to the point at +0x280,
 * the third object at +0x530 set from the player's "jt_Neck" joint to it,
 * its sphere's radius the parameters' plus 0.01, then the point it gives
 * back, when it has one */
// NONMATCHING: 96/163 in the module, 735 bytes for 738 (round 1628C, 6 compiles; landed: the frame (the
// name a temporary of the call, the third point made in follow()), the default point's halves each read
// before their stores, hasPoint() an int made in each arm; in the module the name's index stays in r14d
// across FUN_00613520 as the base's, where a mini of two units reloads it). Left: (a) the lerps' order
// (the base: y and x in pairs, z after; here x, z, y; round 1637C: lerpPoint's lanes worked out y, x,
// z as statements gave the same bytes, 96/163 in the module); (b) the part's arms: the base merges the
// range tests with the holder's setne and zero-extends the null test apart (one `movzx ecx, cl` more):
// block placement puts the null arm after the setne arm's merge block in the base (the merge then tail
// duplicated into it), between them here.
void PointingCamera::FUN_00691620()
{
    object190.unknownF0[0] = instruction528->basePos;
    const Float4A neck = jointPoint(cameras28, 0, Name(D_15cb254));
    follow(members530[2], neck, object190.unknownF0[0], param()->Common_collRadius + 0.01f);
    if (members530[2].hasPoint()) {
        const Float4 point = members530[2].point();
        Vec4 &target = object190.unknownF0[0];
        lane(target, 0) = point.x;
        lane(target, 1) = point.y;
        lane(target, 2) = point.z;
        lane(target, 3) = point.w;
    }
}
