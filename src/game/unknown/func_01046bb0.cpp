/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_pose013e58c0.h"
#include "tlg_game_object016c0ed8.h"
#include "tlg_game_object016d7a28.h"
#include "tlg_game_clamp.h"
#include "tlg_game_debugcolor013e8e90.h"
#include "tlg_game_direction.h"
#include "tlg_game_ease01401530.h"
#include "tlg_game_reachframe.h"
#include "tlg_game_rotation.h"

/* derived names: FUN_01046bb0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad05d0(D_15cb5dd, false);
Name D_5ad05d4(D_15cb5e6, false);

/* derived name: slot 5 of the vtable at 0x16d5418: each of the six bones takes
 * its pose from the model, then keeps its frame as the one before
 * (FUN_013e58c0's copy in this file) */
void FUN_013f4370(Poser013e58c0 *self) /* derived name */
{
    for (int i = 0; i < 6; ++i) {
        takePose(self->bones[i].frames->current, *self->model, self->indices[i]);
        self->bones[i].frames->keep();
    }
}

/* FUN_013f3d10 */
FrameRecord01046bb0::FrameRecord01046bb0()
{
    vectors.resize(2);
    frames.resize(2);
}

/* FUN_013f3ee0: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d5498::Object016d5498(unsigned count) : model(0), count(count)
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

/* FUN_013f5e70: slot 3 of Object016d54c0 (tlg_game_object016d7a28.h), each key's
 * frame set resized with this file's VECTOR_W */
// The base's loop is split on the frame count being 0 by the unit pipeline's
// LoopUnswitch
// (tools/patches/llvm-3.7.1-unswitch-03-atomic-size-whole-invariant-branch.patch).
void Object016d54c0::FUN_013f5e70(FadeModel013d4610 *model, unsigned frames, int value9c,
                                  int valuea0)
{
    this->model = model;
    unknown9c = value9c;
    unknowna0 = valuea0;
    for (unsigned i = 0; i < count; ++i)
        sets28.at(i).frames.resize(frames);
}

/* FUN_013f66a0: slot 3 of Object016d5458, the same with a third value */
// The base's loop is split on the frame count being 0 by the unit pipeline's
// LoopUnswitch
// (tools/patches/llvm-3.7.1-unswitch-03-atomic-size-whole-invariant-branch.patch).
void Object016d5458::FUN_013f66a0(FadeModel013d4610 *model, int value9c, unsigned frames,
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
void FUN_01047730(Vector4Loop *out, const Float4A *target, const Float4A *vector, float x, float y,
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

/* derived name: a point walked toward a target at a speed (leaf_01047230.cpp) */
void FUN_01047230(Vector4Loop *value, const Vector4Loop &target, float speed, float step);

/* derived names: the frame of a foot over the plane it stands on: the third
 * key's bone of the foot's leg, its position walked toward the plane's height
 * (the more the plane leans from the body's y axis the higher, a little lower
 * on some kinds of ground, held between 0.6 and 0.2 under the hip) or, with no
 * plane, toward the bone's own; `drop` is how far it went down. Returned by
 * value: the link makes the hidden pointer of a function local to its file an
 * ordinary one (no rax at 0x1045edb). */
// NONMATCHING: 767 bytes for 776, 114/174 aligned (round 2492B, two runs in a mini with a stand-in for the caller's two
// calls). No object of its own until FUN_01035ba0 (17,471 bytes, not written) is in the module: the link then makes it
// local. What is left, by address: `foot` is sign-extended once ahead of the first test (0x1045cef), here at each use;
// the copy handed to the walk without a plane has a slot of its own (-0x50, 0x1045e24), here the axis's; the bone and
// `plane` stand in registers over the calls (0x1045c0c, 0x1045c7e) for the same reason (inferred).
inline Frame016c1128 Object016c0ed8::FUN_01045bf0(const FootPlane010391bd &plane, int foot,
                                                  float *drop) /* derived name */
{
    Frame016c1128 frame(Float4Data(VECTOR_W.data()), Float4Data(VECTOR_W.data()));
    if (foot) {
        const int bone = tracke90.bone(2);
        FUN_013ce2d0(&frame.unknown0, bone, poses);
        FUN_013ce660(&frame.unknown10, bone, poses);
    } else {
        const int bone = trackd50.bone(2);
        FUN_013ce2d0(&frame.unknown0, bone, poses);
        FUN_013ce660(&frame.unknown10, bone, poses);
    }
    const float height = frame.unknown0.y;
    if (track270.isRestarted())
        goals1120[foot] = frame;
    const Float4A offset = track270.offset();
    if (plane.unknown24) {
        Vector4Loop target;
        target = frame.unknown0;
        const float own = feeta90.at(foot).height;
        const AxisValue01353470 up = axisY(frames1070[0].unknown10.xyzw);
        const float lean =
            1.0f - (up.x * plane.normal.x + up.y * plane.normal.y + up.z * plane.normal.z);
        const float raise = fade013e7030::clamp(lean, 0.0f, 1.0f) * 0.05f;
        float sink = 0.0f;
        if (!plane.unknown28) {
            switch (plane.unknown24) {
            case 1:
                sink = -0.03f;
                break;
            case 6:
            case 7:
            case 8:
            case 11:
            case 14:
            case 15:
            case 16:
            case 31:
                sink = -0.05f;
                break;
            }
        }
        target[1] = raise + own + sink + plane.point.y;
        const float hip = trackc60.frame(0).unknown0.y;
        if (target[1] > hip - 0.2f)
            target[1] = hip - 0.2f;
        else if (target[1] < hip - 0.6f)
            target[1] = hip - 0.6f;
        FUN_01047230(&goals1120[foot].position, target, 8.5f, track270.step());
        _mm_store_ps(&frame.unknown0.x, _mm_load_ps(goals1120[foot].position.v));
        frame.unknown0.y += offset.y;
    } else {
        Vector4Loop target;
        target = frame.unknown0;
        FUN_01047230(&goals1120[foot].position, target, 9.8f, track270.step());
        frame.unknown0.y = goals1120[foot].position[1] + offset.y;
    }
    *drop = height - frame.unknown0.y;
    return frame;
}

/* derived name: a value walked toward a target at a speed (leaf_01047160.cpp) */
void FUN_01047160(float *value, float target, float speed, float step);

/* derived name: a foot's normal drawn in a colour: nothing in this build, as drawAxis()
 * (tlg_game_debugcolor013e8e90.h). Four sites here and four in FUN_0128d040: the palette is made
 * at each (0x1045faf, 0x104643d, 0x1046800, 0x1046ac8). It takes the foot and not the foot's
 * vectors: the base makes the address of `normal` anew at 0x10467d0 and at 0x1046a1c, so none of
 * the three sites ahead of the second names it. That the normal is what is drawn (it alone changes
 * between the sites) and the colours are INFERRED */
static inline void drawNormal(const Foot016c0f58 &, const Float4A &) {}

/* derived name: the angle between two directions of unit length, in degrees (two sites:
 * 0x1046084 to 0x1046124, 0x1046512 to 0x104659d) */
static inline float degreesBetween(const Float4Data &a, const Float4Data &b)
{
    const float cosine = a.x * b.x + a.y * b.y + a.z * b.z;
    return acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
}

/* derived name: the axis that turns one direction to another (two sites: 0x104629e to 0x10462db,
 * 0x10465ed to 0x104661e) */
static inline Float4A axisBetween(const Float4Data &from, const Float4Data &to)
{
    return Float4A(from.y * to.z - from.z * to.y, from.z * to.x - from.x * to.z,
                   from.x * to.y - from.y * to.x, 0.0f);
}

/* derived name: a turn of `degrees` about an axis over this file's VECTOR_HALF, the half angle's
 * sine as the cosine a quarter turn back, its cosine in w (func_0113d440.cpp's; two sites:
 * 0x10462cb to 0x104642a, 0x10466ce to 0x10467f6). That the three differences are made ahead of the
 * products with the constant is INFERRED from the constant's load, which stands ahead of y's and x's
 * parts at both sites and in FUN_0128d040 (0x10462d3, 0x10466d6; 0x128d3a0, 0x128d7d9) */
static inline void setTurn(Float4A &turn, const Float4A &axis, float degrees)
{
    const Vector4 &half = VECTOR_HALF;
    const float backX = degrees * lane(half.v, 0) - 90.0f;
    const float backY = degrees * lane(half.v, 1) - 90.0f;
    const float backZ = degrees * lane(half.v, 2) - 90.0f;
    const float ax = backX * 0.017453292f;
    const float ay = backY * 0.017453292f;
    const float az = backZ * 0.017453292f;
    const float aw = degrees * 0.017453292f * lane(half.v, 3);
    const float cx = cosf(ax);
    const float cy = cosf(ay);
    const float cz = cosf(az);
    const float cw = cosf(aw);
    turn = Float4A(axis.x * cx, axis.y * cy, axis.z * cz, cw);
}

/* derived name: a vector turned, the vector itself kept: the point moved is this body's own. Two
 * sites: its slot stands ahead of the turn's in both (0x10463df, 0x10463e3; in FUN_0128d040
 * 0x128d4c7, 0x128d4cb), which is all this body rests on: it is INFERRED, and a point declared
 * ahead of the turn in the body that holds both is not excluded. The four floats are read behind
 * the call with a float's alignment (0x1046434, 0x128d51f) */
static inline void turnedBy(Vector4Loop &result, const Float4A &turn, const Vector4Loop &vector)
{
    Vector4Loop point(vector);
    const Float4Data &moved = *FUN_0134b990(&turn, &point.floats());
    result.set(moved.x, moved.y, moved.z, moved.w);
}

/* derived name: how far a value is from low to high, 0 to 1 (leaf_011e4080.cpp's; two sites:
 * 0x10468ef to 0x1046919, and in FUN_01039fe0 0x1041145 to 0x1041172): the value taken once, so
 * that the choice is one of values */
static inline float partBetween(float value, float low, float high)
{
    return (clampTo(value, low, high) - low) / (high - low);
}

/* derived names (tlg_game_object016c0ed8.h): both vectors are taken by value: their six lanes are
 * read ahead of the first product, the normal's first (0x1046512 to 0x1046530; in FUN_0128d040
 * 0x128d5fd to 0x128d61b) */
inline float Foot016c0f58::degreesFromAxis() const
{
    const Float4A standing(normal);
    const Float4A upward(axis);
    return degreesBetween(upward, standing);
}

inline Float4A Foot016c0f58::axisOfReturn() const
{
    return axisBetween(normal, axis);
}

/* derived names: one step of a foot (slot 1): the normal it stands on held within 12.5 degrees of
 * its own axis (eased to 22.5) and turned back to the axis by its share; the place raised to the
 * least height; then the height and the normal walked toward them, quicker or slower by what the
 * track does */
void Foot016c0f58::FUN_01045f90()
{
    drawNormal(*this, debugColor(0));
    if (isLimited) {
        /* the normal held softly to 12.5 degrees of the axis: past them it is the axis turned toward
         * it by the angle eased toward 22.5. Both are read whole ahead of the angle, the axis first
         * (0x104607a, 0x104607f); the held one is a vector of its own (0x1046093, 0x104612c), its
         * four lanes set at once behind the turn (0x1046434). It stands here and not in a helper:
         * the curve's sum has the finish's slope first (0x1046240), as where the limit is called
         * from the function itself (0x13ffc2d); one body more between the two turns it round */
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
    if (!track->instance()->isDisabled(0x20)) {
        /* its four lanes by name: x, z and w are carried as they are, y is worked on (0x10468d3 to
         * 0x10468e6), and all four are put back apart (0x104694a to 0x1046955) */
        Vector4Loop raised(place[0], place[1], place[2], place[3]);
        if (raised[1] < lowest) {
            const float part = partBetween(height, 0.05f, 0.5f);
            const float share = (part < 0.0f ? 0.0f : (part < 1.0f ? part : 1.0f)) * lowestShare;
            raised[1] = (1.0f - share) * raised[1] + share * lowest;
        }
        place = raised;
    }
    if (track->isRestarted()) {
        walkedHeight = place[1];
        walked = normal;
    }
    float speed = track->speedFor(isLimited, 9);
    if (!track->instance()->isDisabled(0x100) && track->instance()->value1034() > 1e-5f)
        speed = 8.0f;
    walkedHeight += track->offset().y;
    FUN_01047160(&walkedHeight, place[1], speed, track->step());
    last = place;
    place[1] = walkedHeight;
    FUN_01047230(&walked, normal, 9.0f, track->step());
    /* the length written out, as in FUN_00f85580: z is read behind the first sum; handed to
     * lengthSquared() the three are read ahead of it (0x1046a5b to 0x1046a73) */
    const float scale =
        1.0f / sqrtf(walked[0] * walked[0] + walked[1] * walked[1] + walked[2] * walked[2]);
    const float x = scale * walked[0], y = scale * walked[1], z = scale * walked[2];
    walked[0] = x;
    walked[1] = y;
    walked[2] = z;
    normal = walked;
    drawNormal(*this, debugColor(3));
}

/* derived names: the two bones' turns about an axis for their lengths (a,
 * b) and the distance to reach (c) (func_00f509e0.cpp) */
int FUN_00f53f00(float a, float b, float c, const Float4 &axis, Float4A &first, Float4A &second);

/* FUN_013e63b0's copy (func_00fda5c0.cpp) over this file's VECTOR_Z */
void Object016d5458::FUN_013f51e0()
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
inline void Object016d5458::holdWithin(Float4A &point, const Float4A &root)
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

/* slot 5 of the class at 0x16d5458 (FUN_013e7cf0's body with this file's VECTOR_W): the first frame at +0xb0 set to
 * the target; the fourth taken under the third, the third set to the target
 * with its position held within the longest reach of the second's, the second
 * turned so that its x axis points at it, and the fourth placed under the
 * third again */
void Object016d5458::reachTo(const Frame016c1128 &target)
{
    framesb0[0] = target;
    takeUnder(framesb0[3], framesb0[2]);
    framesb0[2] = target;
    holdWithin(framesb0[2].unknown0, framesb0[1].unknown0);
    aimAt(framesb0[1], framesb0[2].unknown0);
    placeWhole(framesb0[3], framesb0[2], framesb0[3]);
}

/* derived name: the name the object is made under */
extern const char D_15c6730[16];

/* derived name: the complete constructor (called by the creator
 * FUN_010305e0): Object016c2e58's form (func_0128dc30.cpp) with this class's
 * fields and what follows them */
Object016c0ed8::Object016c0ed8(const Name &name)
    : Object00c1b7f0(name), unknown194(), DebugFlag(0), DisableFlag(0), _3rays_velo_threshold(0.5f),
      _sloperunDeform_rate(2.2f), _pred_up_delay(4.0f), _pred_down_delay(2.0f),
      _pred_pos_dist_scale(0.15f), _pred_plane_check_angle(10.0f), _inside_cage_body_coef(0.5f),
      _pred_after_threshold(0.03f), _ray_offs_land(0.035f), _ray_length_diff_P(0.2f),
      _ray_length_diff_M(0.35f), _ray_length_stand_P(0.35f), _ray_length_stand_M(0.35f),
      _ray_length_run_P(0.45f), _ray_length_run_M(0.475f), _ray_length_land_P(0.45f),
      _ray_length_land_M(0.35f), _ray_length_edge_P(0.4f), _ray_length_edge_M(0.4f),
      _ray_length_cage_P(0.5f), _ray_length_squat_P(0.2f), unknownfe0(0.0f, 0.0f, 0.0f, 0.0f),
      unknownff0(0.0f, 0.0f, 0.0f, 0.0f), unknown1040(0.0f, 0.0f, 0.0f, 0.0f),
      unknown1050(0.0f, 0.0f, 0.0f, 0.0f)
{
    unknown220 = false;
    unknown224 = -1;
    unknown228 = -1;
    active22c = 0;
    unknown230 = 0;
    name21c = Name(D_15c6730, false);
    registry = 0;
    unknown250 = 0;
    unknown258 = 0;
}
