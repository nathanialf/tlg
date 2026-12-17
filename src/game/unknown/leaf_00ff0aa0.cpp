/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

Object016b85e0 *FUN_01003640(Object016b85e0 *node);              /* derived name */
Float4A *FUN_0135b050(const Rotation *rotation, Float4A *point); /* derived name */

/* derived names: a position and a rotation, copied whole (two aligned
 * 16-byte moves at 0xff0bdb); the position's lanes are read from the copy
 * (0xff0c22), the rotation handed on by its address */
struct Frame00ff0b30 { /* derived name */

    Frame00ff0b30(const Frame00ff0b30 &other)
    {
        position = other.position;
        rotation = other.rotation;
    }

    Float4A position;  /* +0x0 */
    Rotation rotation; /* +0x10 */
};

/* derived names: what the owner's lookup at +0x1e8 answers through its slot
 * 8: a pointer for a node and the owner's two ints at +0x1c and +0x20 */
class Lookup00ff0b30 /* derived name */
{
  public:
    virtual void slot0();                         /* derived name; not traced */
    virtual void slot1();                         /* derived name; not traced */
    virtual void slot2();                         /* derived name; not traced */
    virtual void slot3();                         /* derived name; not traced */
    virtual void slot4();                         /* derived name; not traced */
    virtual void slot5();                         /* derived name; not traced */
    virtual void slot6();                         /* derived name; not traced */
    virtual void slot7();                         /* derived name; not traced */
    virtual void *find(void *node, int a, int b); /* derived name */
};

/* derived names: the object the record below points to at +0x18 */
struct Owner00ff0b30 { /* derived name */
    u8 unknown0[0x1c];
    int unknown1c; /* +0x1c */
    int unknown20; /* +0x20 */
    u8 unknown24[0x1c4];
    Lookup00ff0b30 *lookup; /* +0x1e8 */
    u8 unknown1f0[0x10];
    Frame00ff0b30 frame; /* +0x200 */
};

/* derived names: an entry of the array FUN_00ff0b30 fills, 32 bytes */
struct Entry00ff0b30 { /* derived name */
    Float4 position;   /* +0x0 */
    u8 unknown10[0x10];
};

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
    Owner00ff0b30 *owner; /* +0x18 */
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
// NONMATCHING: 107/109, 442 bytes both since the compiler of round 1691E (remat-01), no edit: the allocation
// below is the base's now. Left: two instructions, the second call's argument addresses made in the other
// order after the first call (base `lea rsi, [rbp-0x40]; lea rdi, [rbp-0x50]` at 0xff0c09). Both are
// rematerialised at the argument copies before FUN_0135b050 (rdi then rsi, e1691/pa_leaf_00ff0aa0.txt) and
// lifted by the scheduler after allocation: its tie (the class of leaf_005817c0.cpp's note), not source order.
// Before that compiler: 10/111, 444 bytes against 442 (single unit; round 1681E, 5 compiles; 9/114 at 470 before).
// The body from the search to the entry's copy is the base's in kind and order: the frame's copy
// (two 16-byte moves, its position's lanes read from the copy), the entry's position taken by
// reference before the frame (the index widened and scaled ahead of the calls, 0xff0bc8), the
// point made in two steps (the sums with the fourth word, then the frame's position taken off:
// the fourth word's store stands before the differences). Left, allocation only: the base keeps
// self, the entries, the index in rbx, r12, r15d over every call, reads the node from its
// argument slot each time and loads the stack guard's address again after the calls; the build
// gives the guard's address and the node registers (r15, r12) over FUN_00fef930 and spills self,
// the entries and then the index. Excluded: the position as Float4Data (an unaligned move and the
// rotation word by word, 458 bytes); the entry by reference instead of its position (the scaling
// stays at the stores). 0x125d200 holds a copy of these bytes (over FUN_0125c000 and
// FUN_0126eb60) and waits on this.
int FUN_00ff0b30(Object00fef930 *self, Entry00ff0b30 *entries, void *b, int index, void *d, void *e,
                 Object016b85e0 *node, void *g) /* derived name */
{
    if (index == 1 || !node)
        return -1;
    const int result = FUN_00fef930(self, entries, b, index, d, e, node, g);
    if (result == -1)
        return -1;
    Object016b85e0 *found = FUN_01003640(node);
    if (!found)
        return -1;
    Float4 &position = entries[index].position;
    Float4A point;
    Frame00ff0b30 frame = self->owner->frame;
    FUN_01353470(reinterpret_cast<Float4 *>(&point), found->unknown140);
    point.set(found->unknown120.x + point.x * 0.1f, found->unknown120.y + point.y * 0.1f,
              found->unknown120.z + point.z * 0.1f, found->unknown120.w);
    point.x -= frame.position.x;
    point.y -= frame.position.y;
    point.z -= frame.position.z;
    FUN_0135b050(&frame.rotation, &point);
    position = Float4(point.x, point.y, point.z, point.w);
    Owner00ff0b30 *owner = self->owner;
    if (owner->lookup) {
        if (void *answer = owner->lookup->find(node, owner->unknown1c, owner->unknown20))
            self->slot6(b, answer, index);
    }
    return result;
}
