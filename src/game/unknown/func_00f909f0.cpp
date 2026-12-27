/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object016d3e80.h"
#include "tlg_game_name.h"
#include "tlg_game_object016bfd90.h"
#include "tlg_game_object016bfe58.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_game_inverseofframe.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_query013da830.h"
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
        entry.unknown50 = model->poses[target->unknown28[i]].transform.rotation.xyzw;
        makeWPositive(entry.unknown50);
        setLanes(entry.unknown60, VECTOR_W);
    }
}

/* derived name: this file's copy of FUN_013d2570 (func_00f509e0.cpp) */
void Object016d3e80::slot6()
{
    if (state != 0 && unknown6c != 0 && FUN_013daa40() != 0) {
        FadeTarget013d2490 *target = owner->target;
        for (int i = 0; i < target->count; ++i)
            takePose(target->entries[i].unknown70, *model, target->unknown28[i]);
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
        const Float4A &position = this->model->pose(target->unknown28[i]).position;
        const float x = position.x;
        const float y = position.y;
        const float z = position.z;
        this->target->entries[i].length = sqrtf(x * x + y * y + z * z);
    }
    for (int i = 0; i < count; ++i) {
        const int parent = this->model->bone(target->unknown28[i])->parentIndex;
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
        model->FUN_013ce2d0(&entry.unknown50.unknown0, index, model->poses);
        model->FUN_013ce660(&entry.unknown50.unknown10, index, model->poses);
        takePose(entry.unknown70, *self->model, target->unknown28[i]);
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

/* derived name: the frame the results are placed by: their own (mode 3), or its
 * offset at +0x2d0 placed under a frame chosen by the mode (w 1) and its
 * rotation at +0x2e0 turned by that frame's. Called from 7 sites. */
void Results013da830::FUN_013da610(Frame016c1128 &out) const
{
    if (mode == 3) {
        out.unknown0 = frame2d0.unknown0;
        out.unknown10.xyzw = frame2d0.unknown10.xyzw;
        return;
    }
    const JointFrame013eb0a0 frame = queryFrame(*this, set.records130[1]);
    Rows0134b9f0 rows;
    FUN_0134b9f0(&rows, frame.rotation);
    const Float4A &offset = frame2d0.unknown0;
    out.unknown0.set(frame.position.x + (rows.rows[0].x * offset.x + rows.rows[1].x * offset.y +
                                         rows.rows[2].x * offset.z),
                     frame.position.y + (rows.rows[0].y * offset.x + rows.rows[1].y * offset.y +
                                         rows.rows[2].y * offset.z),
                     frame.position.z + (rows.rows[0].z * offset.x + rows.rows[1].z * offset.y +
                                         rows.rows[2].z * offset.z),
                     1.0f);
    out.unknown10.xyzw = product(frame.rotation, frame2d0.unknown10.xyzw);
}

/* derived name: the results begun from a hit: the mode kept and the hit put into the set (0xf91532, 0xf9153c), the point
 * and the rotation given taken into the space of the frame the hit is placed by (the frame as a matrix, 0xf91630, its
 * inverse, 0xf91635 to 0xf91aa0, the point through it, 0xf91aa4 to 0xf91b56, the rotation behind the frame's conjugate,
 * 0xf91b60 to 0xf91bbc), kept as the frame found last (0xf91bd2 to 0xf91bf7), nothing moved yet (0xf91bff to 0xf91c45),
 * and the set brought up to date (0xf91c4b) */
// NONMATCHING: 1,913 bytes for 1,912, 351 instructions for 349, 66 equal with their registers (round 2768B, in a mini).
// The calls and their order, the head to 0xf91630 and the tail from 0xf91b60 are the base's; the determinant's size is taken
// by a comparison as there (0xf917b9 to 0xf917ca). Left: the determinant's first three products, summed from the third here
// and from the first in the base (0xf91767 to 0xf9179f); the inverse's rows 1 to 3, two vectors of four in the base
// (0xf918b2 to 0xf91a14), one here; the unit's axes read as floats (0xf91a38 to 0xf91a9a).
void FUN_00f91500(Results013da830 *results, const Result013685a0 *hit, const Float4A *from,
                  const Float4A *to, int mode) /* derived name */
{
    results->mode = mode;
    results->set.FUN_002155f0(*hit);
    const JointFrame013eb0a0 frame = queryFrame(*results, *hit);
    Rows0134b9f0 rows;
    FUN_0134b9f0(&rows, frame.rotation);
    Matrix01343ce0 placed;
    /* the place first, then the three turned rows: the product with its x is the determinant's last, taken from the
     * other three both ways (0xf917b4 to 0xf917bd) */
    placed.rows[3].set(frame.position.x, frame.position.y, frame.position.z, rows.rows[3].w);
    placed.rows[0] = rows.rows[0];
    placed.rows[1] = rows.rows[1];
    placed.rows[2] = rows.rows[2];
    const Matrix01343ce0 back = inverseOfFrame(placed);
    results->frame2d0.unknown0.set(from->x * back.rows[0].x + from->y * back.rows[1].x +
                                       from->z * back.rows[2].x + back.rows[3].x,
                                   from->x * back.rows[0].y + from->y * back.rows[1].y +
                                       from->z * back.rows[2].y + back.rows[3].y,
                                   from->x * back.rows[0].z + from->y * back.rows[1].z +
                                       from->z * back.rows[2].z + back.rows[3].z,
                                   1.0f);
    results->frame2d0.unknown10.xyzw = product(
        Float4A(-frame.rotation.x, -frame.rotation.y, -frame.rotation.z, frame.rotation.w), *to);
    results->last2f0 = Frame016c1128(*from, *to);
    const Float4A still(VECTOR_W);
    results->moved310.unknown0 = still;
    results->moved310.unknown10.xyzw = still;
    results->set.FUN_00216780();
}

/* derived name: a rotation made unit length, or this file's VECTOR_W when it is
 * too short to scale (0x13da51c to 0x13da5b4: z and w read after the first
 * two squares) */
static inline Float4A normalized(const Float4A &q) /* derived name */
{
    const float lengthSquared = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
    if (lengthSquared > VECTOR_EPSILON_SQ_VALUE) {
        const float scale = 1.0f / sqrtf(lengthSquared);
        return Float4A(q.x * scale, q.y * scale, q.z * scale, q.w * scale);
    }
    return Float4A(VECTOR_W);
}

/* derived name: the results placed again when a query places them (mode 1 or
 * 2): the set brought up to date with the query's own point, the frame found
 * again, and what it moved by since the last one kept beside it: 1 when it
 * was, 0 when there is nothing to place */
int Results013da830::FUN_013da3f0()
{
    if (mode != 1 && mode != 2)
        return 0;
    set.FUN_00216780();
    if (!set.unknown8)
        return 0;
    Float4A point;
    point = set.records130[1].point;
    set.FUN_002160f0(point, point);
    Frame016c1128 frame;
    FUN_013da610(frame);
    moved310.unknown0 =
        Float4A(frame.unknown0.x - last2f0.unknown0.x, frame.unknown0.y - last2f0.unknown0.y,
                frame.unknown0.z - last2f0.unknown0.z, frame.unknown0.w);
    const Quaternion back(-last2f0.unknown10.xyzw.x, -last2f0.unknown10.xyzw.y,
                          -last2f0.unknown10.xyzw.z, last2f0.unknown10.xyzw.w);
    const Quaternion turned = product(frame.unknown10, back);
    moved310.unknown10.xyzw = normalized(turned.xyzw);
    last2f0 = frame;
    return 1;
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
    if (FUN_00f52470(&matrix, &up, 0.0f, 0.0f, 0.0f, direction.x, direction.y, direction.z, axes)) {
        Float4A q;
        FUN_013cee80(&q.x, &matrix);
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
// NONMATCHING: 145/155, 707 bytes = 707 single-unit (round 2024C): every block, call, slot (the
// three ups at rbp-0xa0, -0xb0, -0xc0, each the getter's returned object itself, copied lane by
// lane with its second qword read after the first two stores, 0xf8fa4a; the getters' own
// temporaries sharing the matrix's -0x70) and the tail merge are the base's. Left: the tail's
// makeWPositive: the base loads the rotation whole, takes w, negates and makes the first compare
// before it loads VECTOR_ZERO's other three lanes (0xf8fb48..0xf8fb79); this build loads the three
// lanes first
void FUN_00f8f970(JointFrame013eb0a0 *out, int mode, const Float4A *position,
                  const Float4 *direction, const JointFrame013eb0a0 *other,
                  const JointFrame013eb0a0 *frame) /* derived name */
{
    out->rotation = reinterpret_cast<const Float4A &>(VECTOR_W);
    out->position = *position;
    if (mode == 1) {
        const AxisValue01353470 front = axisZ(frame->rotation);
        if (fabsf(front.x * direction->x + front.y * direction->y + front.z * direction->z) >
            0.5f) {
            lookAlong(out->rotation, axisX(frame->rotation), 0x10, *direction);
        } else {
            lookAlong(out->rotation, axisZ(frame->rotation), 0x12, *direction);
        }
    } else {
        lookAlong(out->rotation, axisZ(other->rotation), 0x12, *direction);
    }
}
