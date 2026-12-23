/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016aa8e0.h"
#include "tlg_game_restpose013fc8f0.h"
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

void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */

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

inline Quaternion product(const Float4A &first, const Float4A &second)
{
    Quaternion out;
    FUN_013439c0(&out.xyzw, &first, &second);
    return out;
}

inline Float4A moved(const Float4A &a, const Float4A &b)
{
    return Float4A(a.x + b.x, a.y + b.y, a.z + b.z, b.w);
}

/* derived names: a joint's index and its parent's, copied together */
struct JointLink01353d70 { /* derived name */
    short index;           /* +0x0 */
    short parent;          /* +0x2 */
};

/* derived names: a 0xb0-byte joint of a set: its index and its parent's
 * (FUN_01353fd0 follows +0x2 up the set), an array of 16-bit joint indices,
 * its frame under its parent, the flag FUN_01353fd0 sets when the joint is
 * resolved, its frame in the model and in the set's place, a vector and an
 * int not traced. Each frame is copied by its two members, two 16-byte
 * moves through an address of its own (0x4ff605 to 0x4ff672) */
struct Joint01353d70 { /* derived name */

    /* an empty joint: no index, no parent, the frames at rest (each zero a
     * whole member cleared, its address kept for the copy at 0x4ff60c,
     * 0x4ff634, 0x4ff655 and 0x4ff676) */
    Joint01353d70()
    {
        memset(&unknown90, 0, sizeof(unknown90));
        link.index = -1;
        link.parent = -1;
        unknowna0 = 0;
        resolved = false;
    }

    Joint01353d70 &operator=(const Joint01353d70 &other);

    JointLink01353d70 link;     /* +0x0 */
    Array01343a80<u16> indices; /* +0x8 */
    RestFrame013fc8f0 local;    /* +0x20 */
    bool resolved;              /* +0x40 */
    RestFrame013fc8f0 model;    /* +0x50 */
    RestFrame013fc8f0 placed;   /* +0x70 */
    Float4A unknown90;          /* +0x90 */
    int unknowna0;              /* +0xa0 */
};

/* the joint copied but for the array's lock at +0x1c, the array's block
 * reallocated through the owner its header names (0x4ff589 to 0x4ff5a5;
 * FUN_01353d70's copy of the same body has the null arm folded away). Its
 * body is in the two functions below before the link: the array's own test
 * compares the other joint with the result (`cmp rax, rdx` at 0x4ff541,
 * `cmp rax, rbx` at 0x1353e92), the order InstCombine gives an argument */
inline Joint01353d70 &Joint01353d70::operator=(const Joint01353d70 &other)
{
    link = other.link;
    indices.assignOwned(other.indices);
    local.position = other.local.position;
    local.rotation = other.local.rotation;
    resolved = other.resolved;
    model.position = other.model.position;
    model.rotation = other.model.rotation;
    placed.position = other.placed.position;
    placed.rotation = other.placed.rotation;
    unknown90 = other.unknown90;
    unknowna0 = other.unknowna0;
    return *this;
}

/* derived names: a model's joints with a place of their own: the joints,
 * the skeleton they are found in by name (+0x20) and the place at +0x30
 * each resolved joint is taken into. Its members stand among the link's
 * inline ones (0x1353d70, 0x1353fd0; FUN_01353240 and FUN_01353c60 beside
 * them) and read this file's VECTOR_W (0x57d9ae0) */
struct JointSet01353d70 { /* derived name */

    /* resolves joint `index` once: its parent first, then its frame in the
     * model (its local position turned by the parent's rotation and moved by
     * the parent's position, the rotations multiplied; a joint with no
     * parent keeps its local frame), then that frame taken into the set's
     * place the same way; the flag set last */
    void FUN_01353fd0(short index) /* derived name */
    {
        Joint01353d70 &joint = joints[index];
        if (joint.resolved)
            return;
        if (joint.link.parent >= 0) {
            FUN_01353fd0(joint.link.parent);
            Joint01353d70 &parent = joints[joint.link.parent];
            const Float4A &parentRotation = parent.model.rotation.xyzw;
            joint.model.position =
                moved(parent.model.position, turned(joint.local.position, parentRotation));
            joint.model.rotation = product(parentRotation, joint.local.rotation.xyzw);
        } else {
            joint.model.position = joint.local.position;
            joint.model.rotation = joint.local.rotation;
        }
        joint.placed.position =
            moved(turned(joint.model.position, place.rotation.xyzw), place.position);
        joint.placed.rotation = product(place.rotation.xyzw, joint.model.rotation.xyzw);
        joint.resolved = true;
    }

    /* a copy of the set's joint `index`, resolved; an empty joint for an
     * index out of range. Returned by value: the hidden result is written as
     * an object nothing else reaches (three loads of VECTOR_W ahead of every
     * store, 0x1353dc2 to 0x1353dd2) */
    // NONMATCHING: no written caller calls it out of line (the base's do at 0x4fc61f and 0x4fd18f,
    // both in FUN_004f7900), so the module holds no copy of it yet.
    Joint01353d70 FUN_01353d70(short index) /* derived name */
    {
        Joint01353d70 joint;
        const short count = skeleton.model->jointCount();
        if (index >= 0 && index < count) {
            FUN_01353fd0(index);
            joint = joints[index];
        }
        return joint;
    }

    /* the same for the joint with a name: the empty joint is made before the
     * name is looked up (0x4ff3e4 to 0x4ff47a, then 0x4ff481), the name's
     * own reference dropped after it (0x4ff69a) */
    Joint01353d70 jointNamed(Name name) /* derived name */
    {
        Joint01353d70 joint;
        const Model0148a5e0 *model = skeleton.model;
        const short index = skeleton.jointIndex(name);
        const short count = model->jointCount();
        if (index >= 0 && index < count) {
            FUN_01353fd0(index);
            joint = joints[index];
        }
        return joint;
    }

    Joint01353d70 *joints; /* +0x0 */
    u8 unknown8[0x18];
    Skeleton0148a5e0 skeleton; /* +0x20 */
    u8 unknown28[0x8];
    RestFrame013fc8f0 place; /* +0x30 */
};

/* derived names: a joint's index and its weight */
struct JointWeight004ff3a0 { /* derived name */

    JointWeight004ff3a0(short index, float weight) : index(index), weight(weight) {}

    short index;  /* +0x0 */
    float weight; /* +0x4 */
};

/* derived names: one of the five 0xa0-byte objects FUN_004f7900 keeps in
 * its frame: two points, two rotations and three directions, all turned and
 * moved together (0x4fb2d8 to 0x4fb460), and the weighted joints they
 * follow (walked at 0x4fc57b) */
struct Contact004ff3a0 { /* derived name */

    /* the named joint of the set followed with the whole weight and, with
     * `withIndices`, every joint its array names as well */
    void FUN_004ff3a0(JointSet01353d70 &set, Name name, int withIndices); /* derived name */

    Float4A points0[2];        /* +0x0 */
    Quaternion rotations20[2]; /* +0x20 */
    Float4A directions40[3];   /* +0x40 */
    u8 unknown70[0x10];
    Array01343a80<JointWeight004ff3a0> weights; /* +0x80 */
};

// NONMATCHING: 276/304, 1,362 bytes for 1,362 (round 2224F): registers only. The name table's address is
// in rbx where the base has rcx (0x4ff3be), and the lookup's model and entry in rcx and rax where it has rax
// and rcx (0x4ff481 to 0x4ff50a).
void Contact004ff3a0::FUN_004ff3a0(JointSet01353d70 &set, Name name,
                                   int withIndices) /* derived name */
{
    const Joint01353d70 joint = set.jointNamed(name);
    weights.push(JointWeight004ff3a0(joint.link.index, 1.0f));
    if (withIndices) {
        for (const u16 *index = joint.indices.begin(), *last = joint.indices.end(); index != last;
             ++index)
            weights.push(JointWeight004ff3a0(*index, 1.0f));
    }
}
