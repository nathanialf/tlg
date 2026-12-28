/* src/include/tlg_game_object016be8d0.h: the material object made from a
 * description and its base (game region; docs/TARGETS.md), joined from
 * leaf_00ea8450.cpp, leaf_00eb2710.cpp and leaf_00cef1f0.cpp. Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT016BE8D0_H
#define TLG_GAME_OBJECT016BE8D0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_hk_reflect.h"
#include "tlg_game_listslot.h"

class Object00cef1f0; /* derived name */

/* derived names: the description an object is made from; +0x38 points back
 * to its object (FUN_00ea83b0). The executable registers it as
 * "PhysicsMaterial", 0x50 bytes, its three floats by these names
 * (FUN_00ced910 at 0xcedfe3); its name is read at +0xc (0xeb2538). */
struct Desc00ea83b0 { /* derived name */
    u8 unknown0[0xc];
    Name name; /* +0xc */
    u8 unknown10[0x28];
    Object00cef1f0 *object38; /* +0x38 */
    float dynamicFriction;    /* +0x40 */
    float staticFriction;     /* +0x44 */
    float restitution;        /* +0x48 */
};

/* derived names: a class whose vtable is at 0x16b97a0
 * (config/vtables.derived.base.txt; stored by FUN_00cef1f0 FUN_00eb2710):
 * slot 0, FUN_00cef1f0, the complete destructor, slot 1, FUN_00cef200, the
 * deleting one (operator delete of the object), slot 2 pure (0x58a0); in
 * Object016be8d0 it is FUN_013cca30, whether the object holds a material.
 * The complete destructor stores the vptr and returns: its body, empty, is
 * in leaf_00cef1f0.cpp, and the member's destructor (tlg_game_listslot.h)
 * is defined elsewhere, so the store stays, the empty call gone after the
 * link. The deleting destructor: dead store elimination drops the vptr
 * store before operator delete. Its constructor's stores come
 * before the derived class's vptr store in FUN_00ea83b0 (0xea83dd to
 * 0xea83f0), so its members are these. */
class Object00cef1f0 /* derived name */
{
  public:
    explicit Object00cef1f0(Desc00ea83b0 *desc) : desc18(desc)
    {
        desc->object38 = this;
    }

    virtual ~Object00cef1f0();
    virtual int isValid() const = 0; /* derived name */

    /* the description's link and this object's dropped together */
    void detach() /* derived name */
    {
        if (desc18) {
            desc18->object38 = 0;
            desc18 = 0;
        }
    }

    ListLink<Object00cef1f0> slot; /* +0x8 */
    Desc00ea83b0 *desc18;          /* +0x18 */
};

/* derived names: the class whose vtable is at 0x16be8d0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00ea83b0
 * and by FUN_00eb2710). Its complete destructor FUN_00eb2710: with a
 * material (its id at +0x20 not 0xffff, the invalid id), under the physics
 * record's lock, gives the material back to the library
 * (hknpMaterialLibrary::FUN_00077c70), then runs its base's destructor (the
 * base's vtable stored). FUN_00eb2870, slot 1, is the deleting one, slot 2
 * FUN_013cca30. The destructor is the class's key function, so
 * leaf_00eb2710.cpp emits the vtable. */
class Object016be8d0 : public Object00cef1f0 /* derived name */
{
  public:
    explicit Object016be8d0(Desc00ea83b0 *desc) : Object00cef1f0(desc), materialId(0xffff) {}

    virtual ~Object016be8d0();
    virtual int isValid() const;

    hknpMaterialId materialId; /* +0x20: 0xffff, the invalid id, when none */
};

#endif
