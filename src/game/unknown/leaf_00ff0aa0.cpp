/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"
#include "tlg_simd.h"

Object016b85e0 *FUN_01003640(Object016b85e0 *node);             /* derived name */
Float4A *FUN_0135b050(const Float4A *rotation, Float4A *point); /* derived name */

/* derived names: a position and a rotation, copied vector by vector (two
 * aligned 16-byte moves at 0xff0bdb) */
struct Frame00ff0b30 { /* derived name */

    Frame00ff0b30(const Frame00ff0b30 &o) : position(o.position), rotation(o.rotation) {}

    Vec4 position; /* +0x0 */
    Vec4 rotation; /* +0x10 */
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
// NONMATCHING: 9/114, 470 bytes against 442 (single unit, round 1489D): the base keeps the
// self, the entries and the index in rbx, r12 and r15d and reloads the stack guard's address
// after the calls; the build holds the guard's address in r15 and spills the three; the frame's
// position is promoted to a register here where the base subtracts it from its stack copy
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
    Float4A point;
    Frame00ff0b30 frame = self->owner->frame;
    FUN_01353470(reinterpret_cast<Float4 *>(&point), found->unknown140);
    point.x = found->unknown120.x + point.x * 0.1f - lane(frame.position, 0);
    point.y = found->unknown120.y + point.y * 0.1f - lane(frame.position, 1);
    point.z = found->unknown120.z + point.z * 0.1f - lane(frame.position, 2);
    point.w = found->unknown120.w;
    FUN_0135b050(reinterpret_cast<const Float4A *>(&frame.rotation), &point);
    entries[index].position = Float4(point.x, point.y, point.z, point.w);
    Owner00ff0b30 *owner = self->owner;
    if (owner->lookup) {
        if (void *answer = owner->lookup->find(node, owner->unknown1c, owner->unknown20))
            self->slot6(b, answer, index);
    }
    return result;
}
