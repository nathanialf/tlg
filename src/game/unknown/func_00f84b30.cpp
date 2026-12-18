/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_object016bfba8.h"
#include "tlg_game_object016d3d88.h"
#include "tlg_game_object016d3e10.h"
#include "tlg_game_name.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_simd.h"

/* derived names: FUN_00f84b30 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 5 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c5687[10];
extern const char D_15c5691[17];
extern const char D_15c56a2[22];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5aceda0(D_15cb5dd, false);
Name D_5aceda4(D_15cb5e6, false);
Name D_5acecb4(D_15c5687, false);
Name D_5acecb0(D_15c5691, false);
Name D_5acec50(D_15c56a2, false);

/* FUN_013d92a0 */
template void Array05943280<FadeEntry00f84b30>::resize(unsigned);

/* derived name: this file's copy of FUN_013d4610 (func_00f6d1a0.cpp) */
void Object016d3d88::slot2()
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

/* derived name: this file's copy of FUN_013d2570 (func_00f509e0.cpp) */
void Object016d3d88::slot6()
{
    if (state != 0 && unknown6c != 0 && FUN_013d7580() != 0) {
        FadeTarget013d2490 *target = owner->target;
        for (int i = 0; i < target->count; ++i)
            takePose(target->entries[i].unknown70, model, target->unknown28[i]);
    }
}

/* derived name: the class whose vtable is at 0x16d3e30 (config/vtables.derived.base.txt),
 * whose slot 1 calls FUN_013d8550 */
class Object016d3e30 : public FadeRig013d1440 /* derived name */
{
  public:
    Object016d3e30(FadeModel013d4610 *model, FadeTarget013d2490 *target);
    FadeElement016d7b30 *findElement(const int *id);
    void slot1(void *argument);
    ~Object016d3e30();

    int unknown48; /* +0x48: zero from the constructor, after the vptr */
};

/* FUN_013d6d50: each of the target's entries takes the length of its pose's
 * position, then the target's index of its bone's parent (the count for a
 * root, -1 for a parent the target lacks) */
Object016d3e30::Object016d3e30(FadeModel013d4610 *model, FadeTarget013d2490 *target)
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

/* FUN_013d8710 (the executable's base-object destructor, folded into the
 * complete one here; its complete one, a jump to it, is FUN_013d8700): each
 * element deleted and its slot cleared, then the array emptied, before the
 * base class's destructor releases its block */
Object016d3e30::~Object016d3e30()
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
void FUN_013d8550(Object016d3e30 *self) /* derived name */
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

/* derived names: the two points FUN_00f7b920 orders (its one caller,
 * FUN_00f7baf0, passes the record from its stack) */
struct Segment00f7b920 { /* derived name */
    u8 unknown0[0x10];
    Float4A start; /* +0x10 */
    Float4A end;   /* +0x20 */
};

/* derived names: FUN_00f7baf0's object: a skeleton at +0x40 (its poses at
 * +0x140) and the index of the bone whose pose is read at +0x2a0 */
struct Object00f7baf0 { /* derived name */
    u8 unknown0[0x40];
    FadeSkeleton013ce2d0 skeleton; /* +0x40 */
    u8 unknown148[0x2a0 - 0x40 - sizeof(FadeSkeleton013ce2d0)];
    const int *boneIndex; /* +0x2a0 */
};

/* derived name: the segment's direction normalized and crossed with the y
 * axis; the bone's pose taken (from the origin and no rotation) and its x
 * axis; where the cross product points along that axis, the two points
 * swapped */
// NONMATCHING: 2 compiles, 454-460 bytes for 463: the y axis's lanes are read in the base as integers
// (`mov rax, [VECTOR_Y]; mov edx, [VECTOR_Y+8]; shr rcx, 0x20; vmovd`), here as float loads (a Vec4
// copy gives a vector load and shuffles); the swap goes through a stack temporary shared with the axis
// (`vmovaps [rbp-0x40]`), here through integer registers; the dot product's three loads come first in
// the base
void FUN_00f7b920(Object00f7baf0 *self, Segment00f7b920 *segment) /* derived name */
{
    const float dx = segment->end.x - segment->start.x;
    const float dy = segment->end.y - segment->start.y;
    const float dz = segment->end.z - segment->start.z;
    const float dw = segment->end.w;
    const float lengthSquared = dx * dx + dy * dy + dz * dz + dw * dw;
    float inverse = 0.0f;
    if (lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f)
        inverse = 1.0f / sqrtf(lengthSquared);
    const float nx = dx * inverse;
    const float ny = dy * inverse;
    const float nz = dz * inverse;
    const Vec4 &up = VECTOR_Y.v;
    const float cx = ny * lane(up, 2) - nz * lane(up, 1);
    const float cy = nz * lane(up, 0) - nx * lane(up, 2);
    const float cz = nx * lane(up, 1) - ny * lane(up, 0);
    Float4A axis;
    Rotation rotation(lane(VECTOR_W.v, 0), lane(VECTOR_W.v, 1), lane(VECTOR_W.v, 2),
                      lane(VECTOR_W.v, 3));
    Float4A position(0.0f, 0.0f, 0.0f, 0.0f);
    const int index = *self->boneIndex;
    FUN_013ce2d0(&self->skeleton, &position, index, self->skeleton.poses);
    FUN_013ce660(&self->skeleton, &rotation, index, self->skeleton.poses);
    FUN_01353470(&axis, rotation.xyzw);
    if (cx * axis.x + cy * axis.y + cz * axis.z > 0.0f) {
        const Float4A first = segment->end;
        segment->end = segment->start;
        segment->start = first;
    }
}

/* derived names: the target entry of a joint, its position (+0x50) and
 * rotation (+0x60) computed from the model's pose on first use, the entry's
 * int at +0x90 set (joint() of func_00fba4b0.cpp, for this unit's fade) */
static inline FadeTargetEntry013d2490 &joint(Object016d3d88 *fade, int i) /* derived name */
{
    FadeTarget013d2490 *target = fade->owner->target;
    FadeTargetEntry013d2490 &entry = target->entries[i];
    if (!entry.unknown90) {
        FadeSkeleton013ce2d0 &skeleton = fade->model->skeleton;
        const int index = target->unknown28[i];
        FUN_013ce2d0(&skeleton, &entry.unknown50.unknown0, index, skeleton.poses);
        FUN_013ce660(&skeleton, &entry.unknown50.unknown10, index, skeleton.poses);
        entry.unknown90 = 1;
    }
    return entry;
}

/* derived names: where an edge is held: the edge's position moved 0.02
 * along the y axis of the rotation, and that rotation (FUN_00f846e0 reads
 * both) */
struct EdgeFrame00f844f0 { /* derived name */
    Float4Data position;   /* +0x0 */
    Float4A rotation;      /* +0x10 */
};

/* derived name: the rotation turned toward the side's edge from the root
 * joint's position; its body is not written */
void FUN_00f7ca60(FadeModel013d4610 *model, Float4A *rotation, const Float4A *root,
                  int side); /* derived name */

/* derived names: the frame of the side's edge for a joint: the joint's
 * rotation turned by FUN_00f7ca60 from the root joint's position, and the
 * edge's position moved a little along its y axis */
// NONMATCHING: 2 compiles, 499 bytes for 489: one class left, the root joint's position: GVN's
// scalar PRE turns `&root.unknown50.unknown0` after the second joint() into a phi of the computed path's
// `lea rsi, [rbx+0x50]` and an `add rbx, 0x50` on the skip path (that address spilled across the
// two calls, the frame 0x58 for 0x48); the base adds 0x50 once after the join (no phi: either no
// PRE, or InstCombine's FoldPHIArgGEPIntoPHI, which needs the computed path's GEP to have one use)
void FUN_00f844f0(EdgeFrame00f844f0 *out, Object016d3d88 *fade, int index,
                  int side) /* derived name */
{
    const FadeTargetEntry013d2490 &entry = joint(fade, index);
    const FadeTargetEntry013d2490 &root = joint(fade, 0);
    Float4A rotation = entry.unknown50.unknown10.xyzw;
    FUN_00f7ca60(fade->model, &rotation, &root.unknown50.unknown0, side);
    Float4Data position = fade->model->edges[side].position;
    const AxisValue01353470 axis = axisY(rotation);
    position.x += 0.02f * axis.x;
    position.y += 0.02f * axis.y;
    position.z += 0.02f * axis.z;
    out->position = position;
    out->rotation = rotation;
}

/* derived name: the frame between two at a fraction: the position along the
 * line between them; the rotation between the two turned to w not negative,
 * the nearer way round: by the angle between them when their dot is under
 * 0.95, else along the line between them and made a unit again (no turn
 * when it has no length) */
// NONMATCHING: 865 bytes for 1004, 18 of 223 instructions single-unit (rounds 1770F and 1772F, 4 compiles).
// The signature is the base's now (the frame a parameter: rax holds the stack guard's word at the `ret`,
// 0xf8659f to 0xf865b5), so the frame may be `from` or `to`: the position stored twice with `from` read
// again between (0xf86210 to 0xf86218) and the dot's lanes read back from the frame's four stores as
// integers (`vmovd xmm2, r8d`, 0xf8632b) are the base's. Left, in the function's order, one cause: the
// base works a FOUR-FLOAT type lane by lane where this model has vectors (Vec4): (1) `to`'s position is
// read with a float's alignment (`vmovups xmm1, [rdx]`, 0xf86201) and the product is `splat * difference`
// (`vmulps xmm1, xmm8, xmm1`: not the source's order, measured: both orders compile to the other one; the
// lanes' own products made a vector by SLP); (2) `frame.rotation = to.rotation` is a whole copy the lanes'
// read is NOT forwarded from (`vmovaps [rdi+0x10], xmm1` then `vmovups xmm5, [rdi+0x10]`, 0xf86221: a
// memcpy of an aggregate, not a vector store); (3) `from`'s rotation is copied to the stack lane by lane as
// integers (`vmovdqu` then `vmovd` / three `vpextrd` to [rbp-0x40], 0xf862aa); (4) the start and the end
// are made vectors from their eight scalars (`vpinsrd`, 0xf8633b to 0xf86355) where this build reads the
// frame and the stack back. The four-float type question (held with fea7e0 / 1256eb0): Frame016c1128's
// two members (tlg_game_frame.h) as that type, every user hashed. The callers' side of the same question:
// the base's callers do not construct the frame they pass (FUN_01431a70: `lea rdi, [rbp-0x50]` at
// 0x1431aa2 and no store to it before the call at 0x1431ada), so the type's default constructor writes
// nothing there, where Frame016c1128's writes zero and VECTOR_W.
void FUN_00f861d0(Frame016c1128 &frame, const Frame016c1128 &from, const Frame016c1128 &to,
                  float fraction) /* derived name */
{
    _mm_store_ps(&frame.unknown0.x, (_mm_load_ps(&to.unknown0.x) - _mm_load_ps(&from.unknown0.x)) *
                                        _mm_set1_ps(fraction));
    _mm_store_ps(&frame.unknown0.x, _mm_load_ps(&frame.unknown0.x) + _mm_load_ps(&from.unknown0.x));
    frame.unknown10 = to.unknown10;
    makeWPositive(frame.unknown10.xyzw);
    Vec4 start = _mm_load_ps(&from.unknown10.xyzw.x);
    makeWPositive(start);
    const float dot =
        frame.unknown10.xyzw.x * lane(start, 0) + frame.unknown10.xyzw.y * lane(start, 1) +
        frame.unknown10.xyzw.z * lane(start, 2) + frame.unknown10.xyzw.w * lane(start, 3);
    Vec4 end = _mm_load_ps(&frame.unknown10.xyzw.x);
    if (dot < 0.0f)
        end = -end;
    const float cosine = fabsf(dot);
    Vec4 rotation;
    if (cosine < 0.95f) {
        const float angle = acosf(cosine < -1.0f ? -1.0f : cosine > 1.0f ? 1.0f : cosine);
        const float scale = 1.0f / sqrtf(1.0f - cosine * cosine);
        const float startWeight = sinf(angle * (1.0f - fraction)) * scale;
        const float endWeight = sinf(angle * fraction) * scale;
        rotation = _mm_set1_ps(startWeight) * start + _mm_set1_ps(endWeight) * end;
    } else {
        const float lineDot = lane(end, 0) * lane(start, 0) + lane(end, 1) * lane(start, 1) +
                              lane(end, 2) * lane(start, 2) + lane(end, 3) * lane(start, 3);
        if (lineDot < 0.0f)
            end = -end;
        rotation = (end - start) * _mm_set1_ps(fraction) + start;
        const float lengthSquared =
            lane(rotation, 0) * lane(rotation, 0) + lane(rotation, 1) * lane(rotation, 1) +
            lane(rotation, 2) * lane(rotation, 2) + lane(rotation, 3) * lane(rotation, 3);
        if (lengthSquared > 1e-10f)
            rotation = rotation * _mm_set1_ps(1.0f / sqrtf(lengthSquared));
        else
            rotation = VECTOR_W.v;
    }
    _mm_store_ps(&frame.unknown10.xyzw.x, rotation);
}

/* the name Object016bfba8's constructor sets */
extern const char D_15c55fb[14];

/* FUN_00f70e20: the constructor of the registered boyA_hangEdge_Instance
 * (0x6b0 bytes; its factory FUN_00f70cc0): the form of Object016bfea0's
 * (FUN_00f96270, func_00fba4b0.cpp) with this class's members: the record
 * at +0x2f0 reset, the part at +0x3c0 with its slot's bits, the part at
 * +0x460, the two parts at +0x4b0, then the body's clears, the name from
 * its string, the registry and the two pointers. */
Object016bfba8::Object016bfba8(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1d8(0), unknown1dc(1.0f, 1.0f, 1.0f, 1.0f),
      unknown1ec(1.0f), unknown1f0(1.0f), unknown1f4(0), unknown1f8(20), unknown1fc(0),
      unknown200(0), unknown204(0), unknown208(45.0f), unknown20c(1.0f), unknown210(0.02f),
      unknown214(0), unknown218(0), unknown21c(0), unknown220(1), unknown490(0.0f), unknown494(0),
      unknown498(-1), unknown49c(1), unknown670(2), unknown688(0)
{
    active234 = 0;
    unknown238 = 0;
    unknown228 = false;
    unknown22c = -1;
    unknown230 = -1;
    name224 = Name(D_15c55fb, false);
    registry = 0;
    unknown258 = 0;
    unknown260 = 0;
}

/* derived names: the class whose vtable is at 0x16d3df0
 * (config/vtables.derived.base.txt), 0x50 bytes (its creator FUN_013d93b0
 * allocates them): an Object016d3e10 member at +0x10, which its destructor
 * empties before the member's own destructor runs (0x13d8e40, called with
 * this + 0x10). The other fields are not traced: the creator clears +0x28
 * and stores this unit's VECTOR_W at +0x30 (`vmovaps xmm1, [VECTOR_W]`). */
class Object016d3df0 /* derived name */
{
  public:
    /* the member made empty and emptied (`lock cmpxchg` of the zero just
     * stored, 0x13d940b), the fields cleared, the point copied */
    Object016d3df0() : unknown20(0), unknown28(0), unknown30(VECTOR_W.v)
    {
        holder10.reset();
    }

    virtual ~Object016d3df0();

    /* the member emptied again, +0x40 cleared and +0x44 set (one 8-byte
     * store after the second exchange loop, 0x13d9540) */
    void restart() /* derived name */
    {
        holder10.reset();
        unknown40 = 0;
        unknown44 = 1;
    }

  private:
    u8 unknown8[0x8];
    Object016d3e10 holder10; /* +0x10 */
    u64 unknown20;           /* +0x20 */
    u64 unknown28;           /* +0x28 */
    Vec4 unknown30;          /* +0x30 */
    int unknown40;           /* +0x40 */
    int unknown44;           /* +0x44 */
    u8 unknown48[0x8];
};

// NONMATCHING: the member's address (this + 0x10) is formed after the exchange loop and kept
// across the release (`add r14, 0x10` before `test rbx, rbx`; the deleting destructor keeps
// it in r12 beside this); the base forms it at the call (`add r14, 0x10` / `lea rdi,
// [r14 + 0x10]` after the release). 25 of 55 equal.
Object016d3df0::~Object016d3df0()
{
    holder10.reset();
}

/* derived name: the owner of an array of Object016d3df0 at +0x8 (its
 * caller FUN_00f7d610 passes r13 twice, 0xf825c9 and 0xf82652) */
struct List013d93b0 { /* derived name */
    u8 unknown0[0x8];
    Array05943280<Object016d3df0 *> entries; /* +0x8 */
};

/* derived name: a new Object016d3df0, restarted and appended to the list */
Object016d3df0 *FUN_013d93b0(List013d93b0 *list) /* derived name */
{
    Object016d3df0 *entry = new Object016d3df0;
    entry->restart();
    list->entries.push(entry);
    return entry;
}
