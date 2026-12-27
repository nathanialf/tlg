/* src/include/tlg_game_object016adac0.h: the class whose vtable is at 0x16adac0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016ADAC0_H
#define TLG_GAME_OBJECT016ADAC0_H

#include "tlg_game_collection00214e10.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00774560.h"

/* derived names: the class whose vtable is at 0x16adac0
 * (config/vtables.derived.base.txt, stored by FUN_0079dac0 FUN_0079dbc0), 0x420 bytes
 * (`mov edi, 0x420` before operator new in its creator FUN_0079d960),
 * derived from Object00774560 (its constructor 0x79dac0 first calls 0x774370, that
 * class's constructor). Its constructor is not written; the fields are the ones its destructor
 * releases (leaf_0079ec40.cpp). */
class Object016adac0 : public Object00774560 /* derived name */
{
  public:
    Object016adac0(const Name &name); /* 0x79dac0, its row named after it (D15) */
    virtual ~Object016adac0();
    virtual void slot7(Start00774760 *pose);        /* FUN_0079e430 */
    virtual void slot9(const Start00774760 *start); /* FUN_0079ec40 */
    virtual void slot19(Pose0077bac0 *pose);        /* FUN_0079f570 */

  private:
    Name namefc;               /* +0xfc */
    Object00214e10 unknown100; /* +0x100 */
    /* +0x3c0: a scene node, its rotation in the world read by slot 7 (0x79e4c6, 0x79e4cd) */
    AtomicRef0045c470<Object016b85e0> unknown3c0;
    /* +0x3c8: the body held: its node at +0x28 and its "centerOfMass" at +0x80 read by slot 19
     * (0x79f626, 0x79f84f), its "targetFilter" at +0x60 set by slot 9 */
    AtomicRef0045c470<RigidBodyExt> unknown3c8;
    AtomicRef0045c470<Object016b9108> unknown3d0;
    int unknown3d8; /* +0x3d8: zero from slot 9 */
    u8 unknown3dc[0x24];
    Float4A unknown400;  /* +0x400: a direction slot 7 turns by the node's rotation (0x79e475) */
    u8 unknown410[0x10]; /* to the 0x420 bytes the creator FUN_0079d960 allocates */
};

#endif
