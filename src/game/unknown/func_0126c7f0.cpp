/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object016d7840.h"
#include "tlg_game_object016d7510.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016c25a0.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_game_axes01000aa0.h"
#include "tlg_game_object01481650.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_object016d5140.h"
#include "tlg_game_blend013d43c0.h"

/* derived names: FUN_0126c7f0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt) that the fade entries' resize reads.
 * Then, in declaration order, 35 names from strings, each registered with
 * Name's destructor (0x1331800), and a list, destroyed by the array
 * destructor the compiler writes for it (0x1270590). What reads them is not
 * traced. */

/* an entry of 8 bytes, the name first: the initializer stores the name
 * only, and the destructor releases the name only (the second word not
 * traced) */
struct Entry0126c7f0 { /* derived name */

    template <size_t N> Entry0126c7f0(const char (&string)[N], bool add = true) : name(string, add)
    {
    }

    Name name;    /* +0x0 */
    u32 unknown4; /* +0x4 */
};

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

Name D_5ad7e70(D_15cb5dd, false);
Name D_5ad7e74(D_15cb5e6, false);
Name D_5ad7d84;
Name D_5ad7cac(D_15c9d74, false);
Name D_5ad7ce0(D_15c9d82, false);
Name D_5ad7cd4(D_15c9d8b, false);
Name D_5ad7cd8(D_15c9d96, false);
Name D_5ad7cdc(D_15ca1f0, false);
Name D_5ad7d38(D_15c9da1, false);
Name D_5ad7ca4(D_15c9da8, false);
Name D_5ad7ca0(D_15c9dae, false);
Name D_5ad7ca8(D_15c9db3, false);
Name D_5ad7d3c(D_15c9dbe, false);
Name D_5ad7d40(D_15c9dc9, false);
Name D_5ad7d44(D_15c9dce, false);
Name D_5ad7d48(D_15c9dd8, false);
Name D_5ad7d4c(D_15c9de3, false);
Name D_5ad7d50(D_15c9dee, false);
Name D_5ad7d54(D_15c9df4, false);
Name D_5ad7e78(D_15c9df8, false);
Name D_5ad7d58(D_15c9e04, false);
Name D_5ad7d5c(D_15c9e0e, false);
Name D_5ad7d64(D_15c9e20, false);
Name D_5ad7d60(D_15c9e26, false);
Name D_5ad7e7c(D_15c9e32, false);
Name D_5ad7d34(D_15c9e3e, false);
Name D_5ad7d20(D_15c9e58, false);
Name D_5ad7d24(D_15c9e68, false);
Name D_5ad7d28(D_15c9e79, false);
Name D_5ad7d2c(D_15c9e8a, false);
Name D_5ad7d30(D_15c9e9b, false);
Name D_5ad7c9c(D_15c9eab, false);
Name D_5ad7e80(D_15c9eba, false);
Name D_5ad7e84(D_15c9ec9, false);
Name D_5ad7e88(D_15c9cfb, false);

static Entry0126c7f0 D_5ad7cc0[] = {D_15c9ed8, D_15c9ede, D_15c9ee5};

/* FUN_01480670 */
template void Array05943280<FadeEntry0126c7f0>::resize(unsigned);

/* FUN_01262f00 and FUN_01264e10: two fading states of this file, each built
 * on the base in line under its own name, the temporary released after the
 * entries are sized and before the class's vptr store, each keeping its own
 * word of the model (as func_01000ba0.cpp's three) */
Object016c2870::Object016c2870(FadeModel013d4610 *model, FadeOwner013d2490 *owner)
    : Object016d7840(model, owner, Name("MoveItemStage"), &model->unknown1e4[0])
{
}

Object016c28b8::Object016c28b8(FadeModel013d4610 *model, FadeOwner013d2490 *owner)
    : Object016d7840(model, owner, Name("LiftStage"), &model->unknown1e4[1])
{
    names78 = new GoalNames012561a0;
}

/* derived name: this file's copy of FUN_013d4610 (func_00f6d1a0.cpp) */
void Object016d7840::slot2()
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

/* derived name: slot 2 of a vtable of this file (jointFrame, as FUN_013eb0a0
 * in func_01000ba0.cpp) */
JointFrame013eb0a0 FUN_01480ed0(void *self, const Joint013eb0a0 *joint) /* derived name */
{
    return jointFrame(joint);
}

/* derived name: slot 2 of a vtable of this file (jointFrame, as FUN_013eb0a0
 * in func_01000ba0.cpp) */
JointFrame013eb0a0 FUN_01481320(void *self, const Joint013eb0a0 *joint) /* derived name */
{
    return jointFrame(joint);
}

/* derived name: slot 2 of a vtable of this file (jointFrame, as FUN_013eb0a0
 * in func_01000ba0.cpp) */
JointFrame013eb0a0 FUN_01481470(void *self, const Joint013eb0a0 *joint) /* derived name */
{
    return jointFrame(joint);
}

/* derived name: a virtual method of this file (nodeFrame) */
JointFrame013eb0a0 FUN_01481020(const Placed013eb210 *self) /* derived name */
{
    return nodeFrame(self);
}

/* Slot 2 of Object016d7510: the subject's target's position and the node's
 * rotation, or zero and this file's VECTOR_W without a target */
JointFrame013eb0a0 Object016d7510::slot2(const Subject01480e70 *subject)
{
    if (subject->target) {
        JointFrame013eb0a0 frame;
        frame.position = subject->target->position;
        frame.rotation = node.get()->unknown140;
        return frame;
    }
    return JointFrame013eb0a0::identity();
}

/* derived name: this file's copy of FUN_013d2570 (func_00f509e0.cpp) */
void Object016d7840::slot6()
{
    if (state != 0 && unknown6c != 0 && FUN_01481a90() != 0) {
        FadeTarget013d2490 *target = owner->target;
        for (int i = 0; i < target->count; ++i)
            takePose(target->entries[i].unknown70, model, target->unknown28[i]);
    }
}

/* derived name: the class whose vtable is at 0x16d7888 (config/vtables.derived.base.txt),
 * whose slot 1 calls FUN_01482a60 */
class Object016d7888 : public FadeRig013d1440 /* derived name */
{
  public:
    Object016d7888(FadeModel013d4610 *model, FadeTarget013d2490 *target);
    FadeElement016d7b30 *findElement(const int *id);
    void slot1(void *argument);
    ~Object016d7888();

    int unknown48; /* +0x48: zero from the constructor, after the vptr */
};

/* FUN_0147f600: each of the target's entries takes the length of its pose's
 * position, then the target's index of its bone's parent (the count for a
 * root, -1 for a parent the target lacks) */
Object016d7888::Object016d7888(FadeModel013d4610 *model, FadeTarget013d2490 *target)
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

/* FUN_01482c20 (the executable's base-object destructor, folded into the
 * complete one here; its complete one, a jump to it, is FUN_01482c10): each
 * element deleted and its slot cleared, then the array emptied, before the
 * base class's destructor releases its block */
Object016d7888::~Object016d7888()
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
void FUN_01482a60(Object016d7888 *self) /* derived name */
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

/* FUN_0126c6f0: slot 2 of the class, with this file's axes */
Axes01000aa0 Object01481650::slot2() const
{
    return Axes01000aa0::make();
}

/* derived name: the name the object is made under (13 characters) */
extern const char D_15c9c79[14];

/* derived name: the complete constructor (called by the creator
 * FUN_0124e680): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the fields after the part, then the name set and the pointers
 * after it cleared (FUN_00f6f220's form); Object00c1b7f0's constructor is
 * defined in its own unit and the arrays' owner index read through
 * currentHeapIndex(), so the floats from +0x1e4 split as the base's 4 + 8 + 1
 * (cookbook 13680) */
Object016c25a0::Object016c25a0(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1d8(0), unknown1e4(1.0f), unknown1e8(1.0f),
      unknown1ec(1.0f), unknown1f0(45.0f), unknown1f4(90.0f), unknown1f8(120.0f), unknown1fc(45.0f),
      unknown200(45.0f), unknown204(0.0f), unknown208(20.0f), unknown20c(40.0f), unknown210(45.0f),
      unknown214(45.0f), unknown218(0), unknown21c(0), unknown220(0)
{
    unknown228 = false;
    unknown22c = -1;
    unknown230 = -1;
    active234 = 0;
    unknown238 = 0;
    name224 = Name(D_15c9c79, false);
    registry = 0;
    unknown258 = 0;
    unknown260 = 0;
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

/* derived name: slot 6: the joint's rotation set to the one that turns the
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
void FUN_01260be0(Object01260be0 *self, Object016d5140 *fade, void *unused, int joint)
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
    const Float4A down(-up.x, -up.y, -up.z, -up.w);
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

/* derived names: a slot of the class whose vtable's address point 0x16c29c8
 * FUN_0126a510 stores (config/vtables.derived.base.txt), its pointer at
 * 0x16c29e8, taking the same four arguments as FUN_01262590 of
 * leaf_01262530.cpp: the segment of its second argument (+0x10 to +0x20, w
 * the end's) turned by the rotation at +0x10 of its fourth through
 * FUN_0134b990, normalized, and its y lane (this file's VECTOR_Y, all three
 * lanes multiplied) tested against the cosine of a quarter pi held in a
 * function-local static (D_5ad7d70, its guard at 0x5ad7d68, the cosine from
 * the C library's kernel at run time, 0x12626f2): whether the turned segment
 * is at least 45 degrees off the y axis. The object and the third argument
 * are not read; the types are not traced. */
// NONMATCHING: 64/75, 332 bytes as the base (round 1874S). The point is read once by value (x, y, z
// loaded in turn after the call, 0x1262647..0x1262650) and every instruction is in the base's order;
// only the registers differ: here x, y, z take xmm1, xmm2, xmm0 and the cosine's last add writes z's
// register (`vaddss xmm0, xmm1, xmm0`), the base x, y, z in xmm0, xmm1, xmm2 and the last add into the
// first sum's (0x12626bf `vaddss xmm0, xmm0, xmm2`): the greedy allocator's choice for the value
// hinted to xmm0. Read through a reference (71/75 under the 2026-12-13 compiler) z is loaded after
// the first add, where the base loads all three first.
struct Segment012625f0 { /* derived name */
    u8 unknown0[0x10];
    Float4 start; /* +0x10 */
    Float4 end;   /* +0x20 */
};

struct Holder012625f0 { /* derived name */
    u8 unknown0[0x10];
    Float4A rotation; /* +0x10 */
};

class Object016c29c8; /* derived name */

int FUN_012625f0(Object016c29c8 *, const Segment012625f0 *segment, void *,
                 const Holder012625f0 *holder) /* derived name */
{
    Float4A direction(segment->end.x - segment->start.x, segment->end.y - segment->start.y,
                      segment->end.z - segment->start.z, segment->end.w);
    const Float4A turned = *FUN_0134b990(&holder->rotation, &direction);
    const float lengthSquared = turned.x * turned.x + turned.y * turned.y + turned.z * turned.z;
    const float scale = lengthSquared - 1e-10f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    const Vec4 &up = VECTOR_Y.v;
    const float cosine =
        (turned.x * lane(up, 0) + turned.y * lane(up, 1) + turned.z * lane(up, 2)) * scale;
    static const float D_5ad7d70 = cos(0.785398185f);
    return fabsf(cosine) <= D_5ad7d70;
}

/* derived names: the record FUN_01257180's holder points to: a rotation
 * blended from +0x1a0 toward a target into +0x1b0 */
struct Record01257180 { /* derived name */
    u8 unknown0[0x1a0];
    Blend013d43c0<Vector4Loop> blend1a0; /* +0x1a0 */
};

/* derived names: the target an Object01257180 blends toward (+0x230) */
struct Target01257180 { /* derived name */
    u8 unknown0[0xd0];
    Vector4Loop rotationd0; /* +0xd0 */
};

/* derived names: the model an Object01257180 reads its bone from: the
 * skeleton at +0x40 and the bones' indices at +0x2a0 */
struct Model01257180 { /* derived name */
    u8 unknown0[0x40];
    FadeSkeleton013ce2d0 skeleton; /* +0x40 */
    u8 unknown148[0x2a0 - 0x40 - sizeof(FadeSkeleton013ce2d0)];
    const int *bones; /* +0x2a0 */
};

/* derived names: the object of FUN_01257180 */
struct Object01257180 { /* derived name */
    u8 unknown0[0x10];
    Model01257180 *model; /* +0x10 */
    int bone;             /* +0x18 */
    u8 unknown1c[0x14];
    Float4A offset30; /* +0x30 */
    u8 unknown40[0x1b0 - 0x40];
    Float4A rotation1b0; /* +0x1b0 */
    u8 unknown1c0[0x230 - 0x1c0];
    Target01257180 *target230; /* +0x230 */
    u8 unknown238[0x8];
    Record01257180 **record240; /* +0x240 */
    u8 unknown248[0x478 - 0x248];
    float time478; /* +0x478: the blend's time */
};

/* derived name: the frame of an Object01257180 under a parent frame: its
 * offset (moved by the rotation its record blends toward the target, when it
 * has one) turned by the parent's rotation and placed at its position, the
 * rotation the bone's rotation in the model's skeleton turned by +0x1b0.
 * Called from 6 sites in 5 functions. */
// NONMATCHING: 520 bytes for 520, 66/118 (round 1832F, 6 compiles). The offset is a local of its own
// (its lanes integer phis through the blend, 0x12571de..0x12572c4, as the base), the turned point
// another, the frame set in place (no return value: no `mov rax`). Left: (1) the turned point's slot
// is the frame's first (-0x40) above the rotation (-0x50): an inlined callee's local (cookbook 16021),
// not found; the registers of the blend arm follow from it; (2) the sums after FUN_0134b990 fold the
// turned lanes and load the parent's (0x12572fd); (3) the w copied after the three frame stores
// (0x125734c).
void FUN_01257180(JointFrame013eb0a0 *frame, Object01257180 *self,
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
    Float4A turned(position);
    frame->position.set(0.0f, 0.0f, 0.0f, 0.0f);
    frame->rotation = reinterpret_cast<const Float4A &>(VECTOR_W);
    FUN_0134b990(&parent.rotation, &turned);
    const float x = parent.position.x + turned.x;
    const float y = parent.position.y + turned.y;
    const float z = parent.position.z + turned.z;
    turned.x = x;
    turned.y = y;
    turned.z = z;
    frame->position.set(turned.x, turned.y, turned.z, turned.w);
    Float4A product;
    FUN_013439c0(&product, &rotation.xyzw, &self->rotation1b0);
    frame->rotation = product;
}
