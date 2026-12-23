/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_aimslot00fef530.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_frame.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

Object016b85e0 *FUN_01003640(Object016b85e0 *node); /* derived name */

/* derived names: the record FUN_00fef930 works on: slot 3 of the vtable at
 * 0x16c0538 (FUN_00ff0aa0) and slot 3 of the one at 0x16c0588
 * (FUN_00ff0b30) pass it on */
class Object00fef930 /* derived name */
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

/* derived names: FUN_00fef930 takes seven arguments after the record:
 * 64-bit values in rsi, rdx, r8 and r9, an int in ecx and two on the stack
 * (it reads +0x10 and +0x18 of its frame; FUN_00ff0b30 passes two), the
 * first tested for null; an index or -1 back. Their types are not traced. */
int FUN_00fef930(Object00fef930 *self, void *a, void *b, int c, void *d, void *e, void *f,
                 void *g); /* derived name */

/* derived names: a virtual method that passes its arguments on to
 * FUN_00fef930 as a tail call; slot 3 of the vtable at 0x16c0538 (stored by
 * FUN_00ffe8c0) */
int FUN_00ff0aa0(Object00fef930 *self, void *a, void *b, int c, void *d, void *e, void *f,
                 void *g) /* derived name */
{
    return FUN_00fef930(self, a, b, c, d, e, f, g);
}

/* derived names: slot 3 of the vtable at 0x16c0588: FUN_00fef930's answer,
 * and for an index other than 1 and a node, the entry's position set from
 * the node FUN_01003640 finds: its point at +0x120 moved a tenth along the
 * x axis of its rotation at +0x140, taken relative to the owner's frame
 * (its w the point's), then the owner's lookup's answer for the node
 * handed to slot 6; -1 when FUN_00fef930 or the search finds nothing */
int FUN_00ff0b30(Object00fef930 *self, JointPose00fef530 *entries, void *b, int index, void *d,
                 void *e, Object016b85e0 *node, void *g) /* derived name */
{
    if (index == 1 || !node)
        return -1;
    const int result = FUN_00fef930(self, entries, b, index, d, e, node, g);
    if (result == -1)
        return -1;
    Object016b85e0 *found = FUN_01003640(node);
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
