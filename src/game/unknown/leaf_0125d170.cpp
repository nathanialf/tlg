/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_aimslot00fef530.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_frame.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

Object016b85e0 *FUN_0126eb60(Object016b85e0 *node); /* derived name */

/* derived names: the record FUN_0125c000 works on: slot 3 of the vtable at
 * 0x16c26e0 (FUN_0125d170) and slot 3 of the one at 0x16c2730
 * (FUN_0125d200) pass it on */
class Object0125c000 /* derived name */
{
  public:
    virtual void slot0();                                /* derived name; not traced */
    virtual void slot1();                                /* derived name; not traced */
    virtual void slot2();                                /* derived name; not traced */
    virtual void slot3();                                /* derived name; not traced */
    virtual void slot4();                                /* derived name; not traced */
    virtual void slot5();                                /* derived name; not traced */
    virtual void slot6(void *b, void *found, int index); /* derived name */

    u8 unknown8[0x10];
    Reference01260be0 *owner; /* +0x18: what the slots measure against */
};

/* derived names: FUN_0125c000 takes seven arguments after the record:
 * 64-bit values in rsi, rdx, r8 and r9, an int in ecx and two on the stack
 * (FUN_0125d200 passes two, `mov [rsp+8], rax; mov [rsp], rdx` at
 * 0x125d255), the first tested for null; an index or -1 back
 * (`cmp eax, -1` at 0x125d266). Their types are not traced; FUN_00fef930
 * has the same size and shape. */
int FUN_0125c000(Object0125c000 *self, void *a, void *b, int c, void *d, void *e, void *f,
                 void *g); /* derived name */

/* derived names: a virtual method that passes its arguments on to
 * FUN_0125c000 as a tail call; slot 3 of the vtable at 0x16c26e0 (stored by
 * FUN_0126a510) */
int FUN_0125d170(Object0125c000 *self, void *a, void *b, int c, void *d, void *e, void *f,
                 void *g) /* derived name */
{
    return FUN_0125c000(self, a, b, c, d, e, f, g);
}

/* derived names: slot 3 of the vtable at 0x16c2730: FUN_0125c000's answer,
 * and for an index other than 1 and a node, the entry's position set from
 * the node FUN_0126eb60 finds: its point at +0x120 moved a tenth (0x14e1f34)
 * along the x axis of its rotation at +0x140, taken into the reference's
 * frame, then what the reference is asked for the node handed to slot 6; -1
 * when FUN_0125c000 or the search finds nothing. FUN_00ff0b30's body
 * (leaf_00ff0aa0.cpp) over this unit's callees */
int FUN_0125d200(Object0125c000 *self, JointPose00fef530 *entries, void *b, int index, void *d,
                 void *e, Object016b85e0 *node, void *g) /* derived name */
{
    if (index == 1 || !node)
        return -1;
    const int result = FUN_0125c000(self, entries, b, index, d, e, node, g);
    if (result == -1)
        return -1;
    Object016b85e0 *found = FUN_0126eb60(node);
    if (!found)
        return -1;
    Float4A &position = entries[index].position;
    const Frame016c1128 frame(self->owner->position, self->owner->rotation);
    const AxisValue01353470 along = axisX(found->unknown140.xyzw);
    const AxisValue01353470 place = pointInto(
        frame, Float4A(found->unknown120.x + along.x * 0.1f, found->unknown120.y + along.y * 0.1f,
                       found->unknown120.z + along.z * 0.1f, found->unknown120.w));
    position.set(place.x, place.y, place.z, place.w);
    const Reference01260be0 *owner = self->owner;
    if (owner->asked1e8) {
        if (void *answer = owner->asked1e8->slot8(node, owner->unknown1c, owner->unknown20))
            self->slot6(b, answer, index);
    }
    return result;
}
