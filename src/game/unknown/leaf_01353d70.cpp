/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived name: the w axis of func_004fe0b0.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt) */
extern Vector4 D_57d9ae0;

/* derived names: the object at +0x20 of a joint set's owner, its joint
 * count at +0x240 (not traced further) */
struct Skeleton01353d70 { /* derived name */
    u8 unknown0[0x240];
    short count240; /* +0x240 */
};

struct JointSet01353d70; /* derived name */

/* derived names: a joint's index and its parent's, copied together */
struct JointLink01353d70 { /* derived name */
    short index;           /* +0x0 */
    short parent;          /* +0x2 */
};

/* derived names: a 0xb0-byte joint of FUN_01353fd0's set: its index and its
 * parent's (FUN_01353fd0 follows +0x2 up the set), an array of 16-bit
 * indices, a local position and rotation, the flag FUN_01353fd0 sets when
 * the joint is resolved, and three more pairs */
struct Joint01353d70 { /* derived name */

    /* an empty joint (no parent, identity rotations), then the set's joint
     * `index` copied in once FUN_01353fd0 has resolved it */
    Joint01353d70(JointSet01353d70 *set, short index);

    /* the joint copied but for the array's int at +0x1c */
    Joint01353d70 &operator=(const Joint01353d70 &other)
    {
        link = other.link;
        indices8.Array05943280<u16>::operator=(other.indices8);
        position20 = other.position20;
        rotation30 = other.rotation30;
        resolved40 = other.resolved40;
        position50 = other.position50;
        rotation60 = other.rotation60;
        position70 = other.position70;
        rotation80 = other.rotation80;
        unknown90 = other.unknown90;
        unknowna0 = other.unknowna0;
        return *this;
    }

    JointLink01353d70 link;      /* +0x0 */
    Array002e2940<u16> indices8; /* +0x8; its int at +0x1c is not copied */
    Vector4 position20;          /* +0x20 */
    Vector4 rotation30;          /* +0x30 */
    bool resolved40;             /* +0x40 */
    Vector4 position50;          /* +0x50 */
    Vector4 rotation60;          /* +0x60 */
    Vector4 position70;          /* +0x70 */
    Vector4 rotation80;          /* +0x80 */
    Vector4 unknown90;           /* +0x90 */
    int unknowna0;               /* +0xa0 */
};

struct JointSet01353d70 {  /* derived name */
    Joint01353d70 *joints; /* +0x0 */
    u8 unknown8[0x18];
    Skeleton01353d70 *skeleton; /* +0x20 */
    u8 unknown28[0x8];
    Float4A position30; /* +0x30: the set's place, each joint's last pair taken into it */
    Float4A rotation40; /* +0x40 */
};

void FUN_01353fd0(JointSet01353d70 *set, int index); /* derived name: resolves a joint */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q);       /* derived name */
void FUN_013439c0(Float4 *product, const Float4 *first, const Float4 *second); /* derived name */

// NONMATCHING: FUN_01353d70 530/597 bytes single-unit (currentHeapIndex() is a call here; the link
// inlines it, so a mini with leaf_0139e0d0.cpp is the test): the base loads the three VECTOR_W
// copies before the block's first store and keeps six field addresses of `this` on the stack
// across FUN_01353fd0 (sub rsp, 0x38); here each copy loads in place and one address is kept
Joint01353d70::Joint01353d70(JointSet01353d70 *set, short index)
    : position20(), rotation30(D_57d9ae0), position50(), rotation60(D_57d9ae0), position70(),
      rotation80(D_57d9ae0), unknown90()
{
    link.index = -1;
    link.parent = -1;
    unknowna0 = 0;
    resolved40 = false;
    if (index >= 0 && index < set->skeleton->count240) {
        FUN_01353fd0(set, index);
        *this = set->joints[index];
    }
}

/* derived names: the point turned by a rotation and the product of two
 * rotations as values (the callees write their first argument: each result
 * a temporary of its own in the frame), and a point moved by an offset, the
 * result's w the second's */
inline Float4A turned(const Float4A &point, const Float4A &rotation)
{
    Float4A out;
    FUN_01343bb0(&out, point, rotation);
    return out;
}

inline Float4A product(const Float4A &first, const Float4A &second)
{
    Float4A out;
    FUN_013439c0(reinterpret_cast<Float4 *>(&out), reinterpret_cast<const Float4 *>(&first),
                 reinterpret_cast<const Float4 *>(&second));
    return out;
}

inline Float4A moved(const Float4A &a, const Float4A &b)
{
    return Float4A(a.x + b.x, a.y + b.y, a.z + b.z, b.w);
}

/* derived name: resolves joint `index` of the set once: its parent first,
 * then its pose in the model (its local position turned by the parent's
 * rotation and moved by the parent's position, the rotations multiplied;
 * a joint with no parent keeps its local pair), then that pose taken into
 * the set's place at +0x30 the same way; the flag set last */
// NONMATCHING: draft, 7 compiles, 437 bytes for 421. Equal in shape: the four results each a
// temporary of its own (by-value helpers: no lifetime markers, so no stack colouring: the base's
// -0x40 to -0x70), the sums' operand order and w, the frame's two kept addresses. Left: GVN's PRE
// joins the two arms' addresses of +0x50 and +0x60 in phis (kept in r15 and a slot over the join);
// the base recomputes them in the join, where its arms' last store to +0x60 is tail-merged; and the
// parent index tested as 16 bits before its sign extension in the base.
void FUN_01353fd0(JointSet01353d70 *set, int index) /* derived name */
{
    Joint01353d70 &joint = set->joints[index];
    if (joint.resolved40)
        return;
    if (joint.link.parent >= 0) {
        FUN_01353fd0(set, joint.link.parent);
        Joint01353d70 &parent = set->joints[joint.link.parent];
        const Float4A &parentRotation = reinterpret_cast<const Float4A &>(parent.rotation60);
        reinterpret_cast<Float4A &>(joint.position50) =
            moved(reinterpret_cast<const Float4A &>(parent.position50),
                  turned(reinterpret_cast<const Float4A &>(joint.position20), parentRotation));
        reinterpret_cast<Float4A &>(joint.rotation60) =
            product(parentRotation, reinterpret_cast<const Float4A &>(joint.rotation30));
    } else {
        joint.position50 = joint.position20;
        joint.rotation60 = joint.rotation30;
    }
    reinterpret_cast<Float4A &>(joint.position70) =
        moved(turned(reinterpret_cast<const Float4A &>(joint.position50), set->rotation40),
              set->position30);
    reinterpret_cast<Float4A &>(joint.rotation80) =
        product(set->rotation40, reinterpret_cast<const Float4A &>(joint.rotation60));
    joint.resolved40 = true;
}
