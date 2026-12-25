/* src/include/tlg_game_object016b9fe8.h: the class whose vtable is at
 * 0x16b9fe8, registered as "RagdollDriver" (game region; docs/TARGETS.md).
 * The field names are the registration's (FUN_00d15970, 0xd1c6eb: 0x170
 * bytes, parent "RagdollExt"); every other name is derived. */
#ifndef TLG_GAME_OBJECT016B9FE8_H
#define TLG_GAME_OBJECT016B9FE8_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_characteranimationext.h"
#include "tlg_game_object016b7e70.h"
#include "tlg_game_object016ba058.h"

/* derived names: the class whose vtable is at 0x16b9fe8
 * (config/vtables.derived.base.txt), the 0x170-byte object the factory
 * FUN_00d11e80 makes (FUN_00d121a0 deletes it). FUN_00d121b0 is its
 * complete destructor: the vtable stored, the two locked arrays at +0x158
 * and +0x138 given back, the two Object016b7e70 at +0xa8 and +0x50
 * destroyed, then its base's destructor FUN_00d157e0 as a tail call.
 * FUN_00d12270, slot 1, is the deleting one. The arrays' elements are not
 * traced (no destructor runs on them). The destructor is the class's key
 * function (leaf_00d121b0.cpp). */
class Object016b9fe8 : public Object016ba058 /* derived name */
{
  public:
    /* inlined in the creator FUN_00d11e80 after RagdollExt's (the object
     * handed to the holder, `call 0xd1da80` at 0xd11fd4): the vptr, the
     * members in their order (the two Object016b7e70 as their own
     * constructor builds them; minForce to angularLimitsTauFactor from one
     * 32-byte constant, 0xd120c7; pivotTransitTime 0.25), then the base's
     * priority set to 1 (0xd12171) */
    Object016b9fe8(const Name &name)
        : Object016ba058(name), animation(0), flags(0), debugFlags(0), debugPropsFlags(0),
          minForce(-3.402823466e+38f), maxForce(3.402823466e+38f), stiffness(1.0f), damping(0.5f),
          proportionalRecoveryVelocity(0.0f), constantRecoveryVelocity(0.0f),
          maxFrictionTorque(0.0f), angularLimitsTauFactor(0.8f), rdNodeFlags(0), debugPrimFlags(0),
          pivotTransitTime(0.25f)
    {
        priority = 1;
    }

    virtual ~Object016b9fe8();

    /* +0x48, +0x50, +0xa8 public: FUN_00719c40, a member of the character's class, sets the
     * animation (0x71a9ce) and makes the two poses (0x71a9ef to 0x71aa08, 0x71aa14 to 0x71aaf6).
     * +0x48: zero from the constructor. Inferred: the animation is what the base keeps at
     * [rsp + 0xb8] there */
    CharacterAnimationExt *animation; /* derived name */
    Object016b7e70 unknown50;         /* +0x50 */
    Object016b7e70 unknowna8;         /* +0xa8 */

  private:
    u32 flags;                          /* +0x100 */
    u32 debugFlags;                     /* +0x104 */
    u32 debugPropsFlags;                /* +0x108 */
    float minForce;                     /* +0x10c */
    float maxForce;                     /* +0x110 */
    float stiffness;                    /* +0x114 */
    float damping;                      /* +0x118 */
    float proportionalRecoveryVelocity; /* +0x11c */
    float constantRecoveryVelocity;     /* +0x120 */
    float maxFrictionTorque;            /* +0x124 */
    float angularLimitsTauFactor;       /* +0x128 */
    u32 rdNodeFlags;                    /* +0x12c */
    u32 debugPrimFlags;                 /* +0x130 */
    u8 unknown134[0x4];
    Array01343a80<int> unknown138;          /* +0x138 */
    float pivotTransitTime;                 /* +0x150 */
    Array01343a80<int> rigidBodyResetCount; /* +0x158 */
};

static_assert(sizeof(Object016b9fe8) == 0x170, "Object016b9fe8: the registered size");

#endif
