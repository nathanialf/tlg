/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d4ed0.h"
#include "tlg_game_object016d3ef8.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_simd.h"

/* derived name: FUN_013ed3c0, the base-object destructor (D2) of Object016d4f90:
 * the body is empty; the reference at +0x20 is released, then the base's
 * destructor (FUN_013ed4f0, below), inlined here, releases
 * the one at +0x10. FUN_013ed3a0, slot 1, is the deleting one. The destructor
 * is the class's key function, so this file emits the vtable. */
Object016d4f90::~Object016d4f90() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_013ed390(Object016d4f90 *self) /* derived name */
{
    self->Object016d4f90::~Object016d4f90();
}

/* derived name: FUN_013ed4f0, the destructor of the base, Object016d4ed0: the body
 * is empty; the reference at +0x10 is released. FUN_013ed580, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits that vtable too. In this unit because Object016d4f90's destructor
 * holds its body at the unit's stage: with the base's destructor in another
 * unit the deleting destructor above takes Object016d4f90's destructor in
 * line (172 bytes for the base's 28), where the base calls it. */
Object016d4ed0::~Object016d4ed0() {}

/* derived names: what the link's rig holds: the object whose model has the
 * joints (+0x258) and, per fade entry, the index of its joint (+0x2a0) */
struct Rig013eb270 { /* derived name */
    u8 unknown0[0x258];
    Object016b9108 *object; /* +0x258 */
    u8 unknown260[0x40];
    const int *jointIndices; /* +0x2a0 */
};

/* derived names: a rig and the index of a fade entry in it */
struct Link013eb270 { /* derived name */
    u8 unknown0[0x10];
    Rig013eb270 *rig; /* +0x10 */
    int index;        /* +0x18 */
};

/* derived names: a position and a rotation, four-byte aligned (read with
 * `vmovups`) */
struct Frame013eb270 { /* derived name */
    Float4Data position;
    Float4Data rotation;
};

/* derived names: the fade's target entry of a joint, its position (+0x50)
 * and rotation (+0x60) computed from the model's pose on first use, the
 * entry's int at +0x90 set (func_00fba4b0.cpp's joint()) */
static inline FadeTargetEntry013d2490 &fadeEntry(Object016d3ef8 *fade,
                                                 const int &i) /* derived name */
{
    FadeTarget013d2490 *target = fade->owner->target;
    FadeTargetEntry013d2490 &entry = target->entries[i];
    if (!entry.unknown90) {
        FadeSkeleton013ce2d0 &skeleton = fade->model->skeleton;
        const int index = target->unknown28[i];
        FUN_013ce2d0(&skeleton, &entry.unknown50, index, skeleton.poses);
        FUN_013ce660(&skeleton, &entry.unknown60, index, skeleton.poses);
        entry.unknown90 = 1;
    }
    return entry;
}

const Float4 *FUN_0135b050(const Float4A *rotation, const Float4A *point); /* derived name */
Float4A *FUN_013cf1d0(Float4A *self, const Float4 &turn);                  /* derived name */

/* derived names: a position and a rotation, 16-byte aligned, turned by the
 * inverse of a rotation: the position through FUN_0135b050, the rotation by
 * the conjugate (leaf_01002610.cpp's Pose01002610) */
struct Pose013eb270 { /* derived name */

    void turnByInverse(const Float4A &turn)
    {
        FUN_0135b050(&turn, &position);
        FUN_013cf1d0(&rotation, Float4(-turn.x, -turn.y, -turn.z, turn.w));
    }

    Float4A position;
    Float4A rotation;
};

/* derived names: slot 6 of the vtables at 0x16d4ed0, 0x16d4f30, 0x16d4f90
 * and 0x16d4ff0: when the node's parent is the joint the link names in its
 * rig's model, the node placed at the frame relative to the joint's fade
 * entry: its position less the entry's, turned by the inverse of the
 * entry's rotation (w 1), and the conjugate of the entry's rotation */
// NONMATCHING: 675 bytes for 658, the frame (0x58) and the instructions' shapes the base's (round
// 1516E, 3 compiles); the registers: the base keeps this in r15, the fade in r12, the link in rbx,
// and reloads the stack guard's address after FUN_00ca2f80 (rematerialised); here the guard's
// address is held in rbx across the call (moved through r14) and this is spilled; the frame's
// copy is stored after the differences here, before them in the base
void Object016d4ed0::FUN_013eb270(Object016d3ef8 *fade, const Link013eb270 *link,
                                  const Frame013eb270 *frame) /* derived name */
{
    Object016b85e0 *node = held10.get();
    if (!node)
        return;
    Object016b85e0 *parent = node->parent;
    if (!parent)
        return;
    Object016b9108 *object = link->rig->object;
    if (!object)
        return;
    Model0148a5e0 *model = FUN_00ca2f80(object);
    if (!model)
        return;
    Joint0148a5e0 *joint = model->joints.at(link->rig->jointIndices[link->index]);
    if (!joint || joint != parent)
        return;
    FadeTargetEntry013d2490 &entry = fadeEntry(fade, link->index);
    const Vec4 &origin = entry.unknown50;
    Pose013eb270 pose = {Float4A(frame->position.x - lane(origin, 0),
                                 frame->position.y - lane(origin, 1),
                                 frame->position.z - lane(origin, 2), frame->position.w),
                         Float4A(frame->rotation)};
    pose.turnByInverse(reinterpret_cast<const Float4A &>(entry.unknown60));
    held10.get()->setPosition(Float4A(pose.position.x, pose.position.y, pose.position.z, 1.0f));
    held10.get()->setRotation(pose.rotation);
}
