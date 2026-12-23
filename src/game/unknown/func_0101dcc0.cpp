/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_object016c0ce0.h"
#include "tlg_game_object016d7a28.h"
#include "tlg_game_reachframe.h"

/* derived names: FUN_0101dcc0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5acfdb0(D_15cb5dd, false);
Name D_5acfdb4(D_15cb5e6, false);

/* FUN_013ef6b0: this file's frame record (tlg_game_object016c0ce0.h) */
FrameRecord0101dcc0::FrameRecord0101dcc0()
{
    vectors.resize(2);
    frames.resize(2);
}

/* FUN_013ef390: the keys' arrays sized, the frame sets by FUN_013e71b0 (out of
 * line), the frames built from this file's VECTOR_W; then each key's two
 * values cleared and its frame set again, the zero stored whole and the
 * vector copied lane by lane (Frame016c1128::resetSecond), under an 8-bit
 * counter (`mov al, 1; ...; movzx ecx, al; dec al`) compared with the
 * argument */
Object016d52c8::Object016d52c8(unsigned count) : model(0), count(count)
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

/* FUN_013f0770: slot 3 of Object016d52f0 (tlg_game_object016d7a28.h), each key's
 * frame set resized with this file's VECTOR_W */
// The base's loop is split on the frame count being 0 by the unit pipeline's
// LoopUnswitch
// (tools/patches/llvm-3.7.1-unswitch-03-atomic-size-whole-invariant-branch.patch).
void Object016d52f0::FUN_013f0770(FadeModel013d4610 *model, unsigned frames, int value9c,
                                  int valuea0)
{
    this->model = model;
    unknown9c = value9c;
    unknowna0 = valuea0;
    for (unsigned i = 0; i < count; ++i)
        sets28.at(i).frames.resize(frames);
}

/* FUN_013f0fa0: slot 3 of Object016d5288, the same with a third value */
// The base's loop is split on the frame count being 0 by the unit pipeline's
// LoopUnswitch
// (tools/patches/llvm-3.7.1-unswitch-03-atomic-size-whole-invariant-branch.patch).
void Object016d5288::FUN_013f0fa0(FadeModel013d4610 *model, int value9c, unsigned frames,
                                  int valuea0, int valuea4)
{
    this->model = model;
    unknown9c = value9c;
    unknowna0 = valuea0;
    unknowna4 = valuea4;
    for (unsigned i = 0; i < count; ++i)
        sets28.at(i).frames.resize(frames);
}

/* derived name: FUN_011b0780 (func_011af640.cpp) with this file's VECTOR_W */
void FUN_0101e490(Vector4Loop *out, const Float4A *target, const Float4A *vector, float x, float y,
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

/* derived names: the two bones' turns about an axis for their lengths (a,
 * b) and the distance to reach (c) (func_00f509e0.cpp) */
int FUN_00f53f00(float a, float b, float c, const Float4 &axis, Float4A &first, Float4A &second);

/* FUN_013e63b0's copy (func_00fda5c0.cpp) over this file's VECTOR_Z */
void Object016d5288::FUN_013efd30()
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
 * it the distance is eased toward the whole, the point's w kept (Object016d4c68's, the same bytes) */
inline void Object016d5288::holdWithin(Float4A &point, const Float4A &root)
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

/* slot 5 of the class at 0x16d5288 (FUN_013e7cf0's body with this file's VECTOR_W): the first frame at +0xb0 set to
 * the target; the fourth taken under the third, the third set to the target
 * with its position held within the longest reach of the second's, the second
 * turned so that its x axis points at it, and the fourth placed under the
 * third again */
void Object016d5288::reachTo(const Frame016c1128 &target)
{
    framesb0[0] = target;
    takeUnder(framesb0[3], framesb0[2]);
    framesb0[2] = target;
    holdWithin(framesb0[2].unknown0, framesb0[1].unknown0);
    aimAt(framesb0[1], framesb0[2].unknown0);
    placeWhole(framesb0[3], framesb0[2], framesb0[3]);
}

/* derived name: the name the object is made under */
extern const char D_15c63d3[14];

/* derived name: the complete constructor (called by the creator
 * FUN_01016230): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the fields after the part, the tracks, the list and the two records,
 * then the name set and the pointers after it cleared (Object016c0e28's
 * form, func_0102fcb0.cpp) */
Object016c0ce0::Object016c0ce0(const Name &name)
    : Object00c1b7f0(name), unknown194(), DebugDisp(0), _raycast_upper_offset(0.5f),
      _raycast_lower_offset(0.5f), _leg_stance_offset(0.9f), _xz_velocity_clamp_min(0.0f),
      _xz_velocity_clamp_max(0.05f), _foot_height_diff_clamp_min(0.1f),
      _foot_height_diff_clamp_max(0.4f), unknown600(0.0f, 0.0f, 0.0f, 0.0f),
      unknown610(0.0f, 0.0f, 0.0f, 0.0f)
{
    unknown1e4 = false;
    unknown1e8 = -1;
    unknown1ec = -1;
    active1f0 = 0;
    unknown1f4 = 0;
    name1e0 = Name(D_15c63d3, false);
    registry = 0;
    unknown210 = 0;
    unknown218 = 0;
}
