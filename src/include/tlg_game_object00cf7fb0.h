/* src/include/tlg_game_object00cf7fb0.h: the class whose destructor is
 * 0xcf7fb0, a base of other game classes (game region; docs/TARGETS.md).
 * Every name here is derived but the fields', which its type's registration
 * gives. */
#ifndef TLG_GAME_OBJECT00CF7FB0_H
#define TLG_GAME_OBJECT00CF7FB0_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_fieldvector.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b9ba0
 * (config/vtables.derived.base.txt) and whose complete destructor is
 * 0xcf7fb0 (leaf_00cf7fb0.cpp, the class's key function: that file emits
 * the vtable). The classes derived from it tail-call that destructor from
 * their own (the files that include this header). The class's other slots
 * are not traced. */
class Object016b9ba0;

class hknpShape; /* tlg_hk_reflect.h */

/* derived name: what the pointer at +0xb8 of the class below points to: a
 * pointer back to such an object at +0x20 and the physics world's shape at
 * +0x28 (FUN_00eb2c90 gives it to a body, 0xea1939 to a query); the rest is not traced */
struct Link00cf7fb0 { /* derived name */
    u8 unknown0[0x20];
    Object016b9ba0 *owner20; /* +0x20 */
    hknpShape *shape28;      /* +0x28 */
};

class Object016b9ba0 : public Object016b9108 /* derived name */
{
  public:
    /* defined in the class's unit (leaf_00cf7fb0.cpp): the units of the
     * derived classes call it and the link inlines it in their creators (the
     * bounds' 16-byte store at +0x9c is made in that unit: the sphere's, the
     * box's and the capsule's own bounds, stored over it in pieces, leave it
     * standing at 0xcfe48b, 0xcf8471 and 0xcf8c6b) */
    Object016b9ba0(const Name &name, int kind);

    virtual ~Object016b9ba0();

    /* derived name: the link at +0xb8 (0xea1929) */
    const Link00cf7fb0 *link() const
    {
        return linkb8;
    }

    /* the physics world's shape (0xeb2d95 to 0xeb2d9c) */
    hknpShape *shape() const /* derived name */
    {
        return linkb8->shape28;
    }

  protected:
    /* derived name: the bounds of a shape about its origin: the lower corner
     * the extent negated with its w, the upper corner the extent */
    void setBounds(const FieldVector &extent)
    {
        boxMin = FieldVector(-extent.v[0], -extent.v[1], -extent.v[2], extent.v[3]);
        boxMax = extent;
    }

    u8 unknown24[0x4];
    int unknown28; /* +0x28: zero from the constructor; not traced */
    int unknown2c; /* +0x2c: zero from the constructor; not traced */
    int unknown30; /* +0x30: zero from the constructor; not traced */
    int unknown34; /* +0x34: zero from the constructor; not traced */
    u8 unknown38[0x8];
    /* +0x40 to +0xa0 and +0xb0: the names the type's registration gives the
     * fields ("PhysicsShape", FUN_00cf67f0) */
    Float4 translation;  /* +0x40: "translation" */
    Float4 rotation;     /* +0x50: "rotation" */
    float scale;         /* +0x60: "scale", 1.0 from the constructor */
    float density;       /* +0x64: "density", 1.0 from the constructor */
    float inertiaFactor; /* +0x68: "inertiaFactor", 1.5 from the constructor */
    u8 unknown6c[0x4];
    Float4 centerOfMassOffset; /* +0x70: "centerOfMassOffset", the origin from the constructor */
    int attribValue;           /* +0x80: "attribValue", zero from the constructor */
    u8 unknown84[0xc];
    FieldVector boxMin; /* +0x90: "boxMin" */
    FieldVector boxMax; /* +0xa0: "boxMax" */
    int type;           /* +0xb0: "type", the constructor's argument (0 to 7) */
    u8 unknownb4[0x4];
    /* +0xb8: null from the constructor; the destructor clears the link's
     * pointer back (its +0x20) and that object's own +0xb8 */
    Link00cf7fb0 *linkb8;
    /* +0xc0: a counted reference, empty from the constructor, released by
     * the destructor */
    Ref00503fb0<Object016b9108> heldc0;
};

#endif
