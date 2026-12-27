/* src/include/tlg_game_object016acb20.h: the class whose vtable is at 0x16acb20
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016ACB20_H
#define TLG_GAME_OBJECT016ACB20_H

#include "tlg_game_collection00214e10.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00774560.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16acb20
 * (config/vtables.derived.base.txt, stored by its constructor FUN_007658a0,
 * not written, and its destructor FUN_007659d0, leaf_00766e50.cpp), derived
 * from Object00774560: a Name at +0xfc, an Object00214e10 at +0x100, two
 * references at +0x3c0 and +0x3c8 and an int at +0x3d0 (the destructor
 * releases the members last first) */
class Object016acb20 : public Object00774560 /* derived name */
{
  public:
    Object016acb20(const Name &name); /* 0x7658a0, its row named after it (D15) */
    virtual ~Object016acb20();
    virtual void slot7(Start00774760 *pose);        /* FUN_007661e0 */
    virtual void slot9(const Start00774760 *start); /* FUN_00766c90 */
    virtual void slot14(Pose0077bac0 *pose);        /* FUN_00766e50 */
    virtual void slot19(Pose0077bac0 *pose);        /* FUN_00767650 */

  private:
    Name namefc;               /* +0xfc */
    Object00214e10 unknown100; /* +0x100: run by slot 14, reset by slot 9 */
    /* +0x3c0, +0x3c8: references slot 9 empties, the first to a scene node whose rotation in the
     * world slot 7 reads (0x766264, 0x76626b), the second to the body's
     * kind of state (its int at +0x60 given bit 0 first) */
    AtomicRef0045c470<Object016b85e0> unknown3c0;
    AtomicRef0045c470<State00774760> unknown3c8;
    int unknown3d0; /* +0x3d0: zero from slot 9 */
    u8 unknown3d4[0xc];
    /* +0x3e0, +0x3f0, +0x410: two points of the node and a direction there, turned by the node's
     * rotation in slot 7 (0x766228, 0x766298, 0x7662c8) */
    Float4A unknown3e0;
    Float4A unknown3f0;
    u8 unknown400[0x10];
    Float4A unknown410;
    /* +0x420 to +0x450: set by the constructor's body; the type
     * registration (before the creator's address is stored) names +0x420
     * "AverageWeight" and +0x424 "ValidDistance" (floats). The class is 0x450
     * bytes (`mov edi, 0x450` in the creator FUN_00765740). */
    float averageWeight; /* +0x420: 0.95 */
    float validDistance; /* +0x424: 1.5 */
    u8 unknown428[0x8];
    /* +0x430: (0, 1, 0, 0); the up of what the body is on, smoothed by slot 7 (0x7669ce to 0x766aeb) */
    Float4A unknown430;
    /* +0x440: (0, 0, 0, 1); the joint's point turned, moved by the pose's, from slot 7 (0x76691b) */
    Float4 unknown440;
};

#endif
