/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object016d3e80.h"
#include "tlg_game_name.h"
#include "tlg_game_object016bfd90.h"
#include "tlg_game_object016bfe58.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_rows0134b9f0.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_matrix010c25d0.h"

/* derived names: FUN_00f909f0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 8 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c5738[16];
extern const char D_15c5748[27];
extern const char D_15c5763[18];
extern const char D_15c5775[18];
extern const char D_15c5787[18];
extern const char D_15c5799[18];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5acef40(D_15cb5dd, false);
Name D_5acef44(D_15cb5e6, false);
Name D_5acee20(D_15c5738, false);
Name D_5acee24(D_15c5748, false);
Name D_5acee10(D_15c5763, false);
Name D_5acee14(D_15c5775, false);
Name D_5acee18(D_15c5787, false);
Name D_5acee1c(D_15c5799, false);

/* FUN_013dc290 */
template void Array05943280<FadeEntry00f909f0>::resize(unsigned);

/* derived name: this file's copy of FUN_013d4610 (func_00f6d1a0.cpp) */
void Object016d3e80::slot2()
{
    state = 1;
    FadeTarget013d2490 *target = owner->target;
    for (int i = 0; i < target->count; ++i) {
        FadeEntry013d2490 &entry = entries.at(i);
        entry.unknown50 = model->skeleton.poses[target->unknown28[i]].rotation;
        makeWPositive(entry.unknown50.v);
        setLanes(entry.unknown60, VECTOR_W);
    }
}

/* derived name: this file's copy of FUN_013d2570 (func_00f509e0.cpp) */
void Object016d3e80::slot6()
{
    if (state != 0 && unknown6c != 0 && FUN_013daa40() != 0) {
        FadeTarget013d2490 *target = owner->target;
        for (int i = 0; i < target->count; ++i)
            takePose(target->entries[i].unknown70, model, target->unknown28[i]);
    }
}

/* derived name: the class whose vtable is at 0x16d3ec8 (config/vtables.derived.base.txt),
 * whose slot 1 calls FUN_013dba10 */
class Object016d3ec8 : public FadeRig013d1440 /* derived name */
{
  public:
    Object016d3ec8(FadeModel013d4610 *model, FadeTarget013d2490 *target);
    FadeElement016d7b30 *findElement(const int *id);
    void slot1(void *argument);
    ~Object016d3ec8();

    int unknown48; /* +0x48: zero from the constructor, after the vptr */
};

/* FUN_013da210: each of the target's entries takes the length of its pose's
 * position, then the target's index of its bone's parent (the count for a
 * root, -1 for a parent the target lacks) */
Object016d3ec8::Object016d3ec8(FadeModel013d4610 *model, FadeTarget013d2490 *target)
    : FadeRig013d1440(model, target), unknown48(0)
{
    const int count = target->count;
    for (int i = 0; i < count; ++i) {
        const Vec4 &position = this->model->pose(target->unknown28[i]).position.v;
        const float x = lane(position, 0);
        const float y = lane(position, 1);
        const float z = lane(position, 2);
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

/* FUN_013dbbd0 (the executable's base-object destructor, folded into the
 * complete one here; its complete one, a jump to it, is FUN_013dbbc0): each
 * element deleted and its slot cleared, then the array emptied, before the
 * base class's destructor releases its block */
Object016d3ec8::~Object016d3ec8()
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
void FUN_013dba10(Object016d3ec8 *self) /* derived name */
{
    FadeTarget013d2490 *target = self->target;
    for (int i = 0; i < target->count; ++i) {
        FadeTargetEntry013d2490 &entry = target->entries[i];
        FadeModel013d4610 *model = self->model;
        const int index = target->unknown28[i];
        FUN_013ce2d0(&model->skeleton, &entry.unknown50, index, model->skeleton.poses);
        FUN_013ce660(&model->skeleton, &entry.unknown60, index, model->skeleton.poses);
        takePose(entry.unknown70, self->model, target->unknown28[i]);
    }
}

/* derived name: the name the object is made under (9 characters) */
extern const char D_15c5706[10];

/* derived name: the complete constructor (called by the creator
 * FUN_00f865c0): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the fields after the part, then the name set and the pointers
 * after it cleared (FUN_00f6f220's form) */
Object016bfd90::Object016bfd90(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1c0(0), unknown1c4(1.0f), unknown1c8(1.0f),
      unknown1cc(0), count298(4)
{
    unknown1d4 = false;
    unknown1d8 = -1;
    unknown1dc = -1;
    active1e0 = 0;
    unknown1e4 = 0;
    name1d0 = Name(D_15c5706, false);
    registry = 0;
    unknown200 = 0;
    unknown208 = 0;
}

/* derived name: a member of Object016bfe58 set back (tlg_game_object016bfe58.h),
 * each axis copied lane by lane from this file's VECTOR_W */
inline void Collection013dc4f0::reset()
{
    unknown330 = 0;
    pair340.set(_mm_setzero_ps(), Float4(VECTOR_W));
    pair370.set(_mm_setzero_ps(), Float4(VECTOR_W));
    unknown360 = 0;
    pair390.set(_mm_setzero_ps(), Float4(VECTOR_W));
    unknown3d0 = 0;
    unknown3d4 = 0.0f;
    unknown10.reset(1, 2);
}

/* FUN_013dc0d0: slot 2, the base's run first, then each of the four members
 * reset and the reference emptied */
void Object016bfe58::slot2()
{
    Object016d3e80::slot2();
    for (int i = 0; i < 4; ++i)
        collections[i].reset();
    held1008.clear();
}

/* derived name: a turn toward a direction (func_00315310.cpp) */
Float4A FUN_00315840(const Float4Data &point, float x, float y, float z); /* derived name */

/* derived names: what the pointer at +0x1b8 of a Placer013da610 leads to
 * at +0x28: a frame at +0x120 */
struct Holder013da610 { /* derived name */
    u8 unknown0[0x120];
    Float4A position; /* +0x120 */
    u8 unknown130[0x10];
    Float4A rotation; /* +0x140 */
};

struct Owner013da610 { /* derived name */
    u8 unknown0[0x28];
    Holder013da610 *holder; /* +0x28 */
};

/* derived names: FUN_013da610's object: how it is placed (+0x0), and the
 * frames each way reads */
struct Placer013da610 { /* derived name */
    int mode;           /* +0x0: 3 its own frame, 2 a turn toward +0x200, 1 the owner's */
    u8 unknown4[0x1b4];
    Owner013da610 *owner; /* +0x1b8 */
    u8 unknown1c0[0x20];
    Float4A position1e0; /* +0x1e0 */
    Float4A turn1f0;     /* +0x1f0 */
    Float4 direction200; /* +0x200 */
    u8 unknown210[0xc0];
    Float4A position2d0; /* +0x2d0 */
    Float4A rotation2e0; /* +0x2e0 */
};

/* derived name: the frame of a Placer013da610: its own (mode 3), or its
 * offset at +0x2d0 placed under a frame chosen by the mode (w 1) and its
 * rotation at +0x2e0 turned by that frame's. Called from 7 sites. */
// NONMATCHING: 519 bytes for 538, 20/109 (83/109 aligned; round 1832F, one compile). Left: (1) the
// mode's tests: the base tests 2 before 1 (0x13da66b, 0x13da6ce), here the two tests are one
// switch that tests 1 first; (2) mode 2 hands FUN_00315840 a 16-byte aligned copy of +0x1f0
// (`vmovaps` to -0x80, 0x13da6b0), here the member itself; (3) the frame's slots (-0xa0/-0x90).
void FUN_013da610(const Placer013da610 *self, JointFrame013eb0a0 *out) /* derived name */
{
    if (self->mode == 3) {
        out->position = self->position2d0;
        out->rotation = self->rotation2e0;
        return;
    }
    JointFrame013eb0a0 frame(Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                             reinterpret_cast<const Float4A &>(VECTOR_W));
    if (self->mode == 2) {
        frame.position = self->position1e0;
        frame.rotation = FUN_00315840(self->turn1f0, self->direction200.x, self->direction200.y,
                                      self->direction200.z);
    } else if (self->mode == 1) {
        const Holder013da610 *holder = self->owner->holder;
        frame.position = holder->position;
        frame.rotation = holder->rotation;
    } else {
        frame.position = Float4A(VECTOR_W);
        frame.rotation = Float4A(VECTOR_W);
    }
    Rows0134b9f0 rows;
    FUN_0134b9f0(&rows, frame.rotation);
    const Float4A &offset = self->position2d0;
    out->position.set(rows.rows[0].x * offset.x + rows.rows[1].x * offset.y +
                          rows.rows[2].x * offset.z + frame.position.x,
                      rows.rows[0].y * offset.x + rows.rows[1].y * offset.y +
                          rows.rows[2].y * offset.z + frame.position.y,
                      rows.rows[0].z * offset.x + rows.rows[1].z * offset.y +
                          rows.rows[2].z * offset.z + frame.position.z,
                      1.0f);
    Float4A rotation;
    FUN_013439c0(&rotation, &frame.rotation, &self->rotation2e0);
    out->rotation = rotation;
}

/* derived name: the z axis of a rotation (FUN_0134b910, func_00315310.cpp) */
void FUN_0134b910(Float4 *out, const Float4A *rotation);
/* derived name: a rotation's quaternion from its matrix */
void FUN_013cee80(Float4A *rotation, const Matrix010c25d0 *matrix);

/* derived name: the z axis as a by-value getter's temporary, as axisX: the
 * axis copied out of FUN_0134b910's slot as two qwords (0xf8fa84) and the
 * slot shared with the x axis's (rbp-0x70 for both, 0xf8f9c4, 0xf8fa15) */
static inline AxisValue01353470 axisZ(const Float4A &rotation) /* derived name */
{
    AxisValue01353470 axis;
    FUN_0134b910(reinterpret_cast<Float4 *>(&axis), &rotation);
    return axis;
}

/* derived name: the rotation that looks along the direction with its up
 * toward `up` (FUN_00f52470's matrix read back as a quaternion, w not
 * negative), or this file's VECTOR_W when the matrix cannot be made. Its
 * matrix shares the getters' slot (rbp-0x70 at 0xf8fa1e and 0xf8fb31): a
 * local of its own scope; three sites, one tail (0xf8fb24) */
static inline void lookAlong(Float4A &rotation, const Float4A &up, int axes,
                             const Float4 &direction) /* derived name */
{
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &up, axes, 0.0f, 0.0f, 0.0f, direction.x, direction.y, direction.z)) {
        Float4A q;
        FUN_013cee80(&q, &matrix);
        makeWPositive(q);
        rotation = q;
    } else {
        const Float4A unit(VECTOR_W);
        rotation.set(unit.x, unit.y, unit.z, unit.w);
    }
}

/* derived names: FUN_00f8f970 (called by FUN_00f8d0c0): `out` put at the
 * point and turned to look along the direction, its up the z axis of the
 * other frame's rotation, or with mode 1 of the frame's (its x axis when the
 * z axis is within 60 degrees of the direction: |dot| > 0.5, 0x14db210) */
// NONMATCHING: 700 bytes for 707 single-unit (round 1834F, 3 compiles): every block, call, slot (the three
// ups at rbp-0xa0, -0xb0, -0xc0, the getters' temporaries sharing the matrix's -0x70) and the tail merge
// are the base's. Left: each 16-byte copy as two qword halves loads its second half after the first
// half's two stores in the base (`mov rax, [rbp-0x68]` at 0xf8fa4a; the fallback's at 0xf8fbfa) where
// this build loads both first, and with it branch 1's zeroes and axes count (0xf8fa29) scheduled before
// its stores in the base and merged into the shared tail here
void FUN_00f8f970(JointFrame013eb0a0 *out, int mode, const Float4A *position,
                  const Float4 *direction, const JointFrame013eb0a0 *other,
                  const JointFrame013eb0a0 *frame) /* derived name */
{
    out->rotation = reinterpret_cast<const Float4A &>(VECTOR_W);
    out->position = *position;
    if (mode == 1) {
        const AxisValue01353470 front = axisZ(frame->rotation);
        if (fabsf(front.f[0] * direction->x + front.f[1] * direction->y +
                  front.f[2] * direction->z) > 0.5f) {
            const AxisValue01353470 axis = axisX(frame->rotation);
            lookAlong(out->rotation, Float4A(axis.f[0], axis.f[1], axis.f[2], axis.f[3]), 0x10,
                      *direction);
        } else {
            const AxisValue01353470 axis = axisZ(frame->rotation);
            lookAlong(out->rotation, Float4A(axis.f[0], axis.f[1], axis.f[2], axis.f[3]), 0x12,
                      *direction);
        }
    } else {
        const AxisValue01353470 axis = axisZ(other->rotation);
        lookAlong(out->rotation, Float4A(axis.f[0], axis.f[1], axis.f[2], axis.f[3]), 0x12,
                  *direction);
    }
}
