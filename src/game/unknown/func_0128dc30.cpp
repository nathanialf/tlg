/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_game_clamp.h"
#include "tlg_game_debugcolor013e8e90.h"
#include "tlg_game_direction.h"
#include "tlg_game_ease01401530.h"
#include "tlg_game_footturn.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_framevalues.h"
#include "tlg_game_localframe.h"
#include "tlg_game_pose013e58c0.h"
#include "tlg_game_object016c2e58.h"
#include "tlg_game_object016d7a28.h"
#include "tlg_game_reachframe.h"

/* derived names: FUN_0128dc30 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad8400(D_15cb5dd, false);
Name D_5ad8404(D_15cb5e6, false);

/* derived name: slot 5 of the vtable at 0x16d79a8: each of the six bones takes
 * its pose from the model, then keeps its frame as the one before
 * (FUN_013e58c0's copy in this file) */
void FUN_01485810(Poser013e58c0 *self) /* derived name */
{
    for (int i = 0; i < 6; ++i) {
        takePose(self->bones[i].frames->current, *self->model, self->indices[i]);
        self->bones[i].frames->keep();
    }
}

/* FUN_01485320 */
FrameRecord0128dc30::FrameRecord0128dc30()
{
    vectors.resize(2);
    frames.resize(2);
}

/* FUN_014854f0: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d7a28::Object016d7a28(unsigned count) : model(0), count(count)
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

/* FUN_014873b0: slot 3 of Object016d7a50 (tlg_game_object016d7a28.h), each key's
 * frame set resized with this file's VECTOR_W */
// The base's loop is split on the frame count being 0 by the unit pipeline's
// LoopUnswitch
// (tools/patches/llvm-3.7.1-unswitch-03-atomic-size-whole-invariant-branch.patch).
void Object016d7a50::FUN_014873b0(FadeModel013d4610 *model, unsigned frames, int value9c,
                                  int valuea0)
{
    this->model = model;
    unknown9c = value9c;
    unknowna0 = valuea0;
    for (unsigned i = 0; i < count; ++i)
        sets28.at(i).frames.resize(frames);
}

/* FUN_01487be0: slot 3 of Object016d79e8, the same with a third value */
// The base's loop is split on the frame count being 0 by the unit pipeline's
// LoopUnswitch
// (tools/patches/llvm-3.7.1-unswitch-03-atomic-size-whole-invariant-branch.patch).
void Object016d79e8::FUN_01487be0(FadeModel013d4610 *model, int value9c, unsigned frames,
                                  int valuea0, int valuea4)
{
    this->model = model;
    unknown9c = value9c;
    unknowna0 = valuea0;
    unknowna4 = valuea4;
    for (unsigned i = 0; i < count; ++i)
        sets28.at(i).frames.resize(frames);
}

/* derived names: a value and a point walked toward a target at a speed (leaf_0128e1e0.cpp,
 * leaf_0128e2b0.cpp) */
void FUN_0128e1e0(float *value, float target, float speed, float step);
void FUN_0128e2b0(Vector4Loop *value, const Vector4Loop &target, float speed, float step);

/* derived names (tlg_game_object016c2e58.h): both vectors are taken by value: their six lanes are
 * read ahead of the first product, the normal's first (0x128d5fd to 0x128d61b) */
inline float Foot016c2ed8::degreesFromAxis() const
{
    const Float4A standing(normal);
    const Float4A upward(axis);
    return degreesBetween(upward, standing);
}

inline Float4A Foot016c2ed8::axisOfReturn() const
{
    return axisBetween(normal, axis);
}

/* derived names: one step of a foot (slot 1): Foot016c0f58::FUN_01045f90 (func_01046bb0.cpp) over
 * this file's constants, without that one's least height and its slower walk: the normal it stands
 * on held within 12.5 degrees of its own axis (eased to 22.5) and turned back to the axis by its
 * share; then the height and the normal walked toward them, quicker or slower by what the track
 * does (its kind 4, 0x128da42) */
void Foot016c2ed8::FUN_0128d040()
{
    drawNormal(*this, debugColor(0));
    if (isLimited) {
        /* the normal held softly to 12.5 degrees of the axis, as in the twin */
        const Vector4Loop from(axis);
        const Vector4Loop direction(normal);
        Vector4Loop within(direction);
        const float degrees = degreesBetween(direction, from);
        if (degrees > 12.5f) {
            const float eased = softLimit01403bc0(degrees, 12.5f, 22.5f);
            Float4A about = axisBetween(from, direction);
            const float scale = 1.0f / sqrtf(lengthSquared(about.x, about.y, about.z));
            about = Float4A(about.x * scale, about.y * scale, about.z * scale, 0.0f);
            Float4A turn;
            turn = VECTOR_W.floats();
            setTurn(turn, about, eased);
            turnedBy(within, turn, from);
        }
        normal = within;
    }
    drawNormal(*this, debugColor(1));
    if (upright >= 1e-5f) {
        const float degrees = degreesFromAxis() * upright;
        if (degrees >= 0.02f) {
            const Float4A about = normalizedOr(axisOfReturn(), Float4A(VECTOR_Y.floats()));
            Float4A turn;
            turn = VECTOR_W.floats();
            setTurn(turn, about, degrees);
            FUN_0134b990(&turn, &normal.floats());
        }
    }
    drawNormal(*this, debugColor(2));
    if (track->isRestarted()) {
        walkedHeight = place[1];
        walked = normal;
    }
    const float speed = track->speedFor(isLimited, 4);
    walkedHeight += track->offset().y;
    FUN_0128e1e0(&walkedHeight, place[1], speed, track->step());
    last = place;
    place[1] = walkedHeight;
    FUN_0128e2b0(&walked, normal, 9.0f, track->step());
    const float scale =
        1.0f / sqrtf(walked[0] * walked[0] + walked[1] * walked[1] + walked[2] * walked[2]);
    const float x = scale * walked[0], y = scale * walked[1], z = scale * walked[2];
    walked[0] = x;
    walked[1] = y;
    walked[2] = z;
    normal = walked;
    drawNormal(*this, debugColor(3));
}

/* derived name: FUN_011b0780 (func_011af640.cpp) with this file's VECTOR_W */
void FUN_0128e690(Vector4Loop *out, const Float4A *target, const Float4A *vector, float x, float y,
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

/* derived name: FUN_013f4950 (func_01046bb0.cpp), the same bytes but for the addresses: a leg's end
 * brought toward its rest: nothing where the product of the owner's two shares is none (0x1485eb0);
 * else the first frames of three keys placed one under the other from the track's own, the fourth
 * frame taken under the third (0x1486223), the third moved toward the placed one by the product, the
 * fourth placed under it again and the second turned so that its x axis points at it */
void Track016d79e8::FUN_01485df0()
{
    /* the leg's 1.5 is its own part's 2 with the 0.75 */
    const float part = partBetween(owner->share(), 0.0f, 0.5f);
    const float partBeside = partBetween(owner->shareBeside(unknown9c), 0.2f, 0.6f);
    const float amount = part * partBeside * 0.75f;
    if (amount < 1e-10f)
        return;
    Frame016c1128 rest(frame60);
    /* a frame of its own, begun from the rest and walked by the keys */
    Frame016c1128 placed(static_cast<const Float4Data &>(rest.unknown0),
                         static_cast<const Float4Data &>(rest.unknown10.xyzw));
    for (int i = 0; i < 3; ++i)
        place(placed, placed, kept(i, 0));
    rest = Frame016c1128(static_cast<const Float4Data &>(placed.unknown0),
                         static_cast<const Float4Data &>(placed.unknown10.xyzw));
    framesb0[3] = localOf(framesb0[3], framesb0[2]);
    const JointFrame013eb0a0 &between = blend(framesb0[2], rest, amount);
    framesb0[2].unknown0 = between.position;
    framesb0[2].unknown10.xyzw = between.rotation;
    place(framesb0[3], framesb0[2], framesb0[3]);
    aimAt(framesb0[1], framesb0[2].unknown0);
}

/* derived names: the two bones' turns about an axis for their lengths (a,
 * b) and the distance to reach (c) (func_00f509e0.cpp) */
int FUN_00f53f00(float a, float b, float c, const Float4 &axis, Float4A &first, Float4A &second);

/* FUN_013e63b0's copy (func_00fda5c0.cpp) over this file's VECTOR_Z */
void Object016d79e8::FUN_01486680()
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
inline void Object016d79e8::holdWithin(Float4A &point, const Float4A &root)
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

/* slot 5 of the class at 0x16d79e8 (FUN_013e7cf0's body with this file's VECTOR_W): the first frame at +0xb0 set to
 * the target; the fourth taken under the third, the third set to the target
 * with its position held within the longest reach of the second's, the second
 * turned so that its x axis points at it, and the fourth placed under the
 * third again */
void Object016d79e8::reachTo(const Frame016c1128 &target)
{
    framesb0[0] = target;
    takeUnder(framesb0[3], framesb0[2]);
    framesb0[2] = target;
    holdWithin(framesb0[2].unknown0, framesb0[1].unknown0);
    aimAt(framesb0[1], framesb0[2].unknown0);
    placeWhole(framesb0[3], framesb0[2], framesb0[3]);
}

/* derived name: the name the object is made under */
extern const char D_15ca11b[20];

/* derived name: the complete constructor (called by the creator
 * FUN_01280cd0): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the fields after the part, the members, then the name set and the
 * pointers after it cleared (Object016c0ce0's form, func_0101dcc0.cpp) */
Object016c2e58::Object016c2e58(const Name &name)
    : Object00c1b7f0(name), unknown194(), _disp_param_2d(1), _disp_raycast(0),
      _disp_contactPoint(0), _disp_footPlane(1), _disp_pose(1), _disp_axis(1),
      _ray_offs_land(0.035f), _ray_length_stand_P(0.38f), _ray_length_stand_M(0.38f),
      _ray_length_run_P(0.45f), _ray_length_run_M(0.475f), _ray_length_land_P(0.275f),
      _ray_length_land_M(0.05f)
{
    unknown1f8 = false;
    unknown1fc = -1;
    unknown200 = -1;
    active204 = 0;
    unknown208 = 0;
    name1f4 = Name(D_15ca11b, false);
    registry = 0;
    unknown228 = 0;
    unknown230 = 0;
}
