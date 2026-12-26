/* src/include/tlg_game_object016ac8c8.h: the class whose type registers as
 * "DynamicsAerial" (game region; docs/TARGETS.md). The field names in quotes
 * are the registration's strings; every other name here is derived. */
#ifndef TLG_GAME_OBJECT016AC8C8_H
#define TLG_GAME_OBJECT016AC8C8_H

#include <stddef.h>

#include "tlg_game_object00774560.h"

/* derived names: the class whose vtable is at 0x16ac8c8
 * (config/vtables.derived.base.txt), the registered "DynamicsAerial"
 * (FUN_007b3320, the type at 0x5817478: 0x1f0 bytes, parent
 * "DynamicsCharacter"). Built in line by its creator FUN_00760f90 after
 * Object00774560's constructor (`call 0x774370`): the vptr, the Name at
 * +0x1e8 emptied, then the base's +0x7c 0.1 and the registered fields'
 * defaults in the order of the stores (0x7610b3 to 0x761118). Its complete destructor FUN_00761150 (leaf_00761150.cpp)
 * stores the vtable, releases its Name at +0x1e8, then tail-calls its
 * base's destructor (0x774560); FUN_007611b0, slot 1, is the deleting one.
 * The destructor is the class's key function, so that file emits the
 * vtable. */
class Object016ac8c8 : public Object00774560 /* derived name */
{
  public:
    Object016ac8c8(const Name &name) : Object00774560(name)
    {
        unknown7c = 0.1f;
        FallMaxVelocityOs = Float4A(3.4028235e38f, 3.4028235e38f, 3.4028235e38f, 1.0f);
        unknown170 = 1.0f;
        InheritVelocityContactDumping = 1.0f;
        InheritMaxVelocityOs = Float4A(3.4028235e38f, 3.4028235e38f, 3.4028235e38f, 1.0f);
        GravityAccelerationConvergeToZeroTime = 0.0f;
        fallTime = 0.0f;
        joint = -1;
        DebugInheritVelocityRatio = -1.0f;
        DebugInheritLerpTime = -1.0f;
        DebugFallMaxVelocityOs = 0;
    }

    virtual ~Object016ac8c8();
    virtual void slot7(Start00774760 *pose); /* FUN_00761f10, func_00762e20.cpp */
    virtual void slot14(Pose0077bac0 *pose); /* FUN_00762b30 */

    /* the fields from here to +0x1ec without quotes are named from slot 7 */
    u8 unknownfc[0x4];
    Float4A rootPosition;      /* +0x100: the body's position before the joint's offset */
    Float4A inheritVelocity;   /* +0x110: scaled by +0x174 in slot 14 */
    Float4A fallVelocity;      /* +0x120: from VECTOR_W, the pose's fall steps added up */
    Float4A FallMaxVelocityOs; /* +0x130: "FallMaxVelocityOs" */
    u8 unknown140[0x30];
    float unknown170;                    /* +0x170: 1.0 from the constructor */
    float InheritVelocityContactDumping; /* +0x174: "InheritVelocityContactDumping" */
    u8 unknown178[0x8];
    Float4A InheritMaxVelocityOs; /* +0x180: "InheritMaxVelocityOs" */
    Float4A inheritVelocityRatio; /* +0x190: what the ratio of +0x110 goes to, lane by lane */
    float inheritLerpTime;        /* +0x1a0: the time it takes to go there */
    float
        GravityAccelerationConvergeToZeroTime; /* +0x1a4: "GravityAccelerationConvergeToZeroTime" */
    float fallLerpTime; /* +0x1a8: the time the fall takes to its full step; below zero none */
    float fallTime;     /* +0x1ac: zero from the constructor, the steps added up */
    float DebugInheritVelocityRatio; /* +0x1b0: "DebugInheritVelocityRatio" */
    float DebugInheritLerpTime;      /* +0x1b4: "DebugInheritLerpTime" */
    int DebugFallMaxVelocityOs;      /* +0x1b8: "DebugFallMaxVelocityOs" (record kind 0) */
    float fallRatio;                 /* +0x1bc: the share of the fall step taken */
    float brakeTime;                 /* +0x1c0: the time to converge, zero while it does not */
    float brakeVelocity;             /* +0x1c4: the fall velocity under which it does */
    u8 unknown1c8[0x8];
    Float4A velocity;            /* +0x1d0: the inherited and the fall velocity */
    unsigned PreviousInnerState; /* +0x1e0: "PreviousInnerState" */
    /* +0x1e4: "InnerState"; slot 14 scales +0x110 when it is 1 */
    unsigned InnerState;
    Name StabilizeOrientBone; /* +0x1e8: "StabilizeOrientBone" */
    int joint; /* +0x1ec: -1 from the constructor: none; its index among the pose's joints */
};

static_assert(offsetof(Object016ac8c8, FallMaxVelocityOs) == 0x130 &&
                  offsetof(Object016ac8c8, InheritVelocityContactDumping) == 0x174 &&
                  offsetof(Object016ac8c8, InheritMaxVelocityOs) == 0x180 &&
                  offsetof(Object016ac8c8, DebugFallMaxVelocityOs) == 0x1b8 &&
                  offsetof(Object016ac8c8, StabilizeOrientBone) == 0x1e8 &&
                  sizeof(Object016ac8c8) == 0x1f0,
              "Object016ac8c8: the registered DynamicsAerial");

#endif
