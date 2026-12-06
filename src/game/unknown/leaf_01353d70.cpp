/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_vector.h"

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
};

void FUN_01353fd0(JointSet01353d70 *set, int index); /* derived name: resolves a joint */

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
