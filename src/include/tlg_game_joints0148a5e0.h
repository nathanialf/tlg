/* src/include/tlg_game_joints0148a5e0.h: a model's joints and the lookup of
 * a joint by name (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_JOINTS0148A5E0_H
#define TLG_GAME_JOINTS0148A5E0_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

struct Transforms00beee10; /* tlg_game_object00c14000.h */

/* derived names: a joint of a model, a scene node (it derives from
 * Object016b85e0: the base searches a joint's components under the node's
 * reader lock at +0x30, +0x58 and +0x60 (FUN_0043c190, FUN_00456f30), and
 * FUN_00c139d0 takes a joint's parent of the joint type D_5948eb8 points to
 * as a joint, its name at the node's +0x210), a counted object (FUN_002d4140
 * pushes one through FUN_00c89360), its position at +0x120 (copied by
 * FUN_0045e2c0), its rotation at +0x140 and a point at +0x1c0, read through
 * the node's rows not yet named there. The executable registers it as
 * "Bone" (type record 0x5948eb8, 0x280 bytes, parent "Entity", which is
 * Object016b85e0): its own fields are the three vectors from +0x240. */
class Joint0148a5e0 : public Object016b85e0 /* derived name */
{
  public:
    /* the child at a signed index, as the scene node's childAt (`movsxd`
     * under an unsigned counter at 0x48df55) */
    Object016b85e0 *child(int index) const /* derived name */
    {
        return children.at(index);
    }

    /* +0x120 */
    const Float4 &position() const /* derived name */
    {
        return reinterpret_cast<const Float4 &>(unknown120);
    }

    /* +0x140: a quaternion (x, y, z, w), FUN_00331ba0 */
    const Float4 &rotation() const /* derived name */
    {
        return reinterpret_cast<const Float4 &>(unknown140.xyzw);
    }

    /* +0x1c0: the point FUN_0063ec80 measures from */
    const Float4 &point1c0() const /* derived name */
    {
        return reinterpret_cast<const Float4 &>(unknown1c0);
    }

    Quaternion
        rootRotation; /* +0x240: registered "rootRotation", a rotation (flags 0x21); not traced */
    Float4A rootPosition; /* +0x250: registered "rootPosition", a vector; not traced */
    Float4A rootScale;    /* +0x260: registered "rootScale", a vector; not traced */
    u8 unknown270[0xa];
    /* +0x27a to +0x27f: the joint's place in the tree as indices of the model's
     * joints (FUN_013ce660 at its parent's rotation, FUN_013d0160 down the
     * children), -1 for none; after the children the next of the same parent */
    s16 parentIndex;      /* +0x27a (derived name) */
    s16 firstChildIndex;  /* +0x27c (derived name) */
    s16 nextSiblingIndex; /* +0x27e (derived name) */
};

/* derived names: an entry of a model's joint table: the name and its hash,
 * which is its index, the joint's index, the next entry of the bucket */
struct JointEntry0148a5e0 { /* derived name */
    u32 hash;               /* +0x0 */
    Name name;              /* +0x4 */
    u16 value;              /* +0x8: the joint's index */
    u8 unknowna[0x6];
    JointEntry0148a5e0 *next; /* +0x10 */
};

/* derived names: a model, a scene node (FUN_00ca2f80 finds it among an
 * object's children), its joints (+0x238, in the node's tail) and the table
 * that finds them by name (+0x260), which may be empty.
 * Its type registers as "Skeleton" (FUN_00e10cd0, 0xe48e54: D_5948ec8, size
 * 0x490, parent "Entity"; "Bone" at +0x238, "charaScale" at +0x258) */
class Model0148a5e0 : public Object016b85e0 /* derived name */
{
  public:
    /* the number of joints, 16 bits as an index is. Out of line beside
     * jointIndex (src/game/joints.cpp): a call at the unit stage, so a
     * caller that reads it before its range test has both halves of the test
     * in one condition, the count's load ahead of it (FUN_01353d70: `movzx
     * eax, word [rax+0x240]; cwde` at 0x1353e2a; FUN_004ff3a0: the load in
     * the hash's arm at 0x4ff4bc) */
    s16 jointCount() const; /* derived name */

    /* the joint at an index, a reference held while it is read. Out of line
     * beside jointIndex: the base has no copy of it, and its callers test
     * the answer once more after the reference is dropped (`test r15, r15`
     * at 0x76390a in FUN_007633f0, its body from 0x763779, and at 0x728698
     * in FUN_00728510, from 0x728613) */
    Joint0148a5e0 *jointAt(s16 index) const; /* derived name */

    /* +0x238: counted references: the type's destructor lets each go (0xd492a0 to 0xd4930e: the slot
     * cleared, the released mark tested, `lock xadd` with -1, slot 2 or FUN_00c14bc0) */
    Array05943280<AtomicRef0045c470<Joint0148a5e0>> joints;
    /* +0x250: its transforms, one per joint (FUN_00be8770 hands them out) */
    Transforms00beee10 *transforms; /* derived name */
    float charaScale;               /* +0x258 */
    u8 unknown25c[0x4];
    /* +0x260: 64 buckets (`and eax, 0x3f`), the pool of 0x18 bytes, then the
     * number of entries at +0x478, which jointIndex tests */
    NameTable<JointEntry0148a5e0, 64> indices; /* derived name */
};

/* derived names: the member at +0x40 of a model's owner that holds the
 * model: the lookups of joints by name are its own (FUN_013cde10 is given
 * its address, `lea rdi, [r13+0x40]` at 0xf301eb, and reads the model at
 * +0x0 of it) */
struct Skeleton0148a5e0 { /* derived name */
    Model0148a5e0 *model; /* +0x0 */

    /* the index of the joint with the name, -1 without one: through the
     * table when it has entries, else each joint in turn. Out of line
     * (src/game/joints.cpp): the base has no copy of it, and 136 functions
     * hold its body (the test of +0x478 and the bucket `and ecx, 0x3f`), so
     * the link inlines it at every call. At the unit stage it is a call that
     * takes the name's address: the name's last release after it is then
     * not a sibling call (FUN_0148a5e0: `call 0xd66e30` before the
     * epilogue; TailCallElim runs in the unit's pipeline only). */
    s16 jointIndex(const Name &name) const; /* derived name */

    /* the joint of the name, null without the model or the joint, out of line
     * (src/game/joints.cpp): the link inlines it in FUN_00ad2770 and in
     * FUN_00ad2030, twice in each, and the model is tested again at the second
     * (0xad2963, 0xad2436) and its +0x478 read again (0xad296c, 0xad243f) */
    Joint0148a5e0 *jointNamed(const Name &name) const; /* derived name */

    /* the joint with the name, null without one (FUN_0043c190: the index
     * tested for a negative one, `test cx, cx; js`) */
    Joint0148a5e0 *joint(const Name &name) const /* derived name */
    {
        const s16 index = jointIndex(name);
        return index < 0 ? 0 : model->joints.at(index).get();
    }

    /* FUN_013cde10 (leaf_013cde10.cpp): the joints' indices of a list of
     * names */
    int findJoints(Array05943280<int> &indices, const char *const *names,
                   int count) const; /* derived name */
};

struct Owner0148a5e0 { /* derived name */
    u8 unknown0[0x40];
    Skeleton0148a5e0 skeleton; /* +0x40 */
};

/* derived names: an object of the type D_59453d8 points to (or of one
 * derived from it): bit 0 of its flags at +0x24 set when it has a model
 * (FUN_00613440 asks FUN_00ca2f80 for it only then) */
class Object059453d8 : public Object016b9108 /* derived name */
{
  public:
    u32 flags24; /* +0x24 */
    u8 unknown28[0xbc];
    float unknowne4; /* +0xe4: a length GameCamera's FUN_0063ef30 compares with */
};

extern Type00503fb0 *D_59453d8; /* derived name: the type of Object059453d8 */

/* derived name: the node as an object when it is of the type "Model" or one
 * derived from it, else null (leaf_00ca2f80.cpp; the link puts it in line:
 * 0xbe7f6b in FUN_00be7f00 and 0xbe87b9 in FUN_00be8770) */
Object016b9108 *asModel(Object016b85e0 *node);

/* the model of an object (not traced) */
Model0148a5e0 *FUN_00ca2f80(Object016b9108 *object); /* derived name */

/* FUN_00613440 (leaf_00613440.cpp): the joint of the object's model that
 * the name names, else null */
Joint0148a5e0 *FUN_00613440(Object059453d8 *object, const Name *name); /* derived name */

/* derived name: the nearest node from `node` up of the type D_59453d8 points to, null without one. Out
 * of line beside jointIndex (src/game/joints.cpp): the base has no copy of it, and FUN_007633f0 tests
 * the answer once more where a parent type's match ends the walk (0x763aa6 to 0x763abb). The same walk
 * stands in line at 0x74edaa in FUN_00742080, 0x75219d in FUN_00751d60 and 0x9fdc5b in FUN_009fa9f0 */
Object016b85e0 *modelNode(Object016b85e0 *node);

#endif
