/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_axis01353470.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_vector.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_pose013e58c0.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_rotation.h"
#include "tlg_game_object016d4d28.h"
#include "tlg_game_reachframe.h"

/* derived names: FUN_00fda5c0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5acf490(D_15cb5dd, false);
Name D_5acf494(D_15cb5e6, false);

/* FUN_013e72e0. Kept out of line (docs/DECISIONS.md D106): the base calls it
 * at each of its three uses (0x1079fdd, 0x114ec69, and 0x13e72bd in this
 * file's own copy of the array's resize, FUN_013e71b0), none of them a jump;
 * this build puts it into the resize. The two frames made in line at
 * 0xfccd41 are not this constructor: they are the array of the member at
 * +0x6d0 of Object016c0200, reallocated through the owner its block's header
 * names (0xfccdb3), as the member at +0x2b0 of Object016c0ce0 makes its own
 * (0x1016686, tlg_game_object016d7a28.h) */
NOINLINE FrameSet00fda5c0::FrameSet00fda5c0()
{
    frames.resize(2);
}

/* FUN_013e5230: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d4d28::Object016d4d28(unsigned count) : model(0), count(count)
{
    values10.resize(count);
    sets28.resize(count);
    frames40.resize(count);
    values80.resize(count);
    for (u8 key = 0; key < count; ++key) {
        values10[key] = 0;
        values80[key] = 0;
        frames40[key].unknown0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        frames40[key].resetSecond();
    }
}

/* derived name: slot 5 of the vtable at 0x16d4ba0: each of the six bones
 * takes its pose from the model, then keeps its frame as the one before */
void FUN_013e58c0(Poser013e58c0 *self) /* derived name */
{
    for (int i = 0; i < 6; ++i) {
        takePose(self->bones[i].frames->current, *self->model, self->indices[i]);
        self->bones[i].frames->keep();
    }
}

/* derived name: slot 6 of the vtable at 0x16d4c20: the same over four bones */
void FUN_013e59f0(Poser013e58c0 *self) /* derived name */
{
    for (int i = 0; i < 4; ++i) {
        takePose(self->bones[i].frames->current, *self->model, self->indices[i]);
        self->bones[i].frames->keep();
    }
}

/* derived name: slot 6 of the vtable at 0x16d4ca8: the same over four bones */
void FUN_013e5b20(Poser013e58c0 *self) /* derived name */
{
    for (int i = 0; i < 4; ++i) {
        takePose(self->bones[i].frames->current, *self->model, self->indices[i]);
        self->bones[i].frames->keep();
    }
}

/* derived name: slot 6 of the vtable at 0x16d4cf0: the same for one bone,
 * takePose's two copies written out with the rotation turned by
 * makeWPositiveRecord (tlg_game_rotation.h): the base makes the negation's
 * address at the entry, which takePose's own form gives only inside a loop
 * (a loop of one pass gives its straight-line code), and the record form
 * does not give the loops of the three functions above: the one source
 * behind both is not found */
void FUN_013e5c50(Poser013e58c0 *self) /* derived name */
{
    Frame016c1128 &frame = self->bones[0].frames->current;
    const FadeModel013d4610 *model = self->model;
    const int index = self->indices[0];
    frame.unknown0 = model->poses[index].transform.position;
    frame.unknown10.xyzw = model->poses[index].transform.rotation.xyzw;
    makeWPositiveRecord(frame.unknown10.xyzw);
    self->bones[0].frames->keep();
}

/* derived name: makes every frame set of a poser (tlg_game_frames013fb310.h)
 * `count` frames long, the array's resize in line with this file's VECTOR_W
 * (FUN_010ef6e0's body with the count an argument; called by FUN_013e5550,
 * FUN_013e7a30, FUN_013e7a50 and FUN_00fd65c0); the same body, each with
 * its file's VECTOR_W, is FUN_013fae50, FUN_0141ce50, FUN_0143d9c0,
 * FUN_01449480 and FUN_014677a0 (func_0108cf60.cpp, func_0113d440.cpp,
 * func_01165170.cpp, func_011908c0.cpp, func_011c9570.cpp) */
// The base's loop is split on the frame count being 0 by the unit pipeline's
// LoopUnswitch
// (tools/patches/llvm-3.7.1-unswitch-03-atomic-size-whole-invariant-branch.patch).
void FUN_013e5560(FramePoser013fccf0 *self, int count) /* derived name */
{
    for (unsigned i = 0; i < self->count; ++i)
        self->sets.at(i).frames.resize(count);
}

void FUN_00fdaf50(Vector4Loop *out, const Float4A *target, const Float4A *vector, float x, float y,
                  float z, float axisX, float axisY, float axisZ); /* derived name */

/* derived name: the rotation of a frame aimed at a second frame's position
 * and bent toward a third's, about the y axis of the frame's rotation
 * (leaf_013fd250.cpp's without a side): the position read and the two
 * others copied out whole before the axis is taken (0x13e5eb7..0x13e5ee8) */
static inline Vector4Loop aim(const Frame016c1128 &from, const Frame016c1128 &target,
                              const Frame016c1128 &bend) /* derived name */
{
    const float x = from.unknown0.x;
    const float y = from.unknown0.y;
    const float z = from.unknown0.z;
    Float4A to;
    _mm_store_ps(&to.x, _mm_load_ps(&target.unknown0.x));
    Float4A toward;
    _mm_store_ps(&toward.x, _mm_load_ps(&bend.unknown0.x));
    const AxisValue01353470 axis = axisY(from.unknown10.xyzw);
    Vector4Loop result;
    FUN_00fdaf50(&result, &to, &toward, x, y, z, axis.x, axis.y, axis.z);
    return result;
}

/* derived name: the distance between two positions */
static inline float distance(const Float4A &a, const Float4A &b) /* derived name */
{
    return sqrtf(lengthSquared(a.x - b.x, a.y - b.y, a.z - b.z));
}

/* slot 4 of the class at 0x16d4be0: the keys posed, the reach between the
 * second and the fourth, then the first frame the first key's, the second
 * at the second key aimed at the fourth and bent toward the third, the
 * third the fourth key's */
void Object016d4be0::toWorld(int index)
{
    poseKeys(index);
    reach = distance(frames40.at(3).unknown0, frames40.at(1).unknown0);
    framesb0[0] = frames40.at(0);
    framesb0[1].unknown0 = frames40.at(1).unknown0;
    _mm_store_ps(&framesb0[1].unknown10.xyzw.x,
                 _mm_load_ps(aim(frames40.at(1), frames40.at(3), frames40.at(2)).v));
    framesb0[2] = frames40.at(3);
}

/* slot 4 of the class at 0x16d4c68: the same for the first and third keys,
 * the second frame at the first key bent toward the second, then the third
 * and fourth keys' frames */
void Object016d4c68::toWorld(int index)
{
    poseKeys(index);
    reach = distance(frames40.at(2).unknown0, frames40.at(0).unknown0);
    framesb0[1].unknown0 = frames40.at(0).unknown0;
    _mm_store_ps(&framesb0[1].unknown10.xyzw.x,
                 _mm_load_ps(aim(frames40.at(0), frames40.at(2), frames40.at(1)).v));
    framesb0[2] = frames40.at(2);
    framesb0[3] = frames40.at(3);
}

/* derived names: the two bones' turns about an axis for their lengths (a,
 * b) and the distance to reach (c) (func_00f509e0.cpp) */
int FUN_00f53f00(float a, float b, float c, const Float4 &axis, Float4A &first, Float4A &second);

/* the keys' frames from the four frames at +0xb0: the reach, the distance
 * between the second and third frames' positions, and the lengths between
 * the keys solve the first two keys' rotations (FUN_00f53f00, about this
 * file's VECTOR_Z), the first then turned by the second frame's rotation
 * and the second by the first; the third and fourth keys take the third and
 * fourth frames' rotations, the first key the second frame's position, and
 * each key after it is laid out from the one before */
void Object016d4c68::FUN_013e63b0()
{
    const Float4A &from = framesb0[1].unknown0; /* derived name */
    const Float4A &to = framesb0[2].unknown0;   /* derived name */
    const float reach =
        sqrtf(lengthSquared(from.x - to.x, from.y - to.y, from.z - to.z)); /* derived name */
    FUN_00f53f00(values80[1], values80[2], reach, Float4(VECTOR_Z), frames40.at(0).unknown10.xyzw,
                 frames40.at(1).unknown10.xyzw);
    FUN_013cf1d0(&frames40.at(0).unknown10.xyzw, framesb0[1].unknown10.xyzw);
    FUN_013cf1d0(&frames40.at(1).unknown10.xyzw, frames40.at(0).unknown10.xyzw);
    frames40.at(2).unknown10 = framesb0[2].unknown10;
    frames40.at(3).unknown10 = framesb0[3].unknown10;
    frames40.at(0).unknown0 = framesb0[1].unknown0;
    layKey(1);
    layKey(2);
    layKey(3);
}

/* derived name: a point held within the longest reach of a root: past 0.995 of
 * it the distance is eased toward the whole, the point's w kept (in line in slot 5, 0x13e7e14..0x13e80a6) */
inline void Object016d4c68::holdWithin(Float4A &point, const Float4A &root)
{
    const float x = point.x;
    const float y = point.y;
    const float z = point.z;
    const float rootX = root.x;
    const float rootY = root.y;
    const float rootZ = root.z;
    const float limit = longestReach * 0.995f;
    const float distance = sqrtf(lengthSquared(rootX - x, rootY - y, rootZ - z));
    if (distance > limit) {
        const float held = softLimit01403bc0(distance, limit, longestReach);
        const float offsetX = point.x - root.x;
        const float offsetY = point.y - root.y;
        const float offsetZ = point.z - root.z;
        const float scale = held / distance;
        point.x = offsetX * scale;
        point.y = offsetY * scale;
        point.z = offsetZ * scale;
        const float placedX = root.x + point.x;
        const float placedY = root.y + point.y;
        const float placedZ = root.z + point.z;
        point.x = placedX;
        point.y = placedY;
        point.z = placedZ;
    }
}

/* slot 5 of the class at 0x16d4c68: the first frame at +0xb0 set to
 * the target; the fourth taken under the third, the third set to the target
 * with its position held within the longest reach of the second's, the second
 * turned so that its x axis points at it, and the fourth placed under the
 * third again */
void Object016d4c68::reachTo(const Frame016c1128 &target)
{
    framesb0[0] = target;
    takeUnder(framesb0[3], framesb0[2]);
    framesb0[2] = target;
    holdWithin(framesb0[2].unknown0, framesb0[1].unknown0);
    aimAt(framesb0[1], framesb0[2].unknown0);
    placeWhole(framesb0[3], framesb0[2], framesb0[3]);
}

/* derived names: the same for the three frames of the class at 0x16d4be0:
 * the reach between the second and third frames' positions, the second and
 * third keys solved, the first key the first frame's rotation and position
 * and the second the second's, the last key the third frame's rotation */
void Object016d4be0::FUN_013e5f70()
{
    const Float4A &from = framesb0[1].unknown0; /* derived name */
    const Float4A &to = framesb0[2].unknown0;   /* derived name */
    const float reach =
        sqrtf(lengthSquared(to.x - from.x, to.y - from.y, to.z - from.z)); /* derived name */
    FUN_00f53f00(values80[2], values80[3], reach, Float4(VECTOR_Z), frames40.at(1).unknown10.xyzw,
                 frames40.at(2).unknown10.xyzw);
    frames40.at(0).unknown10 = framesb0[0].unknown10;
    FUN_013cf1d0(&frames40.at(1).unknown10.xyzw, framesb0[1].unknown10.xyzw);
    FUN_013cf1d0(&frames40.at(2).unknown10.xyzw, frames40.at(1).unknown10.xyzw);
    frames40.at(3).unknown10 = framesb0[2].unknown10;
    frames40.at(0).unknown0 = framesb0[0].unknown0;
    frames40.at(1).unknown0 = framesb0[1].unknown0;
    layKey(2);
    layKey(3);
}

void FUN_00fdac40(float *value, float target, float speed, float step);   /* derived name */
void FUN_00fbd3b0(Float4A *rotation, float sine, float cosine, int axis); /* derived name */
Float4A *FUN_0135b050(const Quaternion *rotation, Float4A *point);        /* derived name */
const Float4Data &FUN_013d0100(Float4A &result, const void *object,
                               const Float4 &value);       /* derived name */
Float4A *FUN_013cf1d0(Float4A *self, const Float4A &turn); /* derived name */
/* derived name: whether the direction lies within the limits (1 when it
 * does); not traced */
int FUN_013e6c90(Float4A *direction, const void *limits);

/* derived names: the owner FUN_00fd91a0 reads through +0x118 (FUN_00fdb320's
 * owner: +0x6c set stops the motion) */
struct Clock00fd91a0 { /* derived name */
    u8 unknown0[0x14];
    float step; /* +0x14 */
};

struct Owner00fd91a0 { /* derived name */
    u8 unknown0[0x10];
    Clock00fd91a0 *clock; /* +0x10 */
    u8 unknown18[0x54];
    int stopped; /* +0x6c */
    u8 unknown70[0x230];
    Float4 velocity; /* +0x2a0 */
};

/* derived names: a 32-byte entry of the rotations FUN_00fd91a0 picks by
 * its index at +0xa4 */
struct Entry00fd91a0 { /* derived name */
    u8 unknown0[0x10];
    Quaternion rotation; /* +0x10 */
};

struct Entries00fd91a0 { /* derived name */
    Entry00fd91a0 *entries;

    const Entry00fd91a0 &at(int index) const /* derived name */
    {
        return entries[index];
    }
};

struct Scale00fd91a0 { /* derived name */
    u8 unknown0[4];
    float distance; /* +0x4 */
};

/* derived names: the object FUN_00fce150 updates, as far as FUN_00fd91a0
 * reads it */
struct Object00fd91a0 { /* derived name */
    u8 unknown0[0x28];
    Entries00fd91a0 *table; /* +0x28 */
    u8 unknown30[0x40];
    Quaternion rotation70; /* +0x70 */
    Scale00fd91a0 *scale;  /* +0x80 */
    u8 unknown88[0x14];
    int reverse; /* +0x9c */
    u8 unknowna0[4];
    int index; /* +0xa4 */
    u8 unknowna8[8];
    Float4 origin;    /* +0xb0 */
    Float4A rotation; /* +0xc0 */
    Float4 position;  /* +0xd0 */
    u8 unknowne0[0x10];
    Float4 moved; /* +0xf0 */
    u8 unknown100[0x18];
    Owner00fd91a0 *owner; /* +0x118 */
    u8 limits[0x70];      /* +0x120 (type not traced; its address is passed) */
    float angle;          /* +0x190 */
};

/* derived name: a direction turned back by a rotation and handed back by
 * value, as turned() (tlg_game_rotation.h) turns one: the copy in the helper's
 * own local (-0x40, 0xfd9319..0xfd9331), read back through the pointer the
 * call returns (`vmovups xmm0, [rax]`, 0xfd933a) */
static inline Float4A turnedBack(const Quaternion &rotation, const Float4 &vector)
{
    Float4A point(vector.x, vector.y, vector.z, vector.w);
    const Float4A &moved = *FUN_0135b050(&rotation, &point);
    return Float4A(moved[0], moved[1], moved[2], moved[3]);
}

/* derived names: the owner's speed (the length of its velocity, 10 or -10
 * times it by +0x9c) eased into the angle at +0x190 (FUN_00fdac40, held at 0
 * while the owner is stopped), the rotation at +0xc0 turned about y by it;
 * the rotation's x axis, turned by the product of +0x70 and the picked
 * entry's rotation, kept within the limits at +0x120 (turned back when
 * FUN_013e6c90 moved it); then the point at the rotation's x axis times the
 * distance from the origin at +0xb0, its move added to +0xf0 */
void FUN_00fd91a0(Object00fd91a0 *self) /* derived name */
{
    Owner00fd91a0 *owner = self->owner;
    const Float4 &velocity = owner->velocity;
    const float length = sqrtf(lengthSquared(velocity.x, velocity.y, velocity.z));
    const float speed = (self->reverse != 0 ? 10.0f : -10.0f) * length;
    if (owner->stopped != 0)
        self->angle = 0.0f;
    FUN_00fdac40(&self->angle, speed, 8.0f, owner->clock->step);
    const float angle = self->angle * 0.017453292f;
    FUN_00fbd3b0(&self->rotation, sinf(angle), cosf(angle), 1);

    Float4 direction;
    setAxis(direction, axisX(self->rotation));
    Quaternion turn;
    FUN_013439c0(&turn.xyzw, &self->rotation70.xyzw, &self->table->at(self->index).rotation.xyzw);
    Float4A kept = turnedBack(turn, direction);
    if (FUN_013e6c90(&kept, self->limits) == 1) {
        FUN_0134b990(&turn.xyzw, &kept);
        Float4A back;
        _mm_store_ps(&back.x, VECTOR_W.v);
        FUN_013d0100(back, &direction, kept.unaligned());
        FUN_013cf1d0(&self->rotation, back);
    }

    const AxisValue01353470 forward = axisX(self->rotation);
    const float distance = self->scale->distance;
    const float x = self->origin.x + distance * forward.x;
    const float y = self->origin.y + distance * forward.y;
    const float z = self->origin.z + distance * forward.z;
    const float dx = x - self->position.x;
    const float dy = y - self->position.y;
    const float dz = z - self->position.z;
    self->position.x = x;
    self->position.y = y;
    self->position.z = z;
    const float mx = self->moved.x + dx;
    const float my = self->moved.y + dy;
    const float mz = self->moved.z + dz;
    self->moved.x = mx;
    self->moved.y = my;
    self->moved.z = mz;
}

/* derived name: FUN_011b0780 (func_011af640.cpp) with this file's VECTOR_W */
void FUN_00fdaf50(Vector4Loop *out, const Float4A *target, const Float4A *vector, float x, float y,
                  float z, float axisX, float axisY, float axisZ) /* derived name */
{
    const Float4A to = relativeTo(*target, x, y, z);
    Float4A up = relativeTo(*vector, x, y, z);
    const float dot = to.x * up.x + to.y * up.y + to.z * up.z;
    const float lengths =
        sqrtf(lengthSquared(to.x, to.y, to.z)) * sqrtf(lengthSquared(up.x, up.y, up.z));
    float angle = 0.0f;
    if (lengths >= 1e-10f) {
        const float cosine = dot / lengths;
        angle = acosf(cosine < -1.0f ? -1.0f : cosine > 1.0f ? 1.0f : cosine) * 57.295776f;
    }
    if (angle < 5.0f) {
        const float toUp = ((angle > 2.0f ? angle : 2.0f) - 2.0f) / 3.0f;
        const float toAxis = 1.0f - toUp;
        const Vector0077bac0 turned =
            toUp * Vector0077bac0(up) + toAxis * Vector0077bac0(axisX, axisY, axisZ);
        up.set(turned.x, turned.y, turned.z, vector->w);
        makeUnit(up);
    }
    _mm_store_ps(out->v, VECTOR_W.v);
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &up, 0.0f, 0.0f, 0.0f, to.x, to.y, to.z, 1)) {
        matrix.getRotation(*out);
    } else {
        const Float4A w(VECTOR_W);
        out->set(w.x, w.y, w.z, w.w);
    }
}
