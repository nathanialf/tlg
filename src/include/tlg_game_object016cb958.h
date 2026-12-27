/* src/include/tlg_game_object016cb958.h: the class whose vtable is at
 * 0x16cb958 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CB958_H
#define TLG_GAME_OBJECT016CB958_H

#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* the class FUN_007b3320 registers (0x7b6ea5: the name "ImpactRigidBodyParamElem", the size 0x80)
 * with the fields below: what a rigid body of the character's impacts is given. FUN_0072d3d0 hands
 * them to a body and to its capsule (0x72e26e to 0x72e524). "ImpactRigidBodyParam", registered with
 * it for its parent, has its own name in the tail padding, at +0x74 */
class ImpactRigidBodyParamElem : public Object016b9108
{
  public:
    ImpactRigidBodyParamElem(const Name &name)
        : Object016b9108(name), ImpactRigidBodyMass(3.0f),
          ImpactRigidBodyMaxAngularVelocity(100.0f),
          ImpactRigidBodyInvInertia(-1.0f, -1.0f, -1.0f, FLOAT_ONE),
          ImpactRigidBodyHalfHeight(0.6f), ImpactRigidBodyRadius(0.4f),
          ImpactRigidBodyRotation(0.0f, 0.0f, 0.0f, 1.0f),
          ImpactRigidBodyTranslation(0.0f, 0.0f, 0.0f, 1.0f), ImpactRigidBodyInterpolateTime(0)
    {
    }

    float ImpactRigidBodyMass;               /* +0x24 */
    float ImpactRigidBodyMaxAngularVelocity; /* +0x28 */
    Float4A ImpactRigidBodyInvInertia;       /* +0x30 */
    float ImpactRigidBodyHalfHeight;         /* +0x40 */
    float ImpactRigidBodyRadius;             /* +0x44 */
    Float4A ImpactRigidBodyRotation;         /* +0x50 */
    Float4A ImpactRigidBodyTranslation;      /* +0x60 */
    /* +0x70: a zero from the constructor. INFERRED: the type, from that store alone */
    int ImpactRigidBodyInterpolateTime;
};

/* derived names: the class whose vtable is at 0x16cb958
 * (config/vtables.derived.base.txt, stored by FUN_007a2150 FUN_0136c1e0 FUN_0136c2a0), derived from
 * ImpactRigidBodyParamElem: its slots 2 to 4 are the root's. Its own fields
 * from +0x24 are traced only where its destructor FUN_0136c1e0 tears them down
 * (the Name at +0x74); the rest are not traced.
 * The destructor is implicit: FUN_0136c1e0 and the deleting
 * FUN_0136c2a0 sit in the stretch of inline functions (from 0x1340000)
 * while the constructor is out of line, so the class has no key function
 * and the unit that constructs it (leaf_007a2150.cpp) emits the vtable
 * with both. */
class Object016cb958 : public ImpactRigidBodyParamElem /* derived name */
{
  public:
    /* inlined in the creator FUN_007a2150: the base (its fields before this class's vptr), the vptr, the empty name */
    Object016cb958(const Name &name) : ImpactRigidBodyParamElem(name) {}

    /* the object as this class, or null, as Object016cba00's; out of line
     * (leaf_007a2150.cpp) */
    static Object016cb958 *cast(Object016b9108 *object); /* derived name */

    /* +0x74: released by the destructor (`mov eax, [rbx+0x74]; shl 5`); what
     * FUN_00726d00 looks the object up by */
    Name name74;

  private:
    u8 unknown78[0x8]; /* the rest of the 0x80 bytes the creator allocates; not traced */
};

#endif
