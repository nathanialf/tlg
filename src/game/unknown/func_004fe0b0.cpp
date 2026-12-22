/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_object016aa8e0.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"
#include "tlg_game_rotationproduct.h"

/* derived names: FUN_004fe0b0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then, in declaration order, 51 names,
 * each registered with Name's destructor (0x1331800), and a list, destroyed
 * by the array destructor the compiler writes for it (0x500740). What reads
 * them is not traced. */

extern const char D_1570139[26];
extern const char D_1570153[9];
extern const char D_157015c[8];
extern const char D_1570164[9];
extern const char D_157016d[20];
extern const char D_1570181[33];
extern const char D_15701a2[33];
extern const char D_15701c3[12];
extern const char D_15701cf[42];
extern const char D_15701f9[43];
extern const char D_1570224[33];
extern const char D_1570245[32];
extern const char D_1570265[32];
extern const char D_1570285[35];
extern const char D_15702a8[38];
extern const char D_15702ce[33];
extern const char D_15702ef[33];
extern const char D_1570310[34];
extern const char D_1570332[39];
extern const char D_1570359[38];
extern const char D_157037f[41];
extern const char D_15703a8[39];
extern const char D_15703cf[39];
extern const char D_15703f6[40];
extern const char D_157041e[10];
extern const char D_1570428[14];
extern const char D_1570436[14];
extern const char D_1570444[17];
extern const char D_1570455[20];
extern const char D_1570469[15];
extern const char D_1570478[15];
extern const char D_1570487[15];
extern const char D_1570496[18];
extern const char D_15704a8[16];
extern const char D_15704b8[16];
extern const char D_15704c8[14];
extern const char D_15706f8[7];
extern const char D_15abfbb[7];
extern const char D_15c627c[41];
extern const char D_15c62a5[40];
extern const char D_15ca12f[10];
extern const char D_15ca27a[9];
extern const char D_15ca283[10];
extern const char D_15ca367[8];
extern const char D_15cb09c[10];
extern const char D_15cb0e9[10];
extern const char D_15cb21f[8];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57d9cb0(D_15cb5dd, false);
Name D_57d9cb4(D_15cb5e6, false);
Name D_57d9cb8(D_15c627c);
Name D_57d9cbc(D_15c62a5);
Name D_57d9cc0;
Name D_57d9cc4(D_1570139, false);
Name D_57d9cc8(D_15ca367);
Name D_57d9b98(D_15ca27a);
Name D_57d9b94(D_15ca283);
Name D_57d9b90(D_1570153);
Name D_57d9b9c(D_15ca12f);
Name D_57d9ccc(D_15cb21f);
Name D_57d9ba8(D_157015c);
Name D_57d9cd0(D_1570164);
Name D_57d9ba0(D_15cb09c);
Name D_57d9ba4(D_15cb0e9);
Name D_57d9cd4(D_15cb5dd, false);
Name D_57d9cd8(D_15abfbb, false);
Name D_57d9cdc(D_157016d, false);
Name D_57d9ce0(D_1570181, false);
Name D_57d9ce4(D_15701a2, false);
Name D_57d9b3c(D_15706f8, false);
Name D_57d9b40(D_15701c3, false);
Name D_57d9ce8(D_15701cf);
Name D_57d9cec(D_15701f9);
Name D_57d9b48(D_1570224);
Name D_57d9b5c(D_1570245);
Name D_57d9cf0(D_1570265);
Name D_57d9b50(D_1570285);
Name D_57d9b4c(D_15702a8);
Name D_57d9b54(D_15702ce);
Name D_57d9b58(D_15702ef);
Name D_57d9cf4(D_1570310);
Name D_57d9cf8(D_1570332);
Name D_57d9cfc(D_1570359);
Name D_57d9d00(D_157037f);
Name D_57d9d04(D_15703a8);
Name D_57d9d08(D_15703cf);
Name D_57d9d0c(D_15703f6);
Name D_57d9b44(D_157041e);
Name D_57d9b60(D_1570428);
Name D_57d9b28(D_1570436);
Name D_57d9b2c(D_1570444);
Name D_57d9b30(D_1570455);
Name D_57d9b34(D_1570469);
Name D_57d9b38(D_1570478);
Name D_57d9bac(D_1570487);
Name D_57d9d10(D_1570496);
Name D_57d9d14(D_15704a8);
Name D_57d9d18(D_15704b8);

static Name D_57d9af0[] = {D_57d9b48, D_57d9b5c, D_57d9cf0, D_57d9b50, D_57d9b4c,
                           D_57d9b54, D_57d9b58, D_57d9cf4, D_57d9cf8, D_57d9cfc,
                           D_57d9d00, D_57d9d04, D_57d9d08, D_57d9d0c};

Name D_57d9b64(D_15704c8);

/* derived name: Object016aa8e0's constructor (FUN_004f3ad0, called by the
 * creator FUN_004f3970), in the file whose VECTOR_W it reads (0x57d9ae0):
 * the base's constructor, the fields from the list (the three arrays each
 * read the thread's heap for their owner's index), the part at +0x2f0 made
 * and reset, the member at +0x3a0 made, the kind of character set (11) and
 * the culling distance (40), then slot 9 (reset()) tail-called */
// NONMATCHING: 124/134, 791 bytes for 792 (round 2166B, 3 compiles, in a mini with FUN_004fef10,
// FUN_00503fb0 and FUN_0139e0d0): every instruction the base's; left: the three kept addresses
// (+0x2f0, +0x300, +0x330) in r14, r12, r13 for r13, r14, r12, and the zero of +0x330 stored after the
// two spills where the base has it before them. Next, not compiled: the part's unknown40 a Vector4 (as it
// was in the second compile, where that store came first), unknown0 and unknown60 staying Float4A.
Object016aa8e0::Object016aa8e0(const Name &name)
    : Object016aaa40(name), turnSpeedRatio(1.0f), param_FallOkHeight(2.0f),
      param_HillClimingAngle(40.0f), param_LiveryPower(1.0f), positions1b0(),
      rotations200{VECTOR_W, VECTOR_W, VECTOR_W, VECTOR_W, VECTOR_W}, baseMotionRatio(1.0f),
      unknown274(false), unknown290(VECTOR_W), unknown2a0(VECTOR_W), unknown380(0),
      unknown384(1.0f), bUseRideTrico(0), bUseShockBall(0), unknown390(false), unknown4f0(VECTOR_W),
      unknown510(false), unknown530(0), unknown534(0), bDbgPadControl(0), enableDebugDisp(0)
{
    charaType = 0xb;
    cullingPlayerDistance = 40.0f;
    reset();
}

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
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */

// NONMATCHING: (in this unit since round 2066C: its VECTOR_W; 547 bytes in the mini with
// leaf_0139e0d0.cpp, the copies still load in place; the base reads VECTOR_W three times, all
// before the first store, 0x1353dc2) FUN_01353d70 530/597 bytes single-unit (currentHeapIndex() is a call here; the link
// inlines it, so a mini with leaf_0139e0d0.cpp is the test): the base loads the three VECTOR_W
// copies before the block's first store and keeps six field addresses of `this` on the stack
// across FUN_01353fd0 (sub rsp, 0x38); here each copy loads in place and one address is kept
Joint01353d70::Joint01353d70(JointSet01353d70 *set, short index)
    : position20(), rotation30(VECTOR_W), position50(), rotation60(VECTOR_W), position70(),
      rotation80(VECTOR_W), unknown90()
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
    FUN_013439c0(&out, &first, &second);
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
