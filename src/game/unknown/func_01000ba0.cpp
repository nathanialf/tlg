/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>
#include <utility>

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object016d5140.h"
#include "tlg_game_object00ff18f0.h"
#include "tlg_game_localframe.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_sortentry00ff2bf0.h"
#include "tlg_game_ground00ff6070.h"
#include "tlg_game_aimslot00fef530.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016c03f8.h"
#include "tlg_game_object01257180.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_game_axes01000aa0.h"
#include "tlg_game_aim010c25d0.h"
#include "tlg_game_object013e99e0.h"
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
int FUN_00ff5f20(Object00ff5c30 *, const Span00ff5f20 *span, void *,
                 Target00ff5c30 *target) /* derived name */
{
    const Float4 delta(span->unknown20.x - span->unknown10.x, span->unknown20.y - span->unknown10.y,
                       span->unknown20.z - span->unknown10.z, span->unknown20.w);
    const Float4 found = lookup(target, delta);
    const float lengthSquared = found.x * found.x + found.y * found.y + found.z * found.z;
    float inverse = 0.0f;
    if (lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f)
        inverse = 1.0f / sqrtf(lengthSquared);
    const Float4 direction(found.x * inverse, found.y * inverse, found.z * inverse, found.w);
    const Vector4 &up = VECTOR_Y;
    const float cosine =
        direction.x * lane(up.v, 0) + direction.y * lane(up.v, 1) + direction.z * lane(up.v, 2);
    static const float D_5acf840 = cos(0.7853982f);
    return fabsf(cosine) <= D_5acf840;
}

/* derived name: a vector less its part along a unit normal */
void FUN_010037c0(Float4 &out, const Float4 &v, float nx, float ny, float nz);

/* derived name: the same handed back by value, the normal an axis */
static inline Float4 across(const Float4 &v, const AxisValue01353470 &normal)
{
    Float4 flat;
    FUN_010037c0(flat, v, normal.x, normal.y, normal.z);
    return flat;
}

/* derived name: a condition on the ground the character stands on (its
 * siblings, slot 2 of the classes on either side, are in leaf_00ff6070.cpp);
 * false without a character or ground */
class Object016c08b8 /* derived name */
{
  public:
    virtual ~Object016c08b8() {}

    virtual int slot2(const Segment00ff6070 *segment, void *unused,
                      const JointFrame013eb0a0 *frame); /* derived name */

  private:
    u8 unknown8[0x8];
    Placer00ff6070 *placer; /* +0x10 */
    Holder00ff6070 *holder; /* +0x18 */
};

/* FUN_00ff6260: whether the segment's direction, placed by the last argument's
 * rotation and laid in the plane across the joint's y axis, is within 45
 * degrees of the ground's normal, the normal turned out of its node's space.
 * The cosine is a static of the function (its guard at 0x5acf848) */
int Object016c08b8::slot2(const Segment00ff6070 *segment, void *, const JointFrame013eb0a0 *frame)
{
    JointFrame013eb0a0 joint(Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                             reinterpret_cast<const Float4A &>(VECTOR_W));
    placeAgainst(joint, placer->joint);
    const Float4A &direction = turned(frame->rotation, segment->direction);
    const AxisValue01353470 up = axisY(joint.rotation);
    const Float4 &flat = across(direction.unaligned(), up);
    const float lengthSquared = flat.x * flat.x + flat.y * flat.y + flat.z * flat.z;
    const float scale =
        lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    const Float4A unit(flat.x * scale, flat.y * scale, flat.z * scale, flat.w);
    Character00ff6070 *character = holder->owner->character();
    if (!character || !character->ground.node)
        return 0;
    const Ground00ff6070 &ground = character->ground;
    const Float4A normal = turnedCopy(ground.node->unknown140, ground.normal);
    const float cosine = unit.x * normal.x + unit.y * normal.y + unit.z * normal.z;
    static const float D_5acf850 = cos(0.785398185f);
    return cosine >= D_5acf850;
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
                const float crossX = lane(x, 1) * lane(y, 2) - lane(x, 2) * lane(y, 1);
                const float crossY = lane(x, 2) * lane(y, 0) - lane(x, 0) * lane(y, 2);
                const float crossZ = lane(x, 0) * lane(y, 1) - lane(x, 1) * lane(y, 0);
                const float determinant =
                    crossX * lane(z, 0) + crossY * lane(z, 1) + crossZ * lane(z, 2);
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

/* FUN_013e96f0: the array emptied and filled from the triangles of the
 * node's mesh, or of its child's of the type D_59453d0 when the node has
 * none: a triangle the filter's tester refuses is kept as a passed-over
 * one (kind 0, its points far away), any other is taken (kind 1, its three
 * corners as points) when it belongs to one of the slots named; whether
 * anything was kept. derived names */
// NONMATCHING: 180/191, 746 bytes as the base (round 2138S). Every call, store, slot and branch is the base's, and
// with componentInLine() in meshOf() the first copy's registers too. Left: the second copy's two registers (the
// child's mesh), the answer in rax and the count in ecx in the base (0x13e97ea), rcx and eax here: the allocator's two
// ranges tie or differ by one slot there (608 and 592 measured with component()). Lead, not compiled: what makes the
// base's second answer live longer than its count, after `xor r12d, r12d` (0x13e9828) and the unlock.
int Object013e99e0::fill(Object016b85e0 *node, const char *slots, const Filter013e96f0 &filter)
{
    triangles.clear();
    const Mesh05945e10 *mesh = meshOf(node);
    if (!mesh) {
        Object016b85e0 *child = FUN_00c57870(node, D_59453d0, 0);
        if (!child)
            return 0;
        mesh = meshOf(child);
        if (!mesh)
            return 0;
    }
    const unsigned count = mesh->triangleCount;
    const Triangle05945e10 *meshTriangles = mesh->triangles;
    const u32 bits = D_5945e00->bits(slots);
    for (unsigned i = 0; i < count; ++i) {
        const Triangle05945e10 &triangle = meshTriangles[i];
        if (filter && !filter(i)) {
            Entry013e9a00 entry;
            entry.kind = 0;
            entry.points[0] = entry.points[1] = entry.points[2] =
                Vector0145a690(1e9f, 1e9f, 1e9f, 1.0f);
            entry.unknown40 = 0;
            triangles.push(entry);
            continue;
        }
        if (triangle.slots & bits) {
            Entry013e9a00 entry;
            entry.kind = 1;
            for (int k = 0; k < 3; ++k)
                entry.points[k] = Vector0145a690(triangle.corners[k][0], triangle.corners[k][1],
                                                 triangle.corners[k][2], 1.0f);
            entry.unknown40 = 0;
            triangles.push(entry);
        }
    }
    return triangles.size() != 0;
}

/* derived name: the frame of an Object01257180 under a parent frame: its
 * offset (moved by the rotation its record blends toward the target, when it
 * has one) turned by the parent's rotation and placed at its position, the
 * rotation the bone's rotation in the model's skeleton turned by +0x1b0.
 * Called from 6 sites in 5 functions. */
// NONMATCHING: 520 bytes for 520, 100 of 131 lines, registers aside (round 2180D, one compile; its
// copy FUN_01257180 the same). The turned point is placed()'s, as the base's. Left: (1) the frame's
// start: the base reads VECTOR_W before the zero is stored and makes no temporary, as a result no
// one else can see: a function local to its unit that returns the frame by value (cookbook 1713E-4;
// the base writes nothing to rax either), which needs two written calls to stay a function:
// FUN_00feb8b0 and FUN_00fed480; (2) the product keeps a slot of its own (-0x60): product() by
// value.
void FUN_00feaab0(JointFrame013eb0a0 *frame, Object01257180 *self,
                  const JointFrame013eb0a0 &parent) /* derived name */
{
    Rotation rotation;
    rotation.xyzw = reinterpret_cast<const Float4A &>(VECTOR_W);
    Model01257180 *model = self->model;
    FUN_013ce660(&model->skeleton, &rotation, model->bones[self->bone], model->skeleton.poses);
    Float4A position(self->offset30);
    if (self->target230) {
        Record01257180 *record = *self->record240;
        const Vector4Loop &moved =
            blendTo013d43c0(record->blend1a0.current, record->blend1a0.start,
                            self->target230->rotationd0, easedWeight013d43c0(self->time478));
        position.x += moved.v[0];
        position.y += moved.v[1];
        position.z += moved.v[2];
    }
    *frame = JointFrame013eb0a0(Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                                reinterpret_cast<const Float4A &>(VECTOR_W));
    frame->position = placed(parent.position, parent.rotation, position.unaligned());
    Float4A product;
    FUN_013439c0(&product, &rotation.xyzw, &self->rotation1b0);
    frame->rotation = product;
}

/* derived names: three classes that place one joint of the lift each, the
 * joint picked by the slots' argument (config/vtables.derived.base.txt); the
 * other slots are not traced */
struct Object01260be0 { /* derived name */
    u8 unknown0[0x8];
    Joints01260be0 *joints;       /* +0x8 */
    Joint013eb0a0 *root;          /* +0x10 */
    Reference01260be0 *reference; /* +0x18 */
    Contact00ff5660 contacts[2];  /* +0x20 */
    u8 unknown80[0x10];
    int unknown90; /* +0x90 */
};

/* FUN_00fef530: the joint's rotation set to the one looking along the joint's own
 * position, turned by the reference, with its up along the x axis of the
 * target entry the joint selects, relative to the reference */
// NONMATCHING: 184 of 197 lines aligned, 1012 bytes for 1015 (round 2182D). One thing left: the
// address of the pose's rotation is one value kept for the copy and for axisX (`lea r15`, 0xfef650;
// 0xfef709), which also swaps r12 and r15 before it.
void FUN_00fef530(Object01260be0 *self, Object016d5140 *fade, void *, int joint) /* derived name */
{
    EntryIndices00fef530 entries;
    entries.indices[0] = 11;
    entries.indices[1] = 17;
    const JointFrame013eb0a0 reference(self->reference->position, self->reference->rotation);
    const Frame016c1128 pose(posedEntry(fade, entries.indices[joint]).unknown50);
    const Float4 toward =
        turnedInPlace(reference.rotation, self->joints->joints[joint].position.unaligned());
    Vector4Loop rotation;
    _mm_store_ps(rotation.v, VECTOR_W.v);
    const float lengthSquared = toward.x * toward.x + toward.y * toward.y + toward.z * toward.z;
    const float scale =
        lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    const Float4 direction(toward.x * scale, toward.y * scale, toward.z * scale, toward.w);
    const AxisValue01353470 up = axisX(pose.unknown10.xyzw);
    look(rotation, up, direction, 16);
    self->joints->joints[joint].rotation =
        product(Float4A(-reference.rotation.x, -reference.rotation.y, -reference.rotation.z,
                        reference.rotation.w),
                rotation);
}

/* derived names: the search for the goal the joint takes (FUN_00fef930), the
 * joint's frame at the goal (FUN_00feb8b0) and the frame its parent has then
 * (FUN_00fed480); -1 when there is no goal. The arguments not named are handed on
 * and not traced */
int FUN_00fef930(Object01260be0 *self, JointPose00fef530 *poses, Object016d5140 *fade, int joint,
                 void *, Contact00ff5660 **, Object016b85e0 *, void *);
void FUN_00feb8b0(JointFrame013eb0a0 *out, void *, const Joint013eb0a0 *root, Object016d5140 *fade,
                  const void *, int joint);
void FUN_00fed480(JointFrame013eb0a0 *out, Object016d5140 *fade, const JointFrame013eb0a0 *goal);

/* FUN_00ff40a0: the goal looked for, then the joint's rotation set to the one of
 * the root's frame, its up turned down, relative to its parent's at the goal;
 * the goal's index handed back */
// NONMATCHING: 179 of 222 lines aligned, 1108 bytes for 1124 (round 2182D). Left, all of them the
// allocator's places: the guard's address in r13 and loaded again in both arms (0xff43e1, 0xff4442),
// the joint split into r12 and r13 (0xff4105), the poses in rbx.
int FUN_00ff40a0(Object01260be0 *self, JointPose00fef530 *poses, Object016d5140 *fade, int joint,
                 void *a, Contact00ff5660 **contacts, Object016b85e0 *node,
                 void *d) /* derived name */
{
    const int found = FUN_00fef930(self, poses, fade, joint, a, contacts, node, d);
    if (found == -1)
        return found;
    JointFrame013eb0a0 root(Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                            reinterpret_cast<const Float4A &>(VECTOR_W));
    placeAgainst(root, self->root);
    JointFrame013eb0a0 goal;
    FUN_00feb8b0(&goal, self->reference->unknown220, self->root, fade, self->reference->unknown30,
                 joint);
    JointFrame013eb0a0 parent;
    FUN_00fed480(&parent, fade, &goal);
    Vector4Loop &rotation = poses[joint].rotation;
    const Float4A unit(VECTOR_W);
    rotation.set(unit.x, unit.y, unit.z, unit.w);
    const Float4 front = frontAxis(root.rotation);
    const AxisValue01353470 up = axisY(root.rotation);
    const Float4A down(-up.x, -up.y, -up.z, up.w);
    look(rotation, down, front, 1);
    rotation = product(
        Float4A(-parent.rotation.x, -parent.rotation.y, -parent.rotation.z, parent.rotation.w),
        rotation);
    return found;
}

/* derived names: the search for the contact nearest a point (FUN_00fee420) and the
 * joint's frame at the contact kept (FUN_00ff49d0) */
int FUN_00fee420(Object01260be0 *self, const Float4A *offset, Object016d5140 *fade,
                 const Float4A *point, int joint, void *, void *);
JointFrame013eb0a0 FUN_00ff49d0(Object01260be0 *self, Object016d5140 *fade, int joint);

/* FUN_00ff5660: slot 4 of the third class: a node that can be held (its state 2
 * when it has one) and will do for the reference: the contact nearest the
 * target entry the joint selects is kept in the node's space and the joint
 * placed at it; the contact's index, -1 without one */
int FUN_00ff5660(Object01260be0 *self, JointPose00fef530 *poses, Object016d5140 *fade, int joint,
                 void *a, Contact00ff5660 **contacts, Object016b85e0 *node,
                 void *d) /* derived name */
{
    if (!node)
        return -1;
    Component00ff5660 *component = static_cast<Component00ff5660 *>(node->component(D_5946a58));
    if (!component)
        return -1;
    State00ff5660 *state = component->state68;
    if (state && state->state != 2)
        return -1;
    self->unknown90 = state->unknowncc;
    const Reference01260be0 *reference = self->reference;
    if (!reference->asked1e8 ||
        !reference->asked1e8->slot8(node, reference->unknown1c, reference->unknown20))
        return -1;
    EntryIndices00fef530 entries;
    entries.indices[0] = 11;
    entries.indices[1] = 17;
    const FadeTargetEntry013d2490 &entry = posedEntry(fade, entries.indices[joint]);
    const Float4A offset(0.0f, 0.0f, 0.0f, 0.0f);
    Float4A point;
    point = entry.unknown50.unknown0;
    const int found = FUN_00fee420(self, &offset, fade, &point, joint, a, d);
    if (found == -1)
        return -1;
    const Frame016c1128 frame(node->unknown120, node->unknown140);
    const Contact00ff5660 &contact = (*contacts)[found];
    self->contacts[joint].set(pointInto(frame, contact.from), pointInto(frame, contact.to),
                              directionInto(frame, contact.normal));
    poses[joint] = FUN_00ff49d0(self, fade, joint);
    return found;
}

/* FUN_00ff4510: the joint's rotation set to the one of the root's frame, its up
 * turned down, relative to the reference; the target entry the joint selects
 * has its pose made first */
void FUN_00ff4510(Object01260be0 *self, Object016d5140 *fade, void *, int joint) /* derived name */
{
    JointFrame013eb0a0 root(Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                            reinterpret_cast<const Float4A &>(VECTOR_W));
    placeAgainst(root, self->root);
    EntryIndices00fef530 entries;
    entries.indices[0] = 11;
    entries.indices[1] = 17;
    const Float4 reference(self->reference->rotation);
    posedEntry(fade, entries.indices[joint]);
    Vector4Loop rotation;
    _mm_store_ps(rotation.v, VECTOR_W.v);
    const Float4 front = frontAxis(root.rotation);
    const AxisValue01353470 up = axisY(root.rotation);
    const Float4A down(-up.x, -up.y, -up.z, up.w);
    look(rotation, down, front, 1);
    self->joints->joints[joint].rotation =
        product(Float4A(-reference.x, -reference.y, -reference.z, reference.w), rotation);
}

/* derived name: how far a point (by value: the second end's three lanes are
 * read together, before its differences) is under a plane, from the foot of
 * the plane's normal */
static inline float distanceUnder(float footX, float footY, float footZ, float normalX,
                                  float normalY, float normalZ, Float4A point)
{
    const float x = footX - point.x;
    const float y = footY - point.y;
    const float z = footZ - point.z;
    return x * normalX + y * normalY + z * normalZ;
}

/* derived names: where a segment crosses the plane through a point across a
 * normal: the crossing, its w the second end's, and 1; 0 when both ends are
 * on the plane or both on one side of it. The two ends are given by reference:
 * the link passes the first one's lanes in registers. Never inlined (D106): its
 * one call is a call (0xff33ec); no other function holds its body (its 1e-5f
 * at 0x14dbf94 is read here only, 0x1003861); without the mark this build
 * takes it into its caller and emits no copy. */
static NOINLINE int FUN_01003810(Float4A &out, float pointX, float pointY, float pointZ,
                                 float normalX, float normalY, float normalZ, const Float4A &from,
                                 const Float4A &to)
{
    const float height = pointX * normalX + pointY * normalY + pointZ * normalZ;
    const float x = normalX * height;
    const float y = normalY * height;
    const float z = normalZ * height;
    float first = distanceUnder(x, y, z, normalX, normalY, normalZ, from);
    float second = distanceUnder(x, y, z, normalX, normalY, normalZ, to);
    if (fabsf(first) < 1e-5f)
        first = 0.0f;
    if (fabsf(second) < 1e-5f)
        second = 0.0f;
    if (second == 0.0f && first == 0.0f)
        return 0;
    if (!((first >= 0.0f && second <= 0.0f) || (first <= 0.0f && second >= 0.0f)))
        return 0;
    const float part = fabsf(first) / (fabsf(first) + fabsf(second));
    const float alongX = to.x - from.x;
    const float alongY = to.y - from.y;
    const float alongZ = to.z - from.z;
    out.set(from.x + alongX * part, from.y + alongY * part, from.z + alongZ * part, to.w);
    return 1;
}

/* derived name: a point taken into a frame, its lanes read back one by one
 * (0xff334b to 0xff3371) */
static inline Float4 pointLanesInto(const Frame016c1128 &frame, const Float4A &point)
{
    Float4A moved(point[0], point[1], point[2], point[3]);
    const float x = point[0] - frame.unknown0[0];
    const float y = point[1] - frame.unknown0[1];
    const float z = point[2] - frame.unknown0[2];
    moved.x = x;
    moved.y = y;
    moved.z = z;
    FUN_0135b050(&frame.unknown10, &moved);
    return Float4(moved[0], moved[1], moved[2], moved[3]);
}

/* derived name: look (tlg_game_aimslot00fef530.h) into a rotation that is a
 * class without an array (its slot is far from the guard, 0xff3eae: rbp-0x150,
 * where the quaternion read from the matrix is at -0xb0) */
static inline void look(Float4A &rotation, const Float4A &up, const Float4 &toward, int axes)
{
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &up, 0.0f, 0.0f, 0.0f, toward.x, toward.y, toward.z, axes)) {
        Vector4Loop turn;
        matrix.getRotation(turn);
        _mm_store_ps(&rotation.x, turn.vector());
    } else {
        const Float4A unit(VECTOR_W);
        rotation.set(unit.x, unit.y, unit.z, unit.w);
    }
}

/* derived names: a direction turned out of a frame and a point taken out of
 * it, each copied as four plain floats whole (`vmovups` at 0xff3b9a, 0xff3be2
 * and 0xff3c6f) */
static inline Float4 turnedWhole(const Frame016c1128 &frame, const Float4Data &direction)
{
    Float4A turned;
    turned.data() = direction;
    FUN_0134b990(&frame.unknown10.xyzw, &turned);
    return Float4(turned);
}

static inline Float4 placedWhole(const Frame016c1128 &frame, const Float4Data &point)
{
    Float4A moved;
    moved.data() = point;
    FUN_0134b990(&frame.unknown10.xyzw, &moved);
    const float x = moved.x + frame.unknown0.x;
    const float y = moved.y + frame.unknown0.y;
    const float z = moved.z + frame.unknown0.z;
    moved.x = x;
    moved.y = y;
    moved.z = z;
    return Float4(moved);
}

/* derived name: a point's distance from another, squared */
static inline float distanceSquared(const Float4A &a, const Float4 &b)
{
    const float x = a.x - b.x;
    const float y = a.y - b.y;
    const float z = a.z - b.z;
    return x * x + y * y + z * z;
}

/* FUN_00ff2bf0: slot 5: each hand placed on an edge near it. What is asked
 * for the node held has its answer handed to slot 6 for both hands. Then, for
 * each: the edges in reach (all, or the one the hand took last while its
 * weight is up) of the nodes near the hand's target entry are cut by the
 * plane across the y axis through the entry, the crossings kept in the root's
 * space and sorted by x, by z when they span little; the hand takes one end
 * of the row, turned to look along the edge. With no edge the target entry's
 * own frame is taken. */
// NONMATCHING: 4980 bytes for 5293, 865 of 997 instructions aligned with registers and slots masked
// (round 2224D). Left: (1) the edge's direction: the node's position cancels here
// ((p + from) - (p + to)); the base keeps both sums, `to`'s stored back into its slot (0xff3c48);
// (2) the array's growth stands twice in the base (0xff34f2, 0xff379e), the two arms' registers
// differing; here the two are merged after allocation.
void Object00ff18f0::slot5(Object016d5140 *fade) /* derived name */
{
    if (reference->node && reference->asked1e8) {
        Answer00ff2bf0 *answer =
            reference->asked1e8->slot8(reference->node, reference->unknown1c, reference->unknown20);
        if (answer && answer->flags & 1) {
            slot6(fade, answer, 0);
            slot6(fade, answer, 1);
        }
    }
    if (!unknownb0)
        return;
    Frame016c1128 frame;
    placeAgainst(frame, root);
    if (!reference->node)
        return;
    const Frame016c1128 held(reference->position, reference->rotation);
    EntryIndices00fef530 entries;
    entries.indices[0] = 11;
    entries.indices[1] = 17;
    const EntryWeights00ff2bf0 weights(root->weights270->unknown910, root->weights270->unknown948);
    for (int i = 0; i < 2; ++i) {
        Array01343a80<SortEntry00ff2bf0> found;
        found.reserve(4);
        const Frame016c1128 pose(posedEntry(fade, entries.indices[i]).unknown50);
        unsigned first = 0;
        unsigned last = edges.size() - 1;
        int only = 0;
        if (weights.weights[i] > 0.99999f && kept[i] != -1) {
            first = kept[i];
            last = kept[i];
            only = 1;
        }
        Box00ff2bf0 box;
        box.add(pose.unknown0.x, pose.unknown0.y, pose.unknown0.z);
        box.grow(0.2f, 0.1f, 0.2f);
        box.grow(0.2f, 0.1f, 0.2f);
        kept[i] = -1;
        for (unsigned k = first; k < last + 1; ++k) {
            Object016b85e0 *node = static_cast<Object016b85e0 *>(edges.at(k).node.get());
            if (!node)
                continue;
            Component00ff5660 *component =
                static_cast<Component00ff5660 *>(node->componentInLine(D_5946a58));
            if (!component)
                continue;
            const State00ff5660 *state = component->state68;
            if (!state)
                continue;
            if (unknown90 != 2 && (node->unknown120.x + state->low.x > box.high.x ||
                                   node->unknown120.z + state->high.z < box.low.z ||
                                   node->unknown120.z + state->low.z > box.high.z ||
                                   node->unknown120.y + state->high.y < box.low.y ||
                                   node->unknown120.x + state->high.x < box.low.x ||
                                   node->unknown120.y + state->low.y > box.high.y))
                continue;
            const Frame016c1128 place(node->unknown120, node->unknown140);
            const Entry013e9b40 &edge = edges.at(k);
            const Float4 point = pointLanesInto(place, pose.unknown0);
            /* the plane is across VECTOR_Y; the place's own y axis is made and not read
             * (0xff3381) */
            axisY(place.unknown10.xyzw);
            Float4A cut(0.0f, 0.0f, 0.0f, 0.0f);
            const Float4 normal(VECTOR_Y);
            if (FUN_01003810(cut, point.x, point.y, point.z, normal.x, normal.y, normal.z,
                             edge.from, edge.to)) {
                const AxisValue01353470 crossing = pointInto(frame, placed(place, cut));
                found.push(SortEntry00ff2bf0(
                    Vector4Loop(crossing.x, crossing.y, crossing.z, crossing.w), k));
            } else if (only) {
                if (distanceSquared(edge.from, point) < distanceSquared(edge.to, point))
                    cut = edge.from;
                else
                    cut = edge.to;
                const AxisValue01353470 end = pointInto(frame, placed(place, cut));
                found.push(SortEntry00ff2bf0(Vector4Loop(end.x, end.y, end.z, end.w), k));
            }
        }
        if (!found.size()) {
            joints->joints[i] = underRotation(offsetFrom(pose, held.unknown0), held.unknown10);
            continue;
        }
        std::sort(found.begin(), found.end(),
                  [](const SortEntry00ff2bf0 &a, const SortEntry00ff2bf0 &b) {
                      return a.first.v[0] < b.first.v[0];
                  });
        Float4 taken;
        int index;
        if (found.at(found.size() - 1).first.v[0] - found.at(0).first.v[0] < 0.05f) {
            std::sort(found.begin(), found.end(),
                      [](const SortEntry00ff2bf0 &a, const SortEntry00ff2bf0 &b) {
                          return a.first.v[2] < b.first.v[2];
                      });
            taken = found.at(0).first;
            index = found.at(0).second;
        } else if (i) {
            taken = found.at(found.size() - 1).first;
            index = found.at(found.size() - 1).second;
        } else {
            taken = found.at(0).first;
            index = found.at(0).second;
        }
        const Float4 world = placed(frame.unknown0, frame.unknown10.xyzw, taken);
        const AxisValue01353470 position = pointInto(held, Float4A(world));
        joints->joints[i].position.set(position.x, position.y, position.z, position.w);
        const Entry013e9b40 &edge = edges.at(index);
        const Object016b85e0 *node = static_cast<const Object016b85e0 *>(edge.node.get());
        const Frame016c1128 place(node->unknown120, node->unknown140);
        const Float4 from = placedWhole(place, edge.from);
        const Float4 to = placedWhole(place, edge.to);
        turnedWhole(place, edge.normal);
        Float4A rotation;
        _mm_store_ps(&rotation.x, VECTOR_W.v);
        const Float4 along(from.x - to.x, from.y - to.y, from.z - to.z, from.w);
        const float lengthSquared = along.x * along.x + along.y * along.y + along.z * along.z;
        const float scale =
            lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
        const Float4 direction(along.x * scale, along.y * scale, along.z * scale, along.w);
        const AxisValue01353470 front = axisZ(frame.unknown10.xyzw);
        look(rotation, front, direction, 1);
        AxisValue01353470 facing = axisZ(rotation);
        const AxisValue01353470 side = axisX(frame.unknown10.xyzw);
        const float dot = facing.x * side.x + facing.y * side.y + facing.z * side.z;
        if ((i == 0 && dot > 0.0f) || (i == 1 && dot < 0.0f))
            facing = Float4A(-facing.x, -facing.y, -facing.z, facing.w);
        const AxisValue01353470 up = axisY(pose.unknown10.xyzw);
        const Object0020d4b0 turn(up.x, up.y, up.z, facing.x, facing.y, facing.z);
        joints->joints[i].rotation =
            product(product(Float4A(-held.unknown10.xyzw.x, -held.unknown10.xyzw.y,
                                    -held.unknown10.xyzw.z, held.unknown10.xyzw.w),
                            turn.rotation),
                    pose.unknown10.xyzw);
        kept[i] = index;
    }
}
