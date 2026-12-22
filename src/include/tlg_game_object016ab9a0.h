/* src/include/tlg_game_object016ab9a0.h: the class whose vtable is at
 * 0x16ab9a0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AB9A0_H
#define TLG_GAME_OBJECT016AB9A0_H

#include "tlg_game_name.h"
#include "tlg_math.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16ab9a0
 * (config/vtables.derived.base.txt, stored by FUN_005a8340 FUN_005aada0), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its own fields from +0x24
 * are traced where its creator FUN_005a8340 sets them and its destructor FUN_005aada0
 * tears them down. 0xb0 bytes (`mov edi, 0xb0` before operator new). The
 * same fields from +0x30 as Object016d21d8. */
class Object016ab9a0 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_005a8340: the vptr, the fields in their order (the
     * zeros at +0x30 one 16-byte integer store, the four floats at +0x40 and
     * the eight at +0x90 one store each; the copies of FLOAT_ONE
     * integer stores, so the floats around them stay apart); then the
     * body: the int at +0x28 */
    Object016ab9a0(const Name &name)
        : Object016b9108(name), unknown30(0), unknown34(0), TargetFilter(0), NonContactGroup(0),
          Mass(1.0f), LinearDamping(1.0f), AngularDamping(0.99f), MaxLinearVelocity(200.0f),
          MaxAngularVelocity(100.0f), InverseInertia(-1.0f, -1.0f, -1.0f, FLOAT_ONE),
          InverseInertiaRatio(FLOAT_ONE, FLOAT_ONE, FLOAT_ONE, FLOAT_ONE), Restitution(0.2f),
          Friction(0.3f), GravityFactor(1.0f), ShapeTranslation(0.0f, 0.0f, 0.0f, 1.0f),
          ShapeRotation(0.0f, 0.0f, 0.0f, 1.0f)
    {
        ValidPropertyFlags = 0;
    }

    virtual ~Object016ab9a0();

    /* the names of the fields up to ShapeRotation are the registration's */
    Name RdNodeBoneName;    /* +0x24: released by the destructor (`mov eax, [rbx+0x24]; shl 5`) */
    int ValidPropertyFlags; /* +0x28: zero from the constructor's body; which of the fields
                             * FUN_0135b640 takes */
    u8 unknown2c[0x4];
    int unknown30;            /* +0x30: zero from the constructor; not traced */
    int unknown34;            /* +0x34: zero from the constructor; not traced */
    int TargetFilter;         /* +0x38: zero from the constructor */
    int NonContactGroup;      /* +0x3c: zero from the constructor */
    float Mass;               /* +0x40: 1.0 from the constructor */
    float LinearDamping;      /* +0x44: 1.0 from the constructor */
    float AngularDamping;     /* +0x48: 0.99 from the constructor */
    float MaxLinearVelocity;  /* +0x4c: 200.0 from the constructor */
    float MaxAngularVelocity; /* +0x50: 100.0 from the constructor */
    u8 unknown54[0xc];
    Float4A InverseInertia;      /* +0x60: (-1, -1, -1, FLOAT_ONE) from the constructor */
    Float4A InverseInertiaRatio; /* +0x70: four times FLOAT_ONE from the constructor */
    float Restitution;           /* +0x80: 0.2 from the constructor */
    float Friction;              /* +0x84: 0.3 from the constructor */
    float GravityFactor;         /* +0x88: 1.0 from the constructor */
    Float4A ShapeTranslation;    /* +0x90: (0, 0, 0, 1) from the constructor */
    Float4A ShapeRotation;       /* +0xa0: (0, 0, 0, 1) from the constructor */
};

#endif
