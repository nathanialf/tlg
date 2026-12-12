/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"

/* derived names: the object FUN_00367980 steps (Object003672f0's +0x38) as
 * this function reads it: two counted references at +0x128 and +0x130 */
struct Stepped003672f0 { /* derived name */
    u8 unknown0[0x128];
    AtomicRef0045c470<Object016b9108> first;  /* +0x128 */
    AtomicRef0045c470<Object016b9108> second; /* +0x130 */
};

/* derived names: the component of the type at 0x581b040 as this function
 * reads it: four counted references from +0x58 */
struct Source003672f0 { /* derived name */
    u8 unknown0[0x58];
    AtomicRef0045c470<Object016b9108> first;  /* +0x58 */
    AtomicRef0045c470<Object016b9108> second; /* +0x60 */
    AtomicRef0045c470<Object016b9108> third;  /* +0x68 */
    AtomicRef0045c470<Object016b9108> fourth; /* +0x70 */
};

/* derived names: Object016a8b00 (tlg_game_object016a8b00.h) as FUN_003672f0
 * reads it: the node at +0x28, the stepped object at +0x38, two counted
 * references at +0x78 and +0x80, the word set when it is done at +0x88 and
 * the count of attempts at +0x8c */
struct Object003672f0 { /* derived name */
    u8 unknown0[0x28];
    Object016b85e0 *node; /* +0x28 */
    int unknown30;        /* +0x30 */
    u8 unknown34[0x4];
    Stepped003672f0 *held38; /* +0x38 */
    u8 unknown40[0x38];
    AtomicRef0045c470<Object016b9108> third;  /* +0x78 */
    AtomicRef0045c470<Object016b9108> fourth; /* +0x80 */
    int done;                                 /* +0x88 */
    unsigned attempts;                        /* +0x8c */
};

extern const Type00503fb0 *D_5948b00; /* derived name: the child's type */
extern const Type00503fb0 *D_581b040; /* derived name: the component's type */

/* derived name: slot 7's body (FUN_003672e0 passes on to it): the first child
 * of the node of the type at 0x5948b00 that has a component of the type at
 * 0x581b040 hands its four references to the empty ones of the stepped
 * object and of this one, once the four are all set (or the object is done);
 * after 32 attempts that find nothing it is done anyway. Nonzero when done. */
// NONMATCHING: 1178 bytes for 1205, in a probe with func_00503fb0.cpp's isKindOf: the four exchanges
// take operator='s folded form as the base does (round 945B); the base holds the second source
// reference's address in rbx from both ways into the copies (`lea rbx, [r12+0x60]` before the merge
// at 0x367447: a phi of two addresses, the block of the done test threaded), so the source pointer
// and the loop index swap r12 and r13 and the first release spills its count's address
int FUN_003672f0(Object003672f0 *self) /* derived name */
{
    if (self->done == 1)
        return 1;
    if (!self->node || !self->held38)
        return 0;
    Component00503fb0 *found = 0;
    for (unsigned i = 0; i < self->node->children.size(); ++i) {
        Object016b85e0 *child = self->node->childAt(i);
        if (child && child->isKindOf(D_5948b00)) {
            found = child->component(D_581b040);
            if (found)
                break;
        }
    }
    if (found) {
        Source003672f0 *source = (Source003672f0 *)found;
        if (source->first.get() && source->second.get() && source->third.get() &&
            source->fourth.get())
            self->done = 1;
        if (self->done == 1) {
            Stepped003672f0 *held = self->held38;
            if (!held->first.get())
                held->first = source->first;
            if (!held->second.get())
                held->second = source->second;
            if (!self->third.get())
                self->third = source->third;
            if (!self->fourth.get())
                self->fourth = source->fourth;
        }
    }
    if (self->done == 0) {
        if (++self->attempts >= 32)
            self->done = 1;
    }
    return self->done;
}
