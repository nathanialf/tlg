/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

Object016b85e0 *FUN_0126eb60(Object016b85e0 *node);              /* derived name */
Float4A *FUN_0135b050(const Rotation *rotation, Float4A *point); /* derived name */

/* derived names: a position and a rotation, copied whole (two aligned
 * 16-byte moves at 0x125d2ab); the position's lanes are read from the copy
 * (0x125d30e), the rotation handed on by its address */
struct Frame0125d200 { /* derived name */

    Frame0125d200(const Frame0125d200 &other)
    {
        position = other.position;
        rotation = other.rotation;
    }

    Float4A position;  /* +0x0 */
    Rotation rotation; /* +0x10 */
};

/* derived names: what the owner's lookup at +0x1e8 answers through its slot
 * 8: a pointer for a node and the owner's two ints at +0x1c and +0x20 */
class Lookup0125d200 /* derived name */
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
struct Owner0125d200 { /* derived name */
    u8 unknown0[0x1c];
    int unknown1c; /* +0x1c */
    int unknown20; /* +0x20 */
    u8 unknown24[0x1c4];
    Lookup0125d200 *lookup; /* +0x1e8 */
    u8 unknown1f0[0x10];
    Frame0125d200 frame; /* +0x200 */
};

/* derived names: an entry of the array FUN_0125d200 fills, 32 bytes */
struct Entry0125d200 { /* derived name */
    Float4 position;   /* +0x0 */
    u8 unknown10[0x10];
};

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
    Owner0125d200 *owner; /* +0x18 */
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
 * the node FUN_0126eb60 finds: its point at +0x120 moved 0.62 along the x
 * axis of its rotation at +0x140 (the constant at 0x14e9f34), taken relative
 * to the owner's frame (its w the point's), then the owner's lookup's answer
 * for the node handed to slot 6; -1 when FUN_0125c000 or the search finds
 * nothing. FUN_00ff0b30's body (leaf_00ff0aa0.cpp) over this unit's callees */
// NONMATCHING: 107/109, 442 bytes both (round 1834F, 1 compile): FUN_00ff0b30's two instructions, the
// second call's argument addresses made in the other order after the first call (base `lea rsi,
// [rbp-0x40]; lea rdi, [rbp-0x50]` at 0x125d2d9): the scheduler's tie of leaf_00ff0aa0.cpp's note
int FUN_0125d200(Object0125c000 *self, Entry0125d200 *entries, void *b, int index, void *d, void *e,
                 Object016b85e0 *node, void *g) /* derived name */
{
    if (index == 1 || !node)
        return -1;
    const int result = FUN_0125c000(self, entries, b, index, d, e, node, g);
    if (result == -1)
        return -1;
    Object016b85e0 *found = FUN_0126eb60(node);
    if (!found)
        return -1;
    Float4 &position = entries[index].position;
    Float4A point;
    Frame0125d200 frame = self->owner->frame;
    FUN_01353470(reinterpret_cast<Float4 *>(&point), found->unknown140);
    point.set(found->unknown120.x + point.x * 0.62f, found->unknown120.y + point.y * 0.62f,
              found->unknown120.z + point.z * 0.62f, found->unknown120.w);
    point.x -= frame.position.x;
    point.y -= frame.position.y;
    point.z -= frame.position.z;
    FUN_0135b050(&frame.rotation, &point);
    position = Float4(point.x, point.y, point.z, point.w);
    Owner0125d200 *owner = self->owner;
    if (owner->lookup) {
        if (void *answer = owner->lookup->find(node, owner->unknown1c, owner->unknown20))
            self->slot6(b, answer, index);
    }
    return result;
}
