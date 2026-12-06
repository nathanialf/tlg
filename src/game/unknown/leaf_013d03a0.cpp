/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: returns whether the int at +0x24 is above 1, as an int (setg,
 * then movzx to eax; FUN_00f7d610 calls it directly at 0xf7ddfb and tests eax);
 * slot 3 of the vtables at 0x16d39a8 (stored by FUN_00f4de30), 0x16d3d00
 * (stored by FUN_00f7c020 FUN_00f7d610) and 0x16d69c8 (stored by
 * FUN_01210dc0). Slot 2 (FUN_013d03b0) increments that int on one outcome and
 * sets it to 2 on another: a state or attempt count, signed by the compare.
 * Class and method unknown. */
class Source013d03b0 /* derived name: the object at +0x10 */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(); /* derived name; not traced */
    virtual void slot3(); /* derived name; not traced */
    virtual void slot4(); /* derived name; not traced */
    virtual void slot5(); /* derived name; not traced */
    virtual void slot6(); /* derived name; not traced */
    virtual void slot7(); /* derived name; not traced */
    /* derived name: asked with the current value and the flag, gives a next
     * value and a second word through the pointers */
    virtual int slot8(int value, int flag, int *next, int *nextFlag);
};

struct Object013d03a0 { /* derived name */
    u8 unknown0[0x8];
    int value; /* +0x8 */
    u8 unknownc[4];
    Source013d03b0 *source; /* +0x10 */
    int target;             /* +0x18 */
    unsigned limit;         /* +0x1c */
    unsigned misses;        /* +0x20 */
    int unknown24;          /* incremented and set to 2 by FUN_013d03b0 */
    int flag;               /* +0x28 */
};

int FUN_013d03a0(const Object013d03a0 *self) /* derived name */
{
    return self->unknown24 > 1;
}

/* derived names: slot 2: asks the source for the next value; when it gives
 * none or the target, the count at +0x24 is raised and the value set to the
 * target; otherwise the value is taken, and once the misses pass the limit
 * the count is set to 2. */
// NONMATCHING: size and every instruction equal but the block order: the base lays the raise arm (+0x24 raised)
// after the tests as their fall-through and the miss arm last (`je; ...; jne` to it), the build the miss arm first.
// The miss arm as the `if`'s then-arm (`found && target != next`) compiles to the same blocks (round 1192S).
void FUN_013d03b0(Object013d03a0 *self) /* derived name */
{
    int nextFlag;
    int next;
    const int found = self->source->slot8(self->value, self->flag, &next, &nextFlag);
    const int target = self->target;
    if (!found || target == next) {
        ++self->unknown24;
        self->value = target;
        self->flag = 1;
        self->misses = 0;
    } else {
        if (self->misses++ >= self->limit)
            self->unknown24 = 2;
        self->value = next;
        self->flag = nextFlag == 0;
    }
}
