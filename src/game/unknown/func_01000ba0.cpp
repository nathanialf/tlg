/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object016d5140.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016c03f8.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_game_axes01000aa0.h"
#include "tlg_game_aim010c25d0.h"
#include "tlg_game_object013e99e0.h"
#include "tlg_game_rig00ca30a0.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object013eb8d0.h"
#include "tlg_game_object016d4e10.h"
#include "tlg_game_fadeslot00ff5c30.h"
#include "tlg_libc.h"

/* derived names: FUN_01000ba0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt) that the fade entries' resize reads.
 * Then, in declaration order, 37 names from strings, each registered with
 * Name's destructor (0x1331800), and a list, destroyed by the array
 * destructor the compiler writes for it (0x1005070). What reads them is not
 * traced. */

/* an entry of 8 bytes, the name first: the initializer stores the name
 * only, and the destructor releases the name only (the second word not
 * traced) */
struct Entry01000ba0 { /* derived name */

    template <size_t N> Entry01000ba0(const char (&string)[N], bool add = true) : name(string, add)
    {
    }

    Name name;    /* +0x0 */
    u32 unknown4; /* +0x4 */
};

extern const char D_15c627c[41];
extern const char D_15c62a5[40];
extern const char D_15c9cfb[12];
extern const char D_15c9d74[14];
extern const char D_15c9d82[9];
extern const char D_15c9d8b[11];
extern const char D_15c9d96[11];
extern const char D_15c9da1[7];
extern const char D_15c9da8[6];
extern const char D_15c9dae[5];
extern const char D_15c9db3[11];
extern const char D_15c9dbe[11];
extern const char D_15c9dc9[5];
extern const char D_15c9dce[10];
extern const char D_15c9dd8[11];
extern const char D_15c9de3[11];
extern const char D_15c9dee[6];
extern const char D_15c9df4[4];
extern const char D_15c9df8[12];
extern const char D_15c9e04[10];
extern const char D_15c9e0e[18];
extern const char D_15c9e20[6];
extern const char D_15c9e26[12];
extern const char D_15c9e32[12];
extern const char D_15c9e3e[26];
extern const char D_15c9e58[16];
extern const char D_15c9e68[17];
extern const char D_15c9e79[17];
extern const char D_15c9e8a[17];
extern const char D_15c9e9b[16];
extern const char D_15c9eab[15];
extern const char D_15c9eba[15];
extern const char D_15c9ec9[15];
extern const char D_15c9ed8[6];
extern const char D_15c9ede[7];
extern const char D_15c9ee5[6];
extern const char D_15ca1f0[10];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5acf940(D_15c627c);
Name D_5acf944(D_15c62a5);
Name D_5acf948(D_15cb5dd, false);
Name D_5acf94c(D_15cb5e6, false);
Name D_5acf854;
Name D_5acf78c(D_15c9d74, false);
Name D_5acf7bc(D_15c9d82, false);
Name D_5acf7b4(D_15c9d8b, false);
Name D_5acf7b8(D_15c9d96, false);
Name D_5acf950(D_15ca1f0, false);
Name D_5acf808(D_15c9da1, false);
Name D_5acf784(D_15c9da8, false);
Name D_5acf780(D_15c9dae, false);
Name D_5acf788(D_15c9db3, false);
Name D_5acf80c(D_15c9dbe, false);
Name D_5acf810(D_15c9dc9, false);
Name D_5acf814(D_15c9dce, false);
Name D_5acf818(D_15c9dd8, false);
Name D_5acf81c(D_15c9de3, false);
Name D_5acf820(D_15c9dee, false);
Name D_5acf824(D_15c9df4, false);
Name D_5acf954(D_15c9df8, false);
Name D_5acf828(D_15c9e04, false);
Name D_5acf82c(D_15c9e0e, false);
Name D_5acf834(D_15c9e20, false);
Name D_5acf830(D_15c9e26, false);
Name D_5acf958(D_15c9e32, false);
Name D_5acf804(D_15c9e3e, false);
Name D_5acf7f0(D_15c9e58, false);
Name D_5acf7f4(D_15c9e68, false);
Name D_5acf7f8(D_15c9e79, false);
Name D_5acf7fc(D_15c9e8a, false);
Name D_5acf800(D_15c9e9b, false);
Name D_5acf77c(D_15c9eab, false);
Name D_5acf95c(D_15c9eba, false);
Name D_5acf960(D_15c9ec9, false);
Name D_5acf964(D_15c9cfb, false);

static Entry01000ba0 D_5acf7a0[] = {D_15c9ed8, D_15c9ede, D_15c9ee5};

/* FUN_013ea7b0 */
template void Array05943280<FadeEntry01000ba0>::resize(unsigned);

/* FUN_00ff6830, FUN_00ff8740 and FUN_00ffde40: the three fading states of
 * this file, each built on the base in line under its own name, the
 * temporary released after the entries are sized and before the class's
 * vptr store, each keeping its own word of the model */
// NONMATCHING: all three: the build keeps the name table's address (`lea r14, [0x17ac870]` before the copy's `lock
// inc`) in a callee-saved register across the resize for the temporary's release and spills the owner (frame 0x18,
// `mov [rbp-0x38], r15`), where the base rematerializes the address after the call (0xff6910) and keeps the owner
// in r15 (frame 8); everything else as the base (round 774B, the class of 0x4eadf0's stack guard, round 769B)
Object016c06c8::Object016c06c8(FadeModel013d4610 *model, FadeOwner013d2490 *owner)
    : Object016d5140(model, owner, Name("MoveItemStage"), &model->unknown1e4[0])
{
}

Object016c0710::Object016c0710(FadeModel013d4610 *model, FadeOwner013d2490 *owner)
    : Object016d5140(model, owner, Name("LiftStage"), &model->unknown1e4[1])
{
    names78 = new GoalNames00fe9ad0;
}

Object016c0758::Object016c0758(FadeModel013d4610 *model, FadeOwner013d2490 *owner)
    : Object016d5140(model, owner, Name("MakePoseStage"), &model->unknown1e4[2]), member110(model)
{
}

/* derived name: this file's copy of FUN_013d4610 (func_00f6d1a0.cpp) */
void Object016d5140::slot2()
{
    state = 1;
    FadeTarget013d2490 *target = owner->target;
    for (int i = 0; i < target->count; ++i) {
        FadeEntry013d2490 &entry = entries.at(i);
        entry.unknown50 = model->skeleton.poses[target->unknown28[i]].rotation;
        makeWPositive(entry.unknown50);
        setLanes(entry.unknown60, VECTOR_W);
    }
}

/* derived name: slot 2 of a vtable of this file (jointFrame; its copies
 * 0x13eb510 and 0x13eb6f0 below and 0x1480ed0, 0x1481320, 0x1481470 in
 * func_0126c7f0.cpp) */
JointFrame013eb0a0 FUN_013eb0a0(void *self, const Joint013eb0a0 *joint) /* derived name */
{
    return jointFrame(joint);
}

/* derived name: a virtual method of this file (nodeFrame) */
JointFrame013eb0a0 FUN_013eb210(const Placed013eb210 *self) /* derived name */
{
    return nodeFrame(self);
}

/* derived name: slot 2 of another vtable of this file (jointFrame) */
JointFrame013eb0a0 FUN_013eb510(void *self, const Joint013eb0a0 *joint) /* derived name */
{
    return jointFrame(joint);
}

/* derived name: slot 2 of another vtable of this file (jointFrame) */
JointFrame013eb0a0 FUN_013eb6f0(void *self, const Joint013eb0a0 *joint) /* derived name */
{
    return jointFrame(joint);
}

/* derived name: this file's copy of FUN_013d2570 (func_00f509e0.cpp) */
void Object016d5140::slot6()
{
    if (state != 0 && unknown6c != 0 && FUN_013ebd10() != 0) {
        FadeTarget013d2490 *target = owner->target;
        for (int i = 0; i < target->count; ++i)
            takePose(target->entries[i].unknown70, model, target->unknown28[i]);
    }
}

/* derived name: the class whose vtable is at 0x16d5188 (config/vtables.derived.base.txt),
 * whose slot 1 calls FUN_013ecce0 */
class Object016d5188 : public FadeRig013d1440 /* derived name */
{
  public:
    Object016d5188(FadeModel013d4610 *model, FadeTarget013d2490 *target);
    FadeElement016d7b30 *findElement(const int *id);
    void slot1(void *argument);
    ~Object016d5188();

    int unknown48; /* +0x48: zero from the constructor, after the vptr */
};

/* FUN_013e9310: each of the target's entries takes the length of its pose's
 * position, then the target's index of its bone's parent (the count for a
 * root, -1 for a parent the target lacks) */
Object016d5188::Object016d5188(FadeModel013d4610 *model, FadeTarget013d2490 *target)
    : FadeRig013d1440(model, target), unknown48(0)
{
    const int count = target->count;
    for (int i = 0; i < count; ++i) {
        const Float4A &position = this->model->pose(target->unknown28[i]).position;
        const float x = position.x;
        const float y = position.y;
        const float z = position.z;
        this->target->entries[i].length = sqrtf(x * x + y * y + z * z);
    }
    for (int i = 0; i < count; ++i) {
        const int parent = this->model->skeleton.bone(target->unknown28[i])->parent;
        if (parent == -1) {
            this->target->entries[i].parent = count;
        } else {
            int index = -1;
            for (unsigned j = 0; j < target->indexCount; ++j) {
                if (target->unknown28[j] == parent) {
                    index = j;
                    break;
                }
            }
            this->target->entries[i].parent = index;
        }
    }
    unknown1c = 0;
}

/* FUN_013ecea0 (the executable's base-object destructor, folded into the
 * complete one here; its complete one, a jump to it, is FUN_013ece90): each
 * element deleted and its slot cleared, then the array emptied, before the
 * base class's destructor releases its block */
Object016d5188::~Object016d5188()
{
    for (unsigned i = 0; i < elements.size(); ++i) {
        if (elements.at(i)) {
            delete elements.at(i);
            elements.at(i) = 0;
        }
    }
    elements.clear();
}

/* derived name: this file's copy of FUN_013d1440 (func_00f509e0.cpp) */
/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 0 rowed callers where the base calls it (round 513D: cost 360 at the
 * link, over its threshold of 175: one signature changes no row) */
void FUN_013ecce0(Object016d5188 *self) /* derived name */
{
    FadeTarget013d2490 *target = self->target;
    for (int i = 0; i < target->count; ++i) {
        FadeTargetEntry013d2490 &entry = target->entries[i];
        FadeModel013d4610 *model = self->model;
        const int index = target->unknown28[i];
        FUN_013ce2d0(&model->skeleton, &entry.unknown50.unknown0, index, model->skeleton.poses);
        FUN_013ce660(&model->skeleton, &entry.unknown50.unknown10, index, model->skeleton.poses);
        takePose(entry.unknown70, self->model, target->unknown28[i]);
    }
}

/* FUN_01000aa0: slot 2 of the class, with this file's axes */
Axes01000aa0 Object013eb8d0::slot2() const
{
    return Axes01000aa0::make();
}

/* Slot 2 of Object016d4e10: the subject's target's position and the node's
 * rotation, or zero and this file's VECTOR_W without a target */
JointFrame013eb0a0 Object016d4e10::slot2(const Subject01480e70 *subject)
{
    if (subject->target) {
        JointFrame013eb0a0 frame;
        frame.position = subject->target->position;
        frame.rotation = node.get()->unknown140;
        return frame;
    }
    return JointFrame013eb0a0::identity();
}

/* derived names: the paths the object's two Names are made from (53 and 59
 * characters) and the name it is made under (9 characters) */
extern const char D_15c5fd3[54];
extern const char D_15c6009[60];
extern const char D_15c6045[10];

/* derived name: the complete constructor (called by the creator
 * FUN_00fe1cd0): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the fields after the part, then the name set and the pointers
 * after it cleared (FUN_0124e7e0's form) */
/* the floats from +0x1e4 are stored 4 + 8 + 1 (`vmovups xmm [+0x1e4]; vmovups ymm
 * [+0x1f4]; mov [+0x214]`): the unit's vectoriser takes the block's stores in
 * chunks of 16 (SLPVectorizer.cpp vectorizeStoreChains), and with
 * Object00c1b7f0's constructor out of line and the arrays' heap index a call
 * (currentHeapIndex, tlg_game_block.h) the block runs from the entry, the
 * floats' first the 13th store of the first chunk (round 728E) */
Object016c03f8::Object016c03f8(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1d8(0), name1dc(D_15c5fd3, false),
      name1e0(D_15c6009, false), blendMoveItemStage(1.0f), blendLiftStage(1.0f),
      blendMakePoseStage(1.0f), pullSpearXAxisRotationLower(-60.0f),
      pullSpearXAxisRotationMiddle(-60.0f), pullSpearXAxisRotationUpper(-60.0f),
      pullSpearXAxisRotationLowerAngle(45.0f), pullSpearXAxisRotationUpperAngle(45.0f),
      pullSpearSpineRotationLower(20.0f), pullSpearSpineRotationMiddle(0.0f),
      pullSpearSpineRotationUpper(0.0f), pullSpearSpineRotationLowerAngle(45.0f),
      pullSpearSpineRotationUpperAngle(45.0f), unknown218(0), unknown21c(0), unknown220(0)
{
    unknown228 = false;
    unknown22c = -1;
    unknown230 = -1;
    active234 = 0;
    unknown238 = 0;
    name224 = Name(D_15c6045, false);
    registry = 0;
    unknown258 = 0;
    unknown260 = 0;
}

/* derived name: the span FUN_00ff5f20 reads, from the vector at +0x10 to the
 * one at +0x20 */
struct Span00ff5f20 { /* derived name */
    u8 unknown0[0x10];
    Float4 unknown10; /* +0x10 */
    Float4 unknown20; /* +0x20 */
};

/* derived name: a condition of the family of leaf_00ff5c30.cpp's (0xff5f20,
 * beside them): the span's direction (end minus start, the end's w) looked up
 * through FUN_0134b990 in the target's field at +0x10, its length normalized
 * out (0 below the squared epsilon), and its cosine with this file's VECTOR_Y
 * tested, as an absolute value, against the cosine of 45 degrees (a static
 * of the function, through _FSin on first use). The object and the third
 * argument are not read. The static goes through the cos overload: cosf of
 * the constant folds to 0x3f3504f3 at compile time. */
// NONMATCHING: 69/75, 332 bytes as the base: the squared length is rewritten (xx + zz) + yy by the MachineCombiner
// where the base keeps (yy + xx) + zz (cookbook 3265: the sum's first use is the load-folded compare). With
// 1.0f / sqrtf computed before the test, as 3265's form, the sum is the base's but the division stays a vdivss of the
// sqrt estimate (357 bytes: the sqrt and the divide in different blocks); lead: a form whose estimate is the sum's
// first use with the divide folded into it (round 1021S)
int FUN_00ff5f20(Object00ff5c30 *, const Span00ff5f20 *span, void *,
                 Target00ff5c30 *target) /* derived name */
{
    const Float4 delta(span->unknown20.x - span->unknown10.x, span->unknown20.y - span->unknown10.y,
                       span->unknown20.z - span->unknown10.z, span->unknown20.w);
    const Float4 &found = lookup(target, delta);
    const float lengthSquared = found.x * found.x + found.y * found.y + found.z * found.z;
    float inverse = 0.0f;
    if (lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f)
        inverse = 1.0f / sqrtf(lengthSquared);
    const Vector4 &up = VECTOR_Y;
    const float cosine =
        (found.x * lane(up.v, 0) + found.y * lane(up.v, 1) + found.z * lane(up.v, 2)) * inverse;
    static const float D_5acf840 = cos(0.7853982f);
    return fabsf(cosine) <= D_5acf840;
}

/* derived name: a quaternion's sign chosen against a reference
 * (leaf_013e94f0.cpp) */
void FUN_013e94f0(Vector4Loop *result, const Float4Data &reference, const Vector4Loop &rotation);

/* FUN_00fea7e0: the rotation nearest a reference among those whose rows are
 * the axes' directions: a row is set for each step in turn (the step's row
 * from the table, each direction the row may take, any direction for the
 * last row when `all` is set), and once the three are set and the matrix is
 * right-handed its quaternion, w not negative and its sign the reference's,
 * is kept when its dot with the reference is the greatest so far. */
// NONMATCHING: 163/167 single-unit at the base's 713 bytes (round 1778F): the best, the rotation, the chosen
// quaternion and FUN_013e94f0's result and rotation are the four-float class (Vector4Loop), so the quaternion is
// copied whole into the rotation (`vmovaps` 0xfea9ec, 0xfea9f1), the chosen one whole back (0xfea9fb, 0xfeaa07),
// the best whole (0xfeaa5c, 0xfeaa61), and the dot reads the rotation's lanes from memory with the reference's
// lane the product's first operand (0xfeaa0c..0xfeaa36). Left: the determinant: the base subtracts the third
// cross term (0xfea925) before the first's (0xfea929) and has the first's product in xmm1; the sum's terms
// written third, second, first gave 147/167 (excluded). The reference is read lane by lane only (r13): its
// type is not shown by this function.
void FUN_00fea7e0(Vector4Loop *best, Matrix010c25d0 *matrix, float *bestDot,
                  const Float4Data *reference, int step, const Axes01000aa0 *axes, int all,
                  int depth) /* derived name */
{
    const int row = axes->rows[step];
    for (int i = 0; i < 6; ++i) {
        if ((all && step == 2) || (axes->allowed[row] >> i & 1)) {
            matrix->rows[row] = _mm_load_ps(&axes->directions[i].x);
            lane(matrix->rows[row], 3) = 0.0f;
            if (step < 2) {
                FUN_00fea7e0(best, matrix, bestDot, reference, step + 1, axes, all, depth + 1);
            } else {
                const Vec4 &x = matrix->rows[0];
                const Vec4 &y = matrix->rows[1];
                const Vec4 &z = matrix->rows[2];
                const float determinant =
                    (lane(x, 1) * lane(y, 2) - lane(x, 2) * lane(y, 1)) * lane(z, 0) +
                    (lane(x, 2) * lane(y, 0) - lane(x, 0) * lane(y, 2)) * lane(z, 1) +
                    (lane(x, 0) * lane(y, 1) - lane(x, 1) * lane(y, 0)) * lane(z, 2);
                if (determinant >= 1.0f) {
                    Vector4Loop rotation;
                    matrix->getRotation(rotation);
                    Vector4Loop chosen;
                    FUN_013e94f0(&chosen, *reference, rotation);
                    rotation = chosen;
                    const float dot = reference->x * rotation.v[0] + reference->y * rotation.v[1] +
                                      reference->z * rotation.v[2] + reference->w * rotation.v[3];
                    if (dot > *bestDot) {
                        *bestDot = dot;
                        *best = rotation;
                    }
                }
            }
        }
    }
}

extern const Type00503fb0 *D_59453d0; /* derived name: the type of the child looked up */
extern Object016c7020 *D_5945e00;     /* derived name: the slots' names (leaf_013668d0.cpp) */

/* derived name: the mesh of a node's part when the part is on and the mesh
 * has triangles, else none */
static inline const Mesh05945e10 *meshOf(Object016b85e0 *node)
{
    const Part05945e10 *part = static_cast<const Part05945e10 *>(
        static_cast<Object016b9108 *>(node->component(D_5945e10)));
    if (part && part->state58) {
        const Mesh05945e10 *mesh = part->mesh;
        if (mesh && mesh->triangleCount && mesh->triangles)
            return mesh;
    }
    return 0;
}

/* FUN_013e96f0: the array emptied and filled from the triangles of the
 * node's mesh, or of its child's of the type D_59453d0 when the node has
 * none: a triangle the filter's tester refuses is kept as a passed-over
 * one (kind 0, its points far away), any other is taken (kind 1, its three
 * corners as points) when it belongs to one of the slots named; whether
 * anything was kept. derived names */
// NONMATCHING: module only, and not equal: 1405 bytes for 746 in a mini with func_00503fb0.cpp (round 1725E, 2
// compiles): the two searches, the child's lookup, the bits, the tester's call and both entries' stores are the
// base's shapes. Left: (1) the base CALLS the array's clear() (FUN_01005130) where this build inlines it (the
// inline hint's threshold, tlg_game_array.h); (2) the base has NO release of the local entry's reference after
// push (FUN_01005270), here Ref00503fb0's destructor is inlined after each push: the local the base builds has
// no destructor at +0x48 (the taken entry is cleared over 0x40 bytes from +0x10 before the pointer's own zero
// store, the passed-over one is not): the local is another record than the array's element, or the element's
// reference is released by the array's own members only. Entry013e9a00's model (tlg_game_object0139b6b0.h, the
// rows FUN_01005130, FUN_01005270, FUN_010053b0, FUN_013e9a00) decides it; not changed here.
bool Object013e99e0::fill(Object016b85e0 *node, const char *slots, const Filter013e96f0 *filter)
{
    unknown8.clear();
    const Mesh05945e10 *mesh = meshOf(node);
    if (!mesh) {
        Object016b85e0 *child = FUN_00c57870(node, D_59453d0, 0);
        if (!child)
            return false;
        mesh = meshOf(child);
        if (!mesh)
            return false;
    }
    const unsigned count = mesh->triangleCount;
    const Triangle05945e10 *triangles = mesh->triangles;
    const u32 bits = D_5945e00->bits(slots);
    for (unsigned i = 0; i < count; ++i) {
        const Triangle05945e10 &triangle = triangles[i];
        if (Tester013e96f0 *tester = filter->tester) {
            const int index = i;
            if (!tester->test(&index)) {
                Entry013e9a00 entry;
                entry.kind = 0;
                entry.points[0] = entry.points[1] = entry.points[2] =
                    Float4A(1e9f, 1e9f, 1e9f, 1.0f);
                entry.unknown40 = 0;
                unknown8.push(entry);
                continue;
            }
        }
        if (triangle.slots & bits) {
            Entry013e9a00 entry;
            entry.kind = 1;
            for (int k = 0; k < 3; ++k)
                entry.points[k].set(triangle.corners[k][0], triangle.corners[k][1],
                                    triangle.corners[k][2], 1.0f);
            entry.unknown40 = 0;
            unknown8.push(entry);
        }
    }
    return unknown8.size() != 0;
}

/* derived names: the two vectors of a joint, 32 bytes each after a 32-byte
 * head (the table at +0x8 of the vtables at 0x16c27d0 and 0x16c0628; slot 4,
 * FUN_0125aa30, reads them) */
struct Joint01260be0 { /* derived name */
    Float4A position;
    Float4A rotation; /* +0x10 */
};

struct Joints01260be0 { /* derived name */
    u8 unknown0[0x20];
    Joint01260be0 joints[1]; /* +0x20 */
};

/* derived name: the rotation this slot measures against, read at +0x210 */
struct Reference01260be0 { /* derived name */
    u8 unknown0[0x210];
    Float4A rotation; /* +0x210 */
};

/* derived names: the object of the vtables at 0x16c27d0 (FUN_01260be0) and
 * 0x16c0628 (FUN_00ff4510, the same bytes), as slot 6 reads it */
struct Object01260be0 { /* derived name */
    u8 unknown0[0x8];
    Joints01260be0 *joints;       /* +0x8 */
    Joint013eb0a0 *root;          /* +0x10 */
    Reference01260be0 *reference; /* +0x18 */
};

/* derived name: the z axis of a rotation (func_00315310.cpp) */
void FUN_0134b910(Float4 *out, const Float4A *rotation);
/* derived name: a rotation's quaternion from its matrix */
void FUN_013cee80(Float4A *rotation, const Matrix010c25d0 *matrix);

/* derived name: slot 6 of the vtable at 0x16c0628, the bytes of FUN_01260be0
 * (func_0126c7f0.cpp), the same source in this unit: the joint's rotation set to the one that turns the
 * root's frame toward the target entry the joint selects (of {11, 1, 0}, its
 * pose made first), relative to the reference */
// NONMATCHING: 230 instructions for 230, 1188 bytes for 1212 (round 1798F, 5 compiles; FUN_01260be0 in
// func_0126c7f0.cpp and FUN_00ff4510 in func_01000ba0.cpp, the units whose VECTOR_W the base reads). The root's
// frame (jointFrame), the entry's lazy pose, the axes, the matrix arms and the product are the base's. Left:
// (1) the index table {11, 1, 0}: the base builds it on the stack (`movabs rax, 0x100000000b` at 0x1260d2d,
// `mov dword [rbp-0x78], 0`) and indexes it there; the array initialized from constants is read from a
// constant global here (InstCombine's copy-from-constant fold): the base's initializer is not a constant one;
// (2) the down axis: the base negates the four lanes in integer registers and stores them one by one
// (0x1260eb7..0x1260ee2); here SLP makes one vector of them; (3) the z axis's result shares the y axis's slot
// in the base ([rbp-0x70] for both calls, 0x1260e3a and 0x1260e5d: a temporary of a by-value getter, as
// axisY); here a local of its own. Calls FUN_013439c0, FUN_013533f0 (class K) out of line single-unit.
void FUN_00ff4510(Object01260be0 *self, Object016d5140 *fade, void *unused, int joint)
{
    JointFrame013eb0a0 root = jointFrame(self->root);
    int entries[3] = {11, 1, 0};
    const Float4A reference = self->reference->rotation;
    FadeTarget013d2490 *target = fade->owner->target;
    const int index = entries[joint];
    FadeTargetEntry013d2490 &entry = target->entries[index];
    if (!entry.unknown90) {
        FadeSkeleton013ce2d0 &skeleton = fade->model->skeleton;
        const int pose = target->unknown28[index];
        FUN_013ce2d0(&skeleton, &entry.unknown50.unknown0, pose, skeleton.poses);
        FUN_013ce660(&skeleton, &entry.unknown50.unknown10, pose, skeleton.poses);
        entry.unknown90 = 1;
    }
    Float4A rotation;
    rotation = reinterpret_cast<const Float4A &>(VECTOR_W);
    Float4 front;
    FUN_0134b910(&front, &root.rotation);
    const float x = front.x;
    const float y = front.y;
    const float z = front.z;
    const AxisValue01353470 up = axisY(root.rotation);
    const Float4A down(-up.f[0], -up.f[1], -up.f[2], -up.f[3]);
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &down, 0.0f, 0.0f, 0.0f, x, y, z, 1)) {
        Float4A q;
        FUN_013cee80(&q, &matrix);
        makeWPositive(q);
        rotation = q;
    } else {
        const Float4A unit(VECTOR_W);
        rotation.set(unit.x, unit.y, unit.z, unit.w);
    }
    const Float4A inverse(-reference.x, -reference.y, -reference.z, reference.w);
    Float4A result;
    FUN_013439c0(&result, &inverse, &rotation);
    self->joints->joints[joint].rotation = result;
}
