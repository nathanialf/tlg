/* src/include/tlg_game_object016c79e0.h: the class whose vtable is at
 * 0x16c79e0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C79E0_H
#define TLG_GAME_OBJECT016C79E0_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the objects the class below holds at +0x258, +0x260 and
 * +0x268 (typed in leaf_009250f0.cpp, where Object016b0d90 uses them) */
class Member009250f0; /* derived name */
class Source00925490; /* derived name */
struct Made00925490;  /* derived name */

/* derived name: the class of the objects the array at +0x240 holds
 * references to (released through the root's slot 2); not traced */
class Held016c79e0_240; /* derived name */

/* derived names: the class whose vtable is at 0x16c79e0
 * (config/vtables.derived.base.txt, stored by the constructor FUN_00924230
 * and the destructor FUN_0092a190), a scene node: Object016b0d90 derives
 * from it (its destructor FUN_0137c320 ends in a call of this one). Slots 8
 * and 9 are its own (FUN_0092ac30, FUN_0092ac50: the node handed to the
 * registry at +0xa8 of the object at 0x57c9390). The fields are typed from
 * the destructor (leaf_0092a190.cpp, the class's key function): the node
 * taken out of that registry's list of its name, then the members
 * released, last first, and Object016b85e0's destructor (`jmp 0xc55550`).
 * FUN_0092ac10, slot 1, is the deleting destructor. */
class Object016c79e0 : public Object016b85e0 /* derived name */
{
  public:
    virtual ~Object016c79e0();
    virtual void slot8(); /* derived name; FUN_0092ac30 */
    virtual void slot9(); /* derived name; FUN_0092ac50 */

  protected:
    int unknown238; /* +0x238: 10004 for a node whose components are kept (FUN_00925490) */
    u8 unknown23c[0x4];
    Array05943280<AtomicRef0045c470<Held016c79e0_240>> references240; /* +0x240 */
    AtomicRef0045c470<Member009250f0> unknown258;                     /* +0x258 */
    AtomicRef0045c470<Source00925490> source260;                      /* +0x260 */
    AtomicRef0045c470<Made00925490> made268;                          /* +0x268 */
    Name name270;      /* +0x270: the key of the registry's list the node is in */
    unsigned flags274; /* +0x274 */
    unsigned flags278; /* +0x278: bit 0 tested by FUN_0092ac70 */
    u8 unknown27c[0x4];
    int unknown280; /* +0x280: bit 0 tested by slot 20 */
    int unknown284; /* +0x284: cleared first by the destructor */
    int unknown288; /* +0x288 */
    u8 unknown28c[0x4];
    AtomicRef0045c470<Object016b9108> reference290; /* +0x290 */
    Object0134f620 references298;                   /* +0x298 */
    Object0134f620 references2b0;                   /* +0x2b0 */
    u8 unknown2c8[0x8];
    AtomicRef0045c470<Object016b9108> reference2d0; /* +0x2d0 */
    AtomicRef0045c470<Object016b9108> reference2d8; /* +0x2d8 */
    AtomicRef0045c470<Object016b9108> reference2e0; /* +0x2e0 */
    AtomicRef0045c470<Object016b9108> reference2e8; /* +0x2e8 */
    AtomicRef0045c470<Object016b9108> reference2f0; /* +0x2f0 */
    AtomicRef0045c470<Object016b9108> reference2f8; /* +0x2f8 */
    AtomicRef0045c470<Object016b9108> reference300; /* +0x300 */
    AtomicRef0045c470<Object016b9108> reference308; /* +0x308 */
    AtomicRef0045c470<Object016b9108> reference310; /* +0x310 */
    Object0134f620 references318;                   /* +0x318 */
    u8 unknown330[0x4];
    int unknown334;                                 /* +0x334: tested by FUN_0092ac70 */
    AtomicRef0045c470<Object016b9108> reference338; /* +0x338 */
    u8 unknown340[0x154];
    int unknown494; /* +0x494: 1 once slot 27 has run */
    u8 unknown498[0x4];
    Name name49c; /* +0x49c */
    Name name4a0; /* +0x4a0 */
};

#endif
