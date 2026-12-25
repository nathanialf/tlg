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
#include "tlg_math.h"

/* derived names: an element of the driver's array at +0x138, one for each RdNode of the
 * ragdoll, 32 bytes aligned to 16. Its sizing makes each (FUN_00719c40, 0x71abbf to 0x71abce: two
 * zero words stored apart and (0, 0, 0, 1) in one unaligned 16-byte store). Inferred: the two
 * words are of two types, an int and a float in this order (two ints side by side would be one
 * 8-byte store); what they and the four floats hold is not read */
struct Entry016b9fe8 { /* derived name; field names derived */
    int unknown0;      /* +0x0 */
    float unknown4;    /* +0x4 */
    Float4A unknown10; /* +0x10 */

    Entry016b9fe8() : unknown0(0), unknown4(0.0f), unknown10(0.0f, 0.0f, 0.0f, 1.0f) {}
};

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
     * +0x48: zero from the constructor. READ (0x719ec6): the animation's pose is what is kept at
     * [rsp + 0xb8] there */
    Object016b7e70 *animation; /* derived name: the pose of the character's animation (its +0xa0) */
    Object016b7e70 unknown50;  /* +0x50 */
    Object016b7e70 unknowna8;  /* +0xa8 */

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

  public:
    /* +0x138 and +0x158 public: FUN_00719c40, a member of the character's class, sizes both to
     * the ragdoll's RdNodes and sets every element (0x71ab05 to 0x71ac2b, 0x71ac2d to 0x71acf9).
     * +0x138's elements are 32 bytes (`shl eax, 5`, 0x71ab3b) aligned to 16 (0x71ab59) */
    Array01343a80<Entry016b9fe8> unknown138; /* +0x138 */

  private:
    float pivotTransitTime; /* +0x150 */

  public:
    Array01343a80<int> rigidBodyResetCount; /* +0x158 */
};

static_assert(sizeof(Object016b9fe8) == 0x170, "Object016b9fe8: the registered size");

#endif
