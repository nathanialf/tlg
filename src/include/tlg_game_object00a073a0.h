/* src/include/tlg_game_object00a073a0.h: the holder whose complete
 * destructor is 0xa073a0 and the class its first array references (moved
 * from leaf_00a073a0.cpp and leaf_00a07710.cpp; game region,
 * docs/TARGETS.md). derived names throughout. */
#ifndef TLG_GAME_OBJECT00A073A0_H
#define TLG_GAME_OBJECT00A073A0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* the class both arrays of the holder reference (FUN_0133fcb0 moves the
 * references of the one at +0x28 into the one at +0x10, then empties the
 * first: the layer's push over this class, FUN_00a07850, and its clear(),
 * FUN_00a07710): a component (its node at +0x28, `mov r12, [r15+0x28]` at
 * 0x134005b, and its +0x30 tested at 0x133fec8) that FUN_00a07550 hands
 * the holder (its one caller FUN_00b47aa0 hands its own `this`, slot 7 of
 * the vtable at 0x16b61b0). The rest not traced. */
class Value00a07710 : public Object01343880 /* derived name */
{
  public:
    int unknown34; /* +0x34: the node's vectors are taken while it is set */
    u8 unknown38[0x8];
    Float4A unknown40; /* +0x40: the node's +0x140 (0x1340075) */
    Float4A unknown50; /* +0x50: the node's +0x120 */
    int unknown60;     /* +0x60: 1 when they were taken, else 0 */
};

/* the complete destructor of a class whose vtable is at 0x16b1ba0
 * (config/vtables.derived.base.txt; stored by FUN_001bd010 FUN_00a073a0
 * FUN_00a07510), slot 0 of it: it stores the vtable, calls the class's
 * FUN_00a073e0 on the object, then runs the destructors of its members in
 * reverse order, 0x134f620 on the one at +0x28 and on the one at +0x10.
 * FUN_00a07510, slot 1, is the deleting one. The destructor is the class's
 * key function, so leaf_00a073a0.cpp emits the vtable. */
class Object00a073a0 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual ~Object00a073a0();
    void FUN_00a073e0(); /* derived name */

    /* the components, under the lock at +0x24, and those added since the
     * last pass (FUN_00a07550), under the lock at +0x3c */
    RefArray0134f620<Value00a07710> unknown10; /* +0x10 */
    RefArray0134f620<Value00a07710> unknown28; /* +0x28 */
};

#endif
