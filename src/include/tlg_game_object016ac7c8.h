/* src/include/tlg_game_object016ac7c8.h: the class whose vtable is at 0x16ac7c8
 * (game region; docs/TARGETS.md). The field names in quotes are the
 * registration's strings; every other name here is derived. */
#ifndef TLG_GAME_OBJECT016AC7C8_H
#define TLG_GAME_OBJECT016AC7C8_H

#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_collection00214e10.h"
#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object0136a700.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016bdb18.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_table00205f60.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the class whose vtable is at 0x16ac7c8
 * (config/vtables.derived.base.txt, stored by FUN_00704230 FUN_00712f40),
 * the class of the type D_5814e08 points to: FUN_006e1f00 registers it
 * (FUN_00cbb0e0 at 0x70407e: the name "CustomProxyExt", the parent
 * "CharacterProxyExt", the size 0xade0, the creator FUN_006e1da0, which
 * allocates 0xade0 bytes for it). Slot 7, 0x719ab0, runs PhysicsExt's slot
 * 7, 0xcebe40, first, then names the object at +0xbf8 after itself and its
 * node (leaf_00719ab0.cpp). Its constructor 0x704230 stores this
 * vtable at +0x0 (0x70434a); the 0x16b4ac0 it also stores (0x70f9af) is
 * another object's, one it allocates. Its constructor and its destructor
 * (slot 0, 23,170 bytes) are not written; of its fields only the ones slots
 * 7 and 10 read are traced. */
class Object016ac7c8 : public CharacterProxyExt /* derived name */
{
  public:
    Object016ac7c8(const Name &name); /* 0x704230, its row named after it (D15) */
    virtual ~Object016ac7c8();

    /* slot 7 (FUN_00719ab0): named as the base's slot is */
    virtual void FUN_001af750();

    /* the character's step (func_007253f0.cpp): its word stands at 0x16ac860 in the class's
     * vtable, behind FUN_00719c40's and FUN_0071f220's; the slots between are not declared yet,
     * so it is a plain member here */
    void FUN_007204d0(float elapsed); /* derived name */

    unsigned FUN_00724a90(Array05943280<Object016b9108 *> &objects) const;

    /* the object at +0xb38, by value (slot 10 reads it before the array
     * grows) */
    Object016b9108 *object() const /* derived name */
    {
        return unknownb38;
    }

    /* the node held at +0xbf8, null when none is (leaf_00719ab0.cpp, the
     * class's own unit) */
    Object016b85e0 *entity() const; /* derived name */

    /* the character's dynamics whose type has a name, null for none
     * (leaf_00724ca0.cpp) */
    Object00774560 *FUN_00724ca0(const char *name); /* derived name */

    /* to 0x6b0: two arrays last, the one at +0x680 of the character's 26
     * dynamics ("DynamicsCharacter" and the classes registered under it),
     * made by the constructor (0x710561 on) */
    u8 unknowne4[0x5cc];
    /* +0x6b0: the same dynamics by the names of their types: filled in line
     * by the constructor (0x711c04 to 0x712410) */
    Table00205f60<AtomicRef0045c470<Object00774560>, 128> dynamics;
    /* +0xad0: taken around FUN_00725050 by the script function
     * FUN_007d6590 (`lock cmpxchg [rcx+0xad0]` at 0x7d67f2) and around
     * FUN_007251f0 by FUN_007d6b30 (0x7d6ddf) */
    Lock059458a4 lockad0;
    u8 unknownad4[0xc];
    int unknownae0; /* +0xae0: bit 2 puts the object at +0x14d0 back (0x7208b1) */
    u8 unknownae4[0x54];
    Object016b9108 *unknownb38; /* +0xb38: what slot 10 hands out; not traced */
    Object016bdb18
        *unknownb40; /* +0xb40: emptied by FUN_01367fa0 when no step is made (0x720640) */
    u8 unknownb48[0x48];
    Quaternion rotDelta; /* +0xb90: "rotDelta", its flag 0x20 */
    Float4A posDelta;    /* +0xba0: "posDelta" */
    u8 unknownbb0[0x48];
    Ref00503fb0<Object016b85e0> Entity; /* +0xbf8: "Entity": the node slot 7 names */
    void *unknownc00;                   /* +0xc00: "RigidBodyExt"; tested by slot 7 */
    u8 unknownc08[0x8c8];
    /* +0x14d0: put back by FUN_00214e10 (0x7208f3), then stepped by FUN_00216780 while its int
     * at +0x8 is set (0x7208f8 to 0x72090e) */
    Object00214e10 unknown14d0;
    u8 unknown1790[0x890];
    /* +0x2020: built by the constructor (0x7052a5); FUN_010532f0 reads its wall's marks and
     * distances to the left and to the right (0x1059977 to 0x10599b8) */
    Object0136a700 sensors; /* derived name */
    u8 unknown2588[0x5ab0 - 0x2020 - sizeof(Object0136a700)];
    int unknown5ab0; /* +0x5ab0: 1 once the three below are set (FUN_007251f0) */
    u8 unknown5ab4[0x4];
    /* +0x5ab8, +0x5ac0, +0x5ac8: a pair of nodes and a name FUN_007251f0
     * sets for the script function FUN_007d6b30 */
    AtomicRef0045c470<Object016b9108> unknown5ab8;
    AtomicRef0045c470<Object016b9108> unknown5ac0;
    Name unknown5ac8;
    u8 unknown5acc[0x74];
    int pairSet; /* +0x5b40: 1 once the pair is set (FUN_00725050) */
    u8 unknown5b44[0x4];
    /* +0x5b48, +0x5b50: the pair of nodes FUN_00725050 sets; each node's
     * class is one over the reference's (`cmp rsi, rbx` at 0x725094, the
     * argument first) */
    AtomicRef0045c470<Object016b9108> first;  /* +0x5b48 */
    AtomicRef0045c470<Object016b9108> second; /* +0x5b50 */
    u8 unknown5b58[0x5288];                   /* to 0xade0 */
};

static_assert(offsetof(Object016ac7c8, dynamics) == 0x6b0 &&
                  offsetof(Object016ac7c8, lockad0) == 0xad0 &&
                  offsetof(Object016ac7c8, unknownb38) == 0xb38 &&
                  offsetof(Object016ac7c8, unknownb40) == 0xb40 &&
                  offsetof(Object016ac7c8, rotDelta) == 0xb90 &&
                  offsetof(Object016ac7c8, Entity) == 0xbf8 &&
                  offsetof(Object016ac7c8, unknown14d0) == 0x14d0 &&
                  offsetof(Object016ac7c8, sensors) == 0x2020 &&
                  offsetof(Object016ac7c8, unknown5ab0) == 0x5ab0 &&
                  offsetof(Object016ac7c8, second) == 0x5b50 && sizeof(Object016ac7c8) == 0xade0,
              "Object016ac7c8");

#endif
