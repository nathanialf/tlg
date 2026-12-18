/* src/include/tlg_game_object016b85e0.h: the class whose vtable is at
 * 0x16b85e0, a base of many game classes (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B85E0_H
#define TLG_GAME_OBJECT016B85E0_H

#include <stddef.h>

#include "tlg_math.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b85e0
 * (config/vtables.derived.base.txt, stored by its constructor 0xc55320 and
 * its complete destructor 0xc55550; both rows named for it, D15), derived
 * from the root class Object016b9108: the constructor first runs the root's
 * (`call 0xcb6310` with the name it was given), the destructor ends in the
 * root's body (the names at +0x10 and +0xc dropped), and slot 2 of the
 * vtable is the root's release 0xcb66f0. Its own fields begin at +0x24, in
 * the root's tail padding, and end at +0x238 (the constructor's last store,
 * a quadword at +0x230). It is the scene node (round 434A): the
 * constructor lays out the members below (the lock at +0x30 the destructor
 * takes as a writer, `lock cmpxchg [rbx+0x30], 0x10000` at 0xc555ba; the
 * children's array at +0x40 and the components' at +0x58, each with its
 * count after it and its allocator's id after that, read from the thread at
 * 0xc55386 and 0xc553b4; the 16-byte rows from +0x70, stored with `vmovaps`,
 * which align the class; the empty Name at +0x210 and the index -1 at
 * +0x218, the vector (0, 0, -1, 1) at 0xc55484). The classes derived from it tail-call
 * the destructor from their own (leaf_0080b1e0.cpp and the files that
 * include this header). The destructor is not written, so nothing here
 * emits the vtable. The executable registers it as "Entity" (type record
 * 0x5939080, 0x240 bytes: its assetName Name at +0x210, entityFlags at
 * +0x24, the parent reference at +0x38, the arrays of children at +0x40 and
 * of components ("EntityExt") at +0x58, the vectors from +0xf0, the
 * BoundingBoxCalculator reference at +0x230); the fields named here by it
 * are the registration's. The two arrays are the locked arrays of
 * tlg_game_array01343a80.h (0x18 bytes each): the constructor stores each
 * one's block and count and capacity zero, the calling thread's heap index
 * and the free lock (0xc55320). */
/* derived name: a row of the node's matrices, four floats as plain data
 * aligned 16, with no constructor: the constructor copies each row from a
 * constant (the identity's), and a copy from a constant initialiser is one
 * 16-byte load of a merged read-only constant (0x15573a0, 0x1557390,
 * 0x15573b0, 0x15573c0: `vmovaps` loads at 0xc553e8, 0xc5548c, 0xc5547c,
 * 0xc553f0, the same four in FUN_00c1e120), where four floats or a vector
 * constant would make the first a `vmovss` */
struct alignas(16) Row016b85e0 { /* derived name */
    float x;
    float y;
    float z;
    float w;
};

/* derived name: the world scale's vector, one in x, y and z and the shared
 * one (FLOAT_ONE) in w: the three floats stored with their neighbours (the
 * 32-byte store at +0x11c), the copy of FLOAT_ONE an integer store of its
 * own after them (`mov eax, 0x3f800000; vmovd` stored at +0x13c, 0xc55320) */
struct UnitScale016b85e0 : Float4A { /* derived name */

    UnitScale016b85e0()
    {
        x = 1.0f;
        y = 1.0f;
        z = 1.0f;
        w = FLOAT_ONE;
    }
};

class Object016b85e0 : public Object016b9108 /* derived name */
{
  public:
    Object016b85e0(const Name &name); /* 0xc55320, its row named after it (D15) */
    virtual ~Object016b85e0();
    /* slots 3 and 4 of 0x16b85e0: FUN_0134a390 and FUN_0134a3a0, in place
     * of the root's empty bodies; parameters not traced */
    virtual void slot3(); /* derived name; FUN_0134a390: the count at +0x22c taken */
    virtual void slot4(); /* derived name; FUN_0134a3a0: the count at +0x22c dropped */
    /* slots 5 to 9, the class's own (slots 8 and 9 the empty body at
     * 0x1af750); the parameters of 7 to 9 not traced. Slot 5 adds a child
     * (FUN_00c573b0: one with no parent at its +0x28, under this object's
     * lock at +0x30), slot 6 takes one out (FUN_00c575d0: only a child whose
     * parent is this object); the classes derived from it call both under
     * the world's write lock (FUN_00b44ec0, FUN_00b45280) */
    virtual void addChild(Object016b9108 *child);    /* derived name; FUN_00c573b0 */
    virtual void removeChild(Object016b9108 *child); /* derived name; FUN_00c575d0 */
    virtual void FUN_00c59010();                     /* slot 7 (D15) */
    virtual void slot8();                            /* derived name; 0x1af750 */
    virtual void slot9();                            /* derived name; 0x1af750 */

    /* the component at a signed index (`movsxd` at each use under an unsigned
     * counter: 0x9f54b0, 0x5065f0) */
    Object01343880 *componentAt(int index) const /* derived name */
    {
        return components.at(index);
    }

    /* the child at a signed index (`movsxd` under an unsigned counter at
     * 0x83c9c4), read without a reference of its own */
    Object016b85e0 *childAt(int index) const /* derived name */
    {
        return children.at(index);
    }

    /* the reader lock taken and given back through the node: the drop
     * forms the count's address from the node again (tlg_game_readlock.h) */
    void lockRead() /* derived name */
    {
        FUN_01331c10(&readers);
    }

    void unlockRead() /* derived name */
    {
        __sync_fetch_and_sub(&readers.count, 1);
    }

    /* the first component whose type is `type` or derives from it, the
     * caller holding lockRead */
    Object01343880 *componentLocked(const Type00503fb0 *type) /* derived name */
    {
        Object01343880 *found = 0;
        for (unsigned i = 0; i < components.size(); ++i) {
            if (::isKindOf(componentAt(i)->type, type)) {
                found = componentAt(i);
                break;
            }
        }
        return found;
    }

    /* the same under lockRead and unlockRead (0x61bf20, 0xff0ab0, 0x644f70:
     * the drop's address folded) */
    Object01343880 *component(const Type00503fb0 *type) /* derived name */
    {
        lockRead();
        Object01343880 *found = componentLocked(type);
        unlockRead();
        return found;
    }

    /* componentLocked and component over the walk in line (tlg_game_type.h's
     * isKindOfInLine): the form of the units whose own passes see the walk
     * (FUN_0048f5e0: the node's null test after the two searches is kept,
     * the walk's loop standing between it and the node's loads) */
    Object01343880 *componentLockedInLine(const Type00503fb0 *type) /* derived name */
    {
        Object01343880 *found = 0;
        for (unsigned i = 0; i < components.size(); ++i) {
            if (::isKindOfInLine(componentAt(i)->type, type)) {
                found = componentAt(i);
                break;
            }
        }
        return found;
    }

    Object01343880 *componentInLine(const Type00503fb0 *type) /* derived name */
    {
        lockRead();
        Object01343880 *found = componentLockedInLine(type);
        unlockRead();
        return found;
    }

    /* whether the node has a component whose type is `type` or derives from
     * it, the answer taken under lockRead and unlockRead: a caller that
     * branches on it gets the release copied into each way out of the
     * search, the found pointer tested after its own (SimplifyCFG's
     * FoldCondBranchOnPHI on the answer's phi; 0xc1efc0, 0xcefda0) */
    bool hasComponent(const Type00503fb0 *type) /* derived name */
    {
        lockRead();
        bool has = componentLocked(type) != 0;
        unlockRead();
        return has;
    }

    /* the first component from `next` on whose type is `type` or derives
     * from it; `next` is left after it. The count is taken and dropped
     * here by hand, through one address (the script functions and the
     * marker events: 0x46a860, 0xad11a0, `lock dec dword ptr [r14]`) */
    Object01343880 *findComponent(const Type00503fb0 *type, unsigned &next) /* derived name */
    {
        FUN_01331c10(&readers);
        Object01343880 *found = 0;
        for (unsigned i = next; i < components.size(); ++i) {
            if (::isKindOf(componentAt(i)->type, type)) {
                found = componentAt(i);
                next = i + 1;
                break;
            }
        }
        __sync_fetch_and_sub(&readers.count, 1);
        return found;
    }

    /* the same search under lockRead and unlockRead: the drop forms the
     * count's address from the node again, so the first drop of a scan
     * folds it (`lock dec dword ptr [r14+0x30]`) and a later one shares the
     * register the address was kept in (0x503785, 0x503805) */
    Object01343880 *nextComponent(const Type00503fb0 *type, unsigned &next) /* derived name */
    {
        lockRead();
        Object01343880 *found = 0;
        for (unsigned i = next; i < components.size(); ++i) {
            if (::isKindOf(componentAt(i)->type, type)) {
                found = componentAt(i);
                next = i + 1;
                break;
            }
        }
        unlockRead();
        return found;
    }

    /* the first component whose type is `type` or derives from it */
    Object01343880 *findComponent(const Type00503fb0 *type) /* derived name */
    {
        unsigned next = 0;
        return findComponent(type, next);
    }

    /* +0x24: the index of the object's handler in a visitor's table
     * (FUN_00589590); also read and written as flags: bit 1 tested by
     * FUN_00c57c10, 0x200 set and cleared by FUN_004ef5c0 */
    int unknown24;
    int treeSize; /* +0x28: registered "treeSize" */
    /* +0x2c: a spin lock, free from the constructor: taken with `lock
     * cmpxchg [node+0x2c]` and the timer wait by slot 7 (0xc59041) and by the
     * setters of the position, the rotation and the scale (0xc57d4b,
     * 0xc5803c, 0xc582fb) and FUN_00c58450 / FUN_00c587f0 (0xc585a3,
     * 0xc5893e) */
    Lock059458a4 lock2c; /* derived name */
    /* +0x30: the reader count (FUN_01331c10 takes it, an atomic decrement
     * drops it); a writer holds 0x10000 (slots 5 and 6, the destructor) */
    ReadLock01331c10 readers;
    Object016b85e0 *parent; /* +0x38 */
    /* +0x40: the children, counted references held as the root's in the
     * shared array, each a node through the layer's at(): the destructor
     * ends this array in the same destructor as the components' (0x134f620,
     * `call` at 0xc55cfa after 0xc55cf2) */
    RefArray0134f620<Object016b85e0> children;
    /* +0x58: the components, counted references: the destructor drops
     * each as a reference (0xc55810 to 0xc558a5: the slot cleared, the
     * released mark tested, `lock xadd` with -1, slot 2 or FUN_00c14bc0)
     * and ends the array in the shared array's destructor 0x134f620 (`call`
     * at 0xc55cf2), as it ends the children's (0xc55cfa); FUN_008e1d10
     * copies one as a reference (the raise behind `lea r14, [r15+8]`,
     * 0x8e1e39) */
    RefArray0134f620<Object01343880> components;

    /* the position and the rotation set from a value that differs (the
     * three floats of the position, the four of the rotation, compared in
     * turn), the node marked changed in bit 0 of the root's flags
     * (FUN_00a12990: `vucomiss; jne` three times, `vmovaps`, `or byte
     * [rcx+0x20], 1`) */
    void setPosition(const Float4A &value) /* derived name */
    {
        if (position.x != value.x || position.y != value.y || position.z != value.z) {
            position = value;
            flags |= 1;
        }
    }

    void setRotation(const Float4A &value) /* derived name */
    {
        if (rotation.x != value.x || rotation.y != value.y || rotation.z != value.z ||
            rotation.w != value.w) {
            rotation = value;
            flags |= 1;
        }
    }

    /* the scale set the same way, its three floats compared (FUN_00cbd9b0:
     * `vucomiss; jne` three times over +0x100, the value's address formed
     * before the node's, `vmovaps`) */
    void setScale(const Float4A &value) /* derived name */
    {
        if (scale.x != value.x || scale.y != value.y || scale.z != value.z) {
            scale = value;
            flags |= 1;
        }
    }

    /* +0x70: four rows, the identity from the constructor (0xc554bd); the
     * first not traced */
    Row016b85e0 unknown70;
    Row016b85e0 unknown80;
    Row016b85e0 unknown90;
    Row016b85e0 unknowna0;
    /* +0xb0: a 4x4 transform, rows of x, y, z and the translation, that
     * slot 45 of Object016aed28 takes a point through (FUN_0083ff30) */
    Row016b85e0 transformB0[4];
    Float4A position;             /* +0xf0 (derived name) */
    Float4A scale;                /* +0x100: registered "scale", a vector; not traced */
    Float4A rotation;             /* +0x110 (derived name) */
    Float4A unknown120;           /* +0x120 */
    UnitScale016b85e0 worldScale; /* +0x130: registered "worldScale" */
    Float4A unknown140;           /* +0x140 */
    Float4A localMin;             /* +0x150: registered "localMin", a vector; not traced */
    Float4A localMax;             /* +0x160: registered "localMax", a vector; not traced */
    /* +0x170 and +0x180: the bounds in the world; its type registers as
     * "Entity" (FUN_00c52960, FUN_00cbb0e0 at 0xc54e20) with the field
     * records "worldMin" and "worldMax" there (FUN_00906400 grows a box by
     * them) */
    Float4A worldMin;
    Float4A worldMax;
    /* +0x190 and +0x1d0: two more sets of four rows, the identity from the
     * constructor */
    Row016b85e0 unknown190;
    Row016b85e0 unknown1a0;
    Row016b85e0 unknown1b0;
    Row016b85e0 unknown1c0; /* +0x1c0: the point Joint0148a5e0's point1c0 reads */
    Row016b85e0 unknown1d0;
    Row016b85e0 unknown1e0;
    Row016b85e0 unknown1f0;
    Row016b85e0 unknown200;
    Name name210;      /* +0x210: registered "assetName", empty from the constructor */
    Name remoteAttach; /* +0x214: registered "remoteAttach" */
    int index;      /* +0x218: the node's place in its parent's children, -1 from the constructor */
    int unknown21c; /* +0x21c: a node whose int here is 0 is passed over by FUN_00906400 */
    int unknown220; /* +0x220: -1 from the constructor */
    int unknown224;
    Name
        unknown228; /* +0x228: released by the destructor before +0x214 and +0x210 (0xc55c25 to 0xc55c5c) */
    /* +0x22c: a second reader count, taken by slot 3 (FUN_01331c10) and
     * dropped by slot 4 (an atomic decrement) */
    ReadLock01331c10 readers22c;
    /* +0x230: registered "BoundingBoxCalculator", a reference */
    Ref00503fb0<Object016b9108> boundingBoxCalculator;
};

static_assert(offsetof(Object016b85e0, children) == 0x40 &&
                  offsetof(Object016b85e0, components) == 0x58 &&
                  offsetof(Object016b85e0, worldMin) == 0x170 &&
                  offsetof(Object016b85e0, unknown21c) == 0x21c &&
                  offsetof(Object016b85e0, readers22c) == 0x22c,
              "Object016b85e0");

/* derived name: the node's next child whose type is `type` or derives from
 * it, from the cursor's index on, null at the end; the cursor, when one is
 * given, is left after the child (0xc57870, not written: the node in r14
 * with its children at +0x40 and their count at +0x48, the type in rbx
 * compared with each child's type and that type's parents, the cursor in
 * r15 tested as a pointer at 0xc578b2 and 0xc578f5, read and written as an
 * int, the index sign-extended under the unsigned count; the child
 * returned from `mov r12, [rcx + rsi*8]`). The one declaration of it. */
Object016b85e0 *FUN_00c57870(Object016b85e0 *node, const Type00503fb0 *type, int *cursor);
void FUN_00c55dd0(Object016b85e0 *node, Object016b85e0 *parent, int flags); /* derived name */
/* derived name: the node moved to a point (0xc57c10, not written: its body
 * holds the creation lock's wait loop, `pushfq`): the point taken into the
 * frame of the node its +0x228 names or else of its parent (+0x38, when bit
 * 1 of +0x24 is clear) through that node's transform at +0xb0, stored in
 * +0xf0 with w 1, or copied as given (`vmovaps [rsi]`) with neither; bit 0
 * of +0x20 set. Its callers pass the node in rdi and a point on their stack
 * in rsi (0x233210, 0x34f9a7). The one declaration of it. */
void FUN_00c57c10(Object016b85e0 *node, const Float4A *point);

/* derived name: the node turned to a rotation (0xc57f00, not written);
 * its callers pass the node in rdi and a rotation on their stack in rsi
 * (0xab1ccb, 0xe6d3b9), which it reads aligned (`vmovaps xmm0, [rsi]` at
 * 0xc5817e). The one declaration of it. */
void FUN_00c57f00(Object016b85e0 *node, const Float4A *rotation);

#endif
