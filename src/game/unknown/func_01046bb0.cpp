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
#include "tlg_game_base016b4560.h"
#include "tlg_game_characteranimationext.h"
#include "tlg_game_condorpavariableext.h"
#include "tlg_game_fademodel01052d30.h"
#include "tlg_game_fieldtable.h"
#include "tlg_game_foothits.h"
#include "tlg_game_hits013685a0.h"
#include "tlg_game_query01345900.h"
#include "tlg_game_query013da830.h"
#include "tlg_game_owner00f707b0.h"
#include "tlg_game_reachframe.h"
#include "tlg_game_aimslot00fef530.h"
#include "tlg_game_rotation.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_walkoffset013e5710.h"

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
void Object016d54c0::FUN_013f5e70(Object016c0ed8 *model, unsigned frames, int value9c, int valuea0)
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
void Object016d5458::FUN_013f66a0(Object016c0ed8 *model, int value9c, unsigned frames, int valuea0,
                                  int valuea4)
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
// NONMATCHING: 706 bytes for 776, 157 instructions for 174 (run C150, FUN_01035ba0's draft in the module). From the
// restart's test on (0x1045cf7) every instruction is the base's but for registers and two frame slots. Ahead of it: the
// base keeps `foot` and `plane` in registers over the calls (0x1045c15, 0x1045c0c) and the turn's address in the frame
// (0x1045c27), here the other way about; the two arms, apart in the base to the second call (0x1045cda), then come out
// alike and are joined.
inline Frame016c1128 Object016c0ed8::FUN_01045bf0(const FootPlane010391bd &plane, int foot,
                                                  float *drop) /* derived name */
{
    /* bound ahead of the frame: its address (0x1045c18) comes before the turn's (0x1045c1c) */
    Object013cd320 &skeleton = *this;
    Frame016c1128 frame(Float4Data(VECTOR_W.data()), Float4Data(VECTOR_W.data()));
    if (foot) {
        const int bone = tracke90.bone(2);
        skeleton.FUN_013ce2d0(&frame.unknown0, bone, skeleton.poses);
        skeleton.FUN_013ce660(&frame.unknown10, bone, skeleton.poses);
    } else {
        const int bone = trackd50.bone(2);
        skeleton.FUN_013ce2d0(&frame.unknown0, bone, skeleton.poses);
        skeleton.FUN_013ce660(&frame.unknown10, bone, skeleton.poses);
    }
    const float height = frame.unknown0.y;
    if (track270.isRestarted())
        goals1120[foot] = frame;
    const Float4A offset = track270.offset();
    const float own = feeta90.at(foot).height;
    if (!plane.unknown24) {
        FUN_01047230(&goals1120[foot].position, Vector4Loop(frame.unknown0.vector()), 9.8f,
                     track270.step());
        frame.unknown0.y = goals1120[foot].position[1] + offset.y;
    } else {
        Vector4Loop target;
        target = frame.unknown0;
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
        frame.unknown0 = goals1120[foot].position.floats();
        frame.unknown0.y += offset.y;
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

/* derived name: a leg's end brought toward its rest: nothing where the product of the owner's two
 * shares is none (0x13f4a10); else the first frames of three keys placed one under the other from
 * the track's own (0x13f4a24 to 0x13f4d6e), the fourth frame taken under the third (0x13f4e00 to
 * 0x13f4ed9), the third moved toward the placed one by the product (0x13f4f17), the fourth placed
 * under it again and the second turned so that its x axis points at it (0x13f505f to 0x13f51a4) */
// NONMATCHING: 2,094 bytes for 2,178, 348 instructions for 349. The calls, the two shares as two lanes of one vector, the
// three placements, the fourth frame and the aim stand as the base's. Left: the order of the shares' instructions
// (0x13f49a5 to 0x13f49f1, the same ones); the placements' offset shares the place of `end` in the frame (rsp + 0x60)
// where the base has a place for it alone (rsp + 0xf0), which makes ours shorter; the rotation's address made in rcx and
// moved (0x13f4bcd, 0x13f4bdc).
void Track016d5458::FUN_013f4950()
{
    const float shareBeside = owner->shareBeside(unknown9c);
    const float share = owner->share();
    /* both held under their most whatever the tests against their least say (0x13f49a5, 0x13f49b3) */
    const float shareMost = std::min(0.5f, share);
    const float besideMost = std::min(0.6f, shareBeside) - 0.2f;
    const float own = (share < 0.0f ? 0.0f : shareMost) * 1.5f;
    const float beside = (shareBeside < 0.2f ? 0.0f : besideMost) * 2.5f;
    const float amount = own * beside;
    if (amount < 1e-10f)
        return;
    Frame016c1128 rest(frame60);
    /* a frame of its own, begun from the rest (0x13f4a54, 0x13f4a5c, ahead of the first key's read at
     * 0x13f4a64) and walked by the keys: nothing is stored into `rest` (rsp + 0x90) between its copy
     * (0x13f4a4b) and the third key's result (0x13f4da8) */
    Frame016c1128 placed(static_cast<const Float4Data &>(rest.unknown0),
                         static_cast<const Float4Data &>(rest.unknown10.xyzw));
    place(placed, placed, kept(0, 0));
    place(placed, placed, kept(1, 0));
    place(rest, placed, kept(2, 0));
    Frame016c1128 end(static_cast<const Float4Data &>(framesb0[3].unknown0),
                      static_cast<const Float4Data &>(framesb0[3].unknown10.xyzw));
    takeUnder(end, framesb0[2]);
    framesb0[3] = end;
    JointFrame013eb0a0 between;
    FUN_00f861d0(between, framesb0[2], rest, amount);
    framesb0[2].unknown0 = between.position;
    framesb0[2].unknown10.xyzw = between.rotation;
    place(framesb0[3], framesb0[2], framesb0[3]);
    aimAt(framesb0[1], framesb0[2].unknown0);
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

/* derived names: the types FUN_01035ba0 finds its components by (0x1035bf2, 0x1035d45, 0x1035da6,
 * 0x1035e06), the condor's model's (0x103738f) */
extern Type00503fb0 *D_57db090;
extern Type00503fb0 *D_5814678;
extern Type00503fb0 *D_5814e08;
extern Type00503fb0 *D_5829020;
extern Type00503fb0 *D_59453d8;

extern const char D_15ca12f[10]; /* "jt_Pelvis" */
extern const char D_15ca367[8];  /* "jt_Root" */
extern const char D_15ca27a[9];  /* "jt_Spine" */
extern const char D_15ca283[10]; /* "jt_Spine1" */
extern const char D_15ca28d[10]; /* "jt_Spine2" */
extern const char D_15cb266[10]; /* "jt_Spine3" */
extern const char D_15cb090[12]; /* "jt_LegUp_Lf" */
extern const char D_15cb083[13]; /* "jt_LegLow_Lf" */
extern const char D_15cb078[11]; /* "jt_Foot_Lf" */
extern const char D_15ca25a[10]; /* "jt_Toe_Lf" */
extern const char D_15cb0dd[12]; /* "jt_LegUp_Rt" */
extern const char D_15cb0d0[13]; /* "jt_LegLow_Rt" */
extern const char D_15cb0c5[11]; /* "jt_Foot_Rt" */
extern const char D_15ca264[10]; /* "jt_Toe_Rt" */
extern const char D_15c9d96[11]; /* "jt_AttachA" */
extern const char D_15c8db4[7];  /* "Condor" */
extern const char D_15c676f[21]; /* "cdrA_armor_crack_low" */
extern const char D_15c6784[20]; /* "cdrA_mask_crack_low" */

/* derived names: func_00f909f0.cpp's not written one */
void FUN_01046d70(View010ef7f0 *batch); /* leaf_01046d70.cpp */
void FUN_00f91500(Results013da830 *results, const Result013685a0 *hit, const Float4A *from,
                  const Float4A *to, int mode);

/* derived name: whether the set's hits hold one for the foot. The mark comes by value: the base reads
 * it whole, eight bytes, where this is asked (0x1038f7d, 0x1039190), and apart from the read of its
 * flags alone ahead of it (0x1037fe2, 0x1037fe9). */
static inline bool holdsHit(FootMark mark)
{
    return (mark.flags & 2) != 0;
}

/* the ground's normal there: the ray's own, upright without one, or the set's where that is
     * nearer (0x10378e2 to 0x10379b3). INFERRED, that it is a function as share() and point() are:
     * the base reads the upright one as two halves beside the ray's lanes (0x103791f to 0x1037939);
     * the same statements written where it is asked for part from the base at 0x10378e2, an address
     * made for each lane in place of the halves */
inline Float4A FootHits::normal(int foot) const
{
    Float4A normal(VECTOR_Y);
    float share = 2.0f;
    if (marks[foot].flags & 1) {
        normal = rays[foot].record20.unknown0;
        share = rays[foot].record20.unknown10;
    }
    if ((marks[foot].flags & 2) && share > hit(foot).unknown0.w) {
        const Float4A &nearer = hit(foot).unknown0;
        normal = Float4A(nearer.x, nearer.y, nearer.z, 1.0f);
    }
    return normal;
}

/* derived name: a ray's hit as a query's result (0x1038658 to 0x103882a) */
static inline void takeRay(Result013685a0 &result, const Member013455b0 &ray)
{
    const float along = ray.record20.unknown10;
    if (0.0f > along || along > 1.0f)
        return;
    result.found = 1;
    result.object = ray.record20.unknown78.get();
    result.range18 = ray.record20.unknown68;
    result.pair60.unknown0 = ray.record20.unknown14;
    result.point = lerpPoint(ray.rotation0, ray.rotation10, along);
    result.unknown40 = ray.record20.unknown0;
    result.setKind();
}

/* derived name: the point under a foot (0x1038c3c to 0x1038e11). It is made ahead of the test
 * (0x1038cb1): the ray's two ends, their differences and w are read once for both ways
 * (0x1038cb3 to 0x1038ce2); where it is blended with the frame the foot stands in it is asked for
 * again (0x1038d67 to 0x1038dca), only then its share read (0x1038dc2), and written over whole
 * (0x1038e08). Without a hit it is the place kept for the foot, read with a float's alignment
 * (0x1038d4f). INFERRED, that it is a function: the base holds the point as one vector of integers
 * (gathered at 0x1038d06 to 0x1038d22, its y taken at 0x1038fac), the mark of four lanes copied from
 * each arm's own value; the same arms written in the loop keep them floats. */
inline Float4A Object016c0ed8::underFoot(const FootHits &found, int foot, bool isHit, bool isFree,
                                         const Frame016c1128 &stand) const
{
    if (isHit) {
        Float4A point(found.point(foot));
        if (!isFree) {
            const Float4A under(found.point(foot));
            const float share = unknown1810[foot];
            /* one expression: what is left of the share is made ahead of the lanes it multiplies
             * (0x1038dce, 0x1038df0 and 0x1038dfa stand in one register, taken while the sum of x
             * and the share are held) */
            Vector4 blend;
            blend.v = _mm_set1_ps(1.0f - share) * Vector4(under.x, under.y, under.z, under.w).v +
                      _mm_set1_ps(share) * Vector4(stand.unknown0).v;
            point = blend;
        }
        return point;
    }
    return Float4A(feeta90.at(foot).place);
}

/* derived name: the kind of ground at a hit, -1 where its object has no such component (0x10379e4
 * to 0x1037aca, 0x1039043 to 0x1039126) */
static inline int groundOf(const FootHits &found, int foot)
{
    const Entry013685a0 &hit = found.hit(foot);
    /* the part hit, read ahead of the object's index (0x1037a04 and 0x1037a08; 0x1039065 and
     * 0x1039069) and kept over the look-up (0x1037a11, 0x1037aa7; 0x1039072, 0x1039101) */
    const int part = hit.unknown70;
    Object016b85e0 *node = found.hits->objects.at(hit.object)->node;
    Object01343880 *attributes = node->component(D_57ca3d0);
    return attributes ? wordsOf(attributes)->value(0, part) : -1;
}

/* derived name: whether the object under a foot, or one it stands in, is a crack of the condor's
 * armor or mask (0x1038e1d to 0x1038f51) */
static inline int isCrack(const Object016b85e0 *node)
{
    for (; node; node = node->parent) {
        static Name D_5ad04b8(D_15c676f, false);
        if (node->name210 == D_5ad04b8)
            return 1;
        static Name D_5ad04c8(D_15c6784, false);
        if (node->name210 == D_5ad04c8)
            return 1;
    }
    return 0;
}

/* derived name: the state of a foot drawn in a colour: nothing in this build; the palette is made
 * for its argument (0x1037b24, 0x1037d59, 0x1037e7b) */
static inline void drawState(int, const Float4A &) {}

/* derived name: a point put at another height and taken into a frame, as pointInto() does
 * (0x1039d7a to 0x1039df1, 0x1039e63 to 0x1039f07). A function of its own: both raises have its
 * local in one place of the frame, [rsp + 0x240], and the point is read behind the local's start */
static inline AxisValue01353470 raisedInto(const Frame016c1128 &frame, const Float4A &point,
                                           float height)
{
    Float4A moved(point.x, height, point.z, point.w);
    const float x = moved.x - frame.unknown0.x;
    const float y = moved.y - frame.unknown0.y;
    const float z = moved.z - frame.unknown0.z;
    moved.x = x;
    moved.y = y;
    moved.z = z;
    FUN_0135b050(&frame.unknown10, &moved);
    return moved;
}

/* derived name: the frames a leg's keys were moved to laid in the model's poses (0x1039971 to
 * 0x1039aa3, 0x1039aa9 to 0x1039bdb) */
static inline void layPoses(Track016d5458 &leg)
{
    for (unsigned i = 0; i < leg.size(); ++i) {
        const int key = i; /* the members take it signed (0x1039998, 0x1039ad0) */
        const u32 *bones = leg.bones();
        const Frame016c1128 &frame = leg.kept(key, 1);
        /* the bone's index is read behind the frame's place and shifted ahead of the rotation's
         * lanes (0x10399ad, 0x10399b1, 0x10399bc; 0x1039ae5, 0x1039ae9, 0x1039af4) */
        const int bone = bones[key];
        Object016c0ed8 *model = leg.posed();
        /* the rotation's four lanes are read together ahead of the squares (0x10399c0 to 0x10399cf,
         * 0x1039af8 to 0x1039b07): taken by value, as the position below */
        const Float4A rotation(frame.unknown10.xyzw);
        model->setRotation(bone, rotation, false);
        /* a local assigned whole and assigned on whole: one slot (rsp + 0xf0) stored at 0x1039a76
         * and 0x1039bae and read back at 0x1039a86 and 0x1039bbe, behind the poses' load
         * (0x1039a7f, 0x1039bb7); w is set in the pose behind it (0x1039a94, 0x1039bcc) */
        Float4A position;
        position = frame.unknown0;
        Float4A &out = model->poses[bone].transform.position;
        out = position;
        out.w = 1.0f;
    }
}

/* derived name: the owner's rate under the instance's name (0x1035f00 to 0x1035fa4, 0x1036177 to
 * 0x1036208) */
inline void Object016c0ed8::readRate()
{
    unknown194.rate1b0 = owner28->rateOf(name21c)->values.state;
    unknown194.rate1b4 = owner28->rateOf(name21c)->values.direction;
}

/* derived name: a leg drawn for the debug view (0x1039760 to 0x10397b0, 0x1039913 to 0x103995b).
 * The colour is made in the call's own arguments (the table's slot is read ahead of the palette's
 * guard: 0x1039689 and 0x103968d, 0x103983c and 0x1039840) and is an object of this function: both
 * legs write the one slot (rsp + 0xf0: 0x1039773 to 0x103978c, 0x103991e to 0x1039937), which
 * other locals of the caller share outside the two legs. */
static inline void drawLeg(Track016d5458 &leg)
{
    leg.FUN_001af750(solid(debugColor(0)),
                     static_cast<const Track016d54f8 *>(leg.owner)->instance()->debugBits(4),
                     0.015f);
}

/* derived name: whether a foot stays where it stands: the body still in the same animation and at
 * rest, the leg's third bone near where it was (0x1037b1c to 0x1037fe2). The foot's ground is
 * reached behind the names' test (0x1037d29). The leg's kept frame is chosen behind the other
 * tests (0x1037e86, 0x1037e8d). A colour is asked for on entry, ahead of the name (the palette's
 * guard read at 0x1037b24, its table filled at 0x1037b49 to 0x1037be0), and by each way out (read
 * at 0x1037d59, 0x1037e7b and, for the last test's two, 0x1037ec7). INFERRED, the entry's number
 * and state: the draw is empty here and nothing reads them. The foot's number is an int (the
 * loop's one movsxd of it, 0x1037d26, read at 0x1037d29 and 0x1037e93). */
inline int Object016c0ed8::staysPut(int foot)
{
    drawState(0, debugColor(6));
    const Name before(name1180);
    if (componentc0) {
        const CharacterAnimationExt *played =
            static_cast<const CharacterAnimationExt *>(componentc0);
        if (played->unknown47f0.size() && played->unknown47f0.at(0))
            name1180 = played->parts.at(0)->name;
        else
            name1180 = Name();
    }
    if (!(before == name1180)) {
        drawState(0, debugColor(6));
        return 0;
    }
    if (!collections1190[foot].holds() ||
        lengthSquared(unknown1040.x, unknown1040.y, unknown1040.z) > 1e-10f) {
        drawState(0, debugColor(6));
        return 0;
    }
    const Float4A &now = foot == 0 ? trackd50.kept(2, 0).unknown0 : tracke90.kept(2, 0).unknown0;
    const Float4A &last = reinterpret_cast<const Float4A &>(unknown17f0[foot]);
    if (lengthSquared(now.x - last.x, now.y - last.y, now.z - last.z) > 0.04f) {
        drawState(0, debugColor(6));
        return 0;
    }
    drawState(1, debugColor(4));
    return 1;
}

/* derived name: a vector of three lanes, the fourth not set. The base clears +0xfe0, +0xff0,
 * +0x1040 and +0x1050 with a 16-byte store each (0x103732a, 0x1037333, 0x1037359, 0x1037362):
 * zeros in all four lanes would be cleared as one block. The same function stands in
 * leaf_01407640.cpp and leaf_013e2650.cpp (0x1407652, 0x13e266a). */
static inline Vec4 vector3(float x, float y, float z) /* derived name */
{
    Vec4 v;
    lane(v, 0) = x;
    lane(v, 1) = y;
    lane(v, 2) = z;
    return v;
}

/* derived name: 0x1038488 to 0x1038853: what is under a foot kept in its results, the ray's own share
 * or the hit, in the turn of the leg's third frame. INFERRED, that it is a function: the leg's frames'
 * block is read at 0x1038488 and read again for its release (0x10388d4), where the sets' block, read
 * at 0x103885b, is carried over the same calls to its release (0x10389a4). The foot's number is as wide
 * as a pointer: the base indexes by it with no widening of its own (0x10384af, 0x10384ca, 0x1038506,
 * 0x10385d3), where staysPut()'s int is widened (0x1037d26) */
void layFoot(Results013da830 &results, Track016d5458 &leg, const FootHits &found, unsigned long i)
{
    const Frame016c1128 foot(leg.frame(2));
    /* the point set lane by lane (0x103855e to 0x1038589), the turn assigned whole
     * from the frame's own copy (0x10384a3 to 0x10384ab, 0x1038585 to 0x1038594) */
    const Float4A point(found.point(i));
    Float4A turn;
    turn = foot.unknown10.xyzw;
    const FootMark &mark = found.marks[i];
    /* whether the ray's own share is the one taken: 0 ahead of the test of bit 0
     * (0x1038590), 1 in its arm (0x10385af), asked for the second arm (0x1038633) */
    int ofRay = 0; /* derived name */
    float along = 2.0f;
    if (mark.flags & 1) {
        ofRay = 1;
        along = found.rays[i].record20.unknown10;
    }
    if ((mark.flags & 2) && along > found.hit(i).unknown0.w) {
        /* read a second time (0x10385d3, 0x10385f0), ahead of the results' let-go (0x1038605), and
         * handed on behind it (0x1038617) */
        const int index = found.held(i).index;
        results.clear();
        const Result013685a0 result(*found.hits, index);
        FUN_00f91500(&results, &result, &point, &turn, 2);
    } else if (ofRay) {
        results.clear();
        Result013685a0 result;
        takeRay(result, found.rays[i]);
        FUN_00f91500(&results, &result, &point, &turn, 1);
    }
}

/* derived name: a foot laid on what is under it and its leg's third place kept (0x1038488 to
 * 0x1038881). The leg is a copy that nothing changes (made ahead of 0x1038488, let go from
 * 0x103888a to 0x10389f9). INFERRED, that it is a parameter handed on by value. */
inline void Object016c0ed8::layLeg(Track016d5458 leg, const FootHits &found, int foot)
{
    layFoot(collections1190[foot], leg, found, foot);
    unknown17f0[foot] = Vector4(leg.kept(2, 0).unknown0);
}

/* derived name: a foot put on the ground, and whether there is a hit under it (0x1037fe2 to
 * 0x10389fe). Without one nothing holds the foot; a foot that moved is laid on what is under it
 * now. INFERRED, that it is a function: the leg's place in the frame (rsp + 0x100) is given to the
 * stand made behind it (0x1038a15), and that the mark is read in it: its flags are tested where
 * they lie, both times (0x1037fe2, 0x1037fe9). */
inline void Object016c0ed8::groundFoot(int foot, const FootHits &found, int &stays, int &hits)
{
    if (!found.marks[foot].flags || !holdsHit(found.marks[foot])) {
        /* the two let go side by side behind the call, the hit first (0x103801a), then the stay
         * (0x103801d) */
        collections1190[foot].clear();
        hits = 0;
        stays = 0;
        return;
    }
    /* set ahead of the test (0x1038025, 0x1038028) */
    hits = 1;
    if (!stays)
        layLeg(foot == 0 ? trackd50 : tracke90, found, foot);
}

/* derived name: the instance bound to the context's node, in line in FUN_01035ba0 (0x1035bd7 to
 * 0x1035e86). INFERRED, that it is a function: the reference handed to the holder (rsp + 0x100:
 * 0x1035c8b) has ended where the later places on rsp + 0x100 are made. */
inline void Object016c0ed8::bindTo(Object016b85e0 *node)
{
    componentc0 = node->componentInLine(D_57db090);
    unknown250 = node;
    Owner00f707b0 *first = static_cast<Owner00f707b0 *>(owner.get());
    unknown258 = first->unknownb8;
    first->held.add(Ref00503fb0<Object016b9108>(this));
    componentc8 = node->componentInLine(D_5814678);
    componentd0 = node->componentInLine(D_5814e08);
    componentd8 = node->componentInLine(D_5829020);
    unknown260 = static_cast<Owner00f707b0 *>(owner.get());
    unknown268 = static_cast<FadeOwned01052d30 *>(owner.get());
}

/* derived name: the track's offset from the walk over the instance's period, in line in FUN_01035ba0
 * (0x1039299 to 0x1039339). INFERRED, that it is a function: the walk's vector (rsp + 0x100:
 * 0x103929e) has ended where the feet (0x10394a0) and the root (0x1039c62) are made in its place. */
inline void Object016c0ed8::offsetByWalk()
{
    Float4A walk;
    FUN_013e5710(walk, this);
    const float period = owner28->rateOf(name30)->values.step;
    track270.setOffset(Float4A(period * walk.x, period * walk.y, period * walk.z, walk.w));
}

/* derived name: the feet laid on their planes and the legs moved to them, in line in FUN_01035ba0
 * (0x10393c5 to 0x1039bf0). What is returned is how far the body goes down, nothing where the step
 * is not taken: that zero is made behind the first of the two tests (0x10393cd), apart from the one
 * its caller has made already (0x10393bb). */
inline float Object016c0ed8::stepLegs() /* derived name */
{
    if (isDisabled(1) || track270.kind() == 7)
        return 0.0f;
    /* the step is read in each arm (0x10393fd and 0x1039fc0) and summed in each: the
     * first store is through `this` (0x1039439), the bounded one through the address
     * both arms made (0x1039416, 0x1039466) */
    if (planes10c0[0].unknown24 || planes10c0[1].unknown24)
        unknown1164 += track270.step() * 2.0f;
    else
        unknown1164 += track270.step() * -0.5f;
    /* by reference to one of the three (0x1039416 to 0x1039466: the two bounds stand in
     * the frame, rsp + 0xec and rsp + 0xe8, the select takes an address and the value
     * is copied through it): main's clampTo */
    unknown1164 = clampTo(unknown1164, 0.0f, 1.0f);
    if (track270.isRestarted())
        unknown1164 = 0.0f;
    Frame016c1128 feet[2];
    float drops[2];
    for (int i = 0; i < 2; ++i) {
        /* the frame handed back has no name: its place in the frame (rsp + 0x240: 0x1039484,
         * 0x10394d4, 0x1039517) is not given to the hip, which is made behind the loop in a place
         * of its own (rsp + 0xc0: 0x103959f) */
        feet[i] = FUN_01045bf0(planes10c0[i], i, &drops[i]);
    }
    FUN_01047160(&unknown1160, fabsf(drops[1]) < fabsf(drops[0]) ? drops[1] : drops[0], 6.0f,
                 track270.step());
    if (track270.isRestarted())
        unknown1160 = 0.0f;
    Frame016c1128 hip(trackc60.frame(0));
    const int bone = trackc60.bone(0);
    FUN_013ce2d0(&hip.unknown0, bone, poses);
    FUN_013ce660(&hip.unknown10, bone, poses);
    /* each leg moved with the hip so that its foot reaches its frame, the two one after
     * the other in line (0x10395fb to 0x10397b0, 0x10397b3 to 0x103995b): a function
     * called twice stays a function under this compiler (measured, round 2578B) and
     * the base has none. Each leg is reached through a reference of its own: its calls
     * go through the table (0x103964b, 0x1039665, 0x1039683, 0x10397b0; 0x1039803,
     * 0x1039818, 0x1039836, 0x103995b) and its address is made behind its own test
     * (0x1039603, 0x10397bb). Each leg's draw is drawLeg(), in line. */
    Track016d5458 &first = trackd50; /* derived name */
    first.shiftFrames();
    first.FUN_013e7660(hip);
    first.Object016d5458::toWorld(0);
    first.reachTo(feet[0]);
    first.FUN_013f4950();
    first.FUN_013f51e0();
    first.toLocal(1);
    drawLeg(first);
    Track016d5458 &second = tracke90; /* derived name */
    second.shiftFrames();
    second.FUN_013e7660(hip);
    second.Object016d5458::toWorld(0);
    second.reachTo(feet[1]);
    second.FUN_013f4950();
    second.FUN_013f51e0();
    second.toLocal(1);
    drawLeg(second);
    if (unknown1164 > 0.0f) {
        layPoses(trackd50);
        layPoses(tracke90);
    }
    return isDisabled(0x40) ? unknown1160 : 0.0f;
}

/* derived name: what the first pass 1 sets up, in line in FUN_01035ba0 (0x1036317 to 0x1037696): the
 * tracks and their bones, the rest cleared. INFERRED, that it is a function:
 * the legs' colour and bounds stand in the frame (rsp + 0xf0, rsp + 0xe8: 0x1039760, 0x103941d) above
 * the foot (rsp + 0xc0: 0x1038495), so stepLegs() came in line behind layFoot(), and it does so only
 * where the joints' fifteen look-ups have come in line ahead of both, in a function of their own. */
void Object016c0ed8::setUp()
{
    /* 0x1036317 to 0x103665a: the feet and the tracks */
    unknownfd0 = 0.0f;
    feeta90.resize(2);
    /* the test of the block's tag kept (0x1036520; the sibling's own two at 0x1288c8d) */
    entriesc40.setSizeOwned(2);
    track270.FUN_013e8390(reinterpret_cast<FadeModel013d4610 *>(this),
                          &owner28->rateOf(name30)->values);
    slopeab0.track = &track270;
    feeta90.at(0).track = &track270;
    feeta90.at(1).track = &track270;
    trackc60.owner = &track270;
    trackd50.owner = &track270;
    tracke90.owner = &track270;

    /* 0x103665a to 0x1036b5d: the spine */
    trackc60.FUN_013f5e70(this, 3, 0, 2);
    trackc60.setBone(0, jointIndex(Name(D_15ca12f)));
    trackc60.setBone(1, jointIndex(Name(D_15ca367)));
    trackc60.setBone(2, jointIndex(Name(D_15ca27a)));
    trackc60.setBone(3, jointIndex(Name(D_15ca283)));
    trackc60.setBone(4, jointIndex(Name(D_15ca28d)));
    trackc60.setBone(5, jointIndex(Name(D_15cb266)));
    trackc60.unknownc8 = &recordb60;
    trackc60.unknownd0 = &recordbd0;
    const int at = trackc60.keptIndex();
    for (unsigned i = 0; i < trackc60.size(); ++i) {
        /* read once a key (0x1036afd), ahead of the frames and the bones (0x1036b04,
         * 0x1036b0b), and read through twice (0x1036b19, 0x1036b3e) */
        Object016c0ed8 *const posed = trackc60.posed();
        Frame016c1128 &frame = trackc60.kept(i, at);
        const int bone = trackc60.bone(i);
        frame.unknown10 = posed->model->transforms->at(bone).rotation;
        frame.unknown0 = posed->model->transforms->at(bone).position;
    }

    /* 0x1036b5d to 0x10371dc: the legs */
    trackd50.FUN_013f66a0(this, 0, 3, 0, 2);
    trackd50.setBone(0, jointIndex(Name(D_15cb090)));
    trackd50.setBone(1, jointIndex(Name(D_15cb083)));
    trackd50.setBone(2, jointIndex(Name(D_15cb078)));
    trackd50.setBone(3, jointIndex(Name(D_15ca25a)));
    trackd50.FUN_01047010();
    tracke90.FUN_013f66a0(this, 1, 3, 0, 2);
    tracke90.setBone(0, jointIndex(Name(D_15cb0dd)));
    tracke90.setBone(1, jointIndex(Name(D_15cb0d0)));
    tracke90.setBone(2, jointIndex(Name(D_15cb0c5)));
    tracke90.setBone(3, jointIndex(Name(D_15ca264)));
    tracke90.FUN_01047010();

    /* 0x10371dc to 0x1037318 */
    slopeab0.unknown8 = &recordb60;
    slopeab0.unknown10 = &recordbd0;
    slopeab0.setReach(0, trackd50.reach());
    slopeab0.setReach(1, tracke90.reach());
    recordb60.unknown50.v = trackd50.kept(0, 2).unknown0.vector();
    recordb60.unknown60.v = tracke90.kept(0, 2).unknown0.vector();
    recordbd0.unknown50.v = trackd50.kept(0, 2).unknown0.vector();
    recordbd0.unknown60.v = tracke90.kept(0, 2).unknown0.vector();
    unknownfd4 = jointIndex(Name(D_15c9d96));

    /* 0x1037318 to 0x1037498: the rest cleared, the condor's variables found */
    _mm_store_ps(&unknownfe0.x, vector3(0.0f, 0.0f, 0.0f));
    _mm_store_ps(&unknownff0.x, vector3(0.0f, 0.0f, 0.0f));
    unknown1168 = 0.0f;
    unknown1004 = 0.0f;
    for (int i = 0; i < 11; ++i)
        unknown1008[i] = 0;
    unknown1034 = 0.0f;
    _mm_store_ps(&unknown1040.x, vector3(0.0f, 0.0f, 0.0f));
    _mm_store_ps(&unknown1050.x, vector3(0.0f, 0.0f, 0.0f));
    unknown1060 = 0;
    Object016b85e0 *condor = findNamed<Object016b85e0>(Name(D_15c8db4), D_59453d8);
    /* the count is dropped through the one address (0x103744a, 0x1037494) */
    unknown1060 = condor ? condor->findComponent(D_57db6d8) : 0;

    /* 0x103749f to 0x1037696 */
    unknown10b0 = -1;
    unknown1160 = 0.0f;
    unknown1164 = 0.0f;
    for (int i = 0; i < 2; ++i) {
        const Float4A unit(VECTOR_W);
        frames1070[i].unknown0 = unit;
        frames1070[i].unknown10.xyzw = unit;
    }
    for (int i = 0; i < 2; ++i) {
        unknown116c[i] = 0;
        unknown1174[i] = 0.0f;
    }
    unknown117c = 30.0f;
    static Name D_5ad0458;
    name1180 = D_5ad0458;
    for (int i = 0; i < 2; ++i) {
        collections1190[i].clear();
        unknown17f0[i] = Vector4();
        unknown1810[i] = 0.0f;
    }
    DisableFlag |= 0x200;
    DebugFlag |= 1;
    active22c = 1;
}

/* derived names: one step of the instance, the run of tlg_game_object016c1520's FUN_010e9860 over
 * its own members: bound and set up in its first pass 1, its first pass handed to FUN_01039fe0;
 * in the others the ground under each foot taken from the rays cast before, the legs moved to it
 * and the body moved by what they went down. */
// NONMATCHING: its size is not the base's 17,471 bytes (round 2700B).
// The track's slot 0 is typed for another model: the cast at its call has to go before a row.
void Object016c0ed8::FUN_01035ba0(Context016b4560 *context) /* derived name */
{
    const int pass = context->pass678;

    /* 0x1035bd7 to 0x1035e86: the first pass 1 binds the instance to the context's node */
    if (pass == 1) {
        if (!unknown230)
            bindTo(context->node);
    } else if (!active22c)
        return;

    /* 0x1035e86 to 0x1035ebf */
    Owner00f707b0 *holder = static_cast<Owner00f707b0 *>(owner.get());
    if (!holder || !componentc0 || holder->unknownb0 || unknown194.unknown1ac)
        return;

    /* 0x1035ebf */
    FUN_013cd810(context, holder, name21c, pass != 2);
    if (pass == 1 && !unknown230) {
        /* 0x1035fc0 to 0x1036317: the rate and the slots */
        holder->startRate(name21c);
        readRate();
        makeSlots();

        /* 0x1036317 to 0x1037696 */
        setUp();
    } else {
        /* 0x1035f00 to 0x1035fbb */
        readRate();
        resetSlots();
    }

    /* 0x10376a1 */
    if (unknown220)
        return;
    if (pass == 1) {
        /* 0x10376c6 to 0x1037753: the rays cast */
        FUN_01039fe0();
        const int count = array108.size();
        for (int i = 0; i < count; ++i) {
            Element013cd320 &element = array108[i];
            const unsigned rayCount = element.unknown8;
            if (rayCount) {
                View010ef7f0 view = {element.unknown0, rayCount, 0, element.unknown14};
                FUN_01046d70(&view);
            }
            if (array108[i].unknown20)
                FUN_013cdc40(&array108[i]);
        }
    } else {
        if (unknown10b0 != -1) {
            /* 0x1037769 to 0x1037877: what the rays and the set of hits found, by foot */
            const unsigned index = unknown10b0;
            unsigned count = 0;
            const Member013455b0 *rays = 0;
            if (array108.size() > index) {
                rays = array108.at(index).unknown0;
                count = array108.at(index).unknown8;
            }
            FootHits found(rays, count, array108.at(index).ref18.get());

            for (int i = 0; i < 2; ++i) {
                /* 0x1037af2 */
                if (track270.isRestarted())
                    collections1190[i].clear();

                /* 0x1037b1c to 0x1037fe2: whether the foot stays where it stands: the body still
                 * in the same animation, the third bone near where it was */
                int stays = staysPut(i);

                /* 0x1037fe2 to 0x10389fe: without a hit nothing holds the foot; a foot that moved
                 * is put on what is under it now */
                int hits;
                groundFoot(i, found, stays, hits);
                const bool isHit = hits != 0;

                /* 0x1038a01 to 0x1038c3a: the frame it stands in, let go where the ray is over 0.1
                 * from it on the ground */
                Frame016c1128 stand(Float4Data(VECTOR_W.data()), Float4Data(VECTOR_W.data()));
                bool isFree = true;
                if (stays && collections1190[i].holds() && collections1190[i].FUN_013da3f0()) {
                    collections1190[i].FUN_013da610(stand);
                    isFree = false;
                    if (isHit) {
                        /* the frame's place is read first (0x1038ad1, 0x1038ada), ahead of the
                         * length down the ray, and taken from the point (0x1038b58, 0x1038b5c) */
                        const Float4A place(stand.unknown0);
                        const Float4A point = found.point(i);
                        const float x = point.x - place.x;
                        const float z = point.z - place.z;
                        if (sqrtf(z * z + x * x) > 0.1f) {
                            collections1190[i].clear();
                            unknown1810[i] = 0.0f;
                            isFree = true;
                        }
                    }
                }
                if (isFree)
                    unknown1810[i] = 0.0f;
                else
                    FUN_01047160(&unknown1810[i], 1.0f, 9.0f, track270.step());

                /* 0x1038c3c to 0x1038e11 */
                const Float4A point(underFoot(found, i, isHit, isFree, stand));

                /* 0x1038e11 to 0x1038f54 */
                const FootMark &mark = found.marks[i];
                int crack = 0;
                if (mark.flags & 2)
                    crack = isCrack(found.hits->objects.at(found.hit(i).object)->node);

                /* 0x1038f54 to 0x103915b: the height the plane is awaited at */
                FootPlane010391bd &plane = planes10c0[i];
                if ((plane.flags & 2) && holdsHit(mark)) {
                    /* the difference or its negation (0x1038fb6 to 0x1038fc3) */
                    const float ground = point.y;
                    const float height = plane.point.y - ground;
                    if ((height > 0.0f ? height : -height) > _pred_after_threshold) {
                        unknown116c[i] = 0;
                    } else {
                        unknown116c[i] = 1;
                        /* the plane's height is read ahead of the test (0x1038ff7, 0x1038ffb) and
                         * taken from the ground behind it (0x1039014) */
                        const float last = plane.point.y;
                        const float rate = track270.isRestarted() ? 0.0f : unknown117c;
                        unknown1174[i] = rate * (ground - last) * track270.step() + ground;
                    }
                    if (!crack) {
                        float sink = 0.0f;
                        if (mark.flags & 2) {
                            switch (groundOf(found, i)) {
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
                        unknown1174[i] += sink;
                    }
                } else {
                    unknown116c[i] = 0;
                }

                /* 0x103915b to 0x10391dc */
                /* written out, as the length at 0x1046a5b is: z is read behind the first sum
                 * (0x103917a, 0x103917e) */
                const float speed2 = unknown1040.x * unknown1040.x + unknown1040.y * unknown1040.y +
                                     unknown1040.z * unknown1040.z;
                if (plane.flags & 2) {
                    /* asked ahead of the speed's test (0x1039190 to 0x10391a1) */
                    const bool isHeld = holdsHit(mark);
                    if (speed2 < 1e-10f && !isHeld)
                        plane.unknown2c = 1;
                }
                if (speed2 >= 1e-10f || track270.isRestarted())
                    plane.unknown2c = 0;

                /* 0x10391dc to 0x103924e, 0x10378c7 to 0x1037ad7: the plane put back, then made
                 * from what is under the foot */
                plane.point = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
                plane.normal = Float4A(VECTOR_Y);
                plane.flags = 0;
                plane.unknown24 = 0;
                plane.unknown28 = 0;
                if (mark.flags && !plane.unknown2c) {
                    plane.point = point;
                    plane.normal = found.normal(i);
                    /* the mark is taken by value behind the normal: its flags are read once, four bytes
                     * (0x10379d3), stored (0x10379d7) and tested (0x10379dc): the test is of what was read
                     * here and not of the first read (0x103922d, tested at 0x1037968); the hit's index is
                     * read from the marks again behind it (0x10379e9) */
                    const FootMark held = found.held(i);
                    plane.flags = held.flags;
                    plane.unknown28 = crack;
                    if (held.flags & 2)
                        plane.unknown24 = groundOf(found, i);
                } else {
                    plane.flags = 0;
                }
            }
            unknown10b0 = -1;
            delete[] found.marks;
        }

        /* 0x103927c */
        unknown117c = track270.pace()->rate;
        if (track270.pace()->state) {
            /* 0x1039299 to 0x10393b3: the walk's offset */
            offsetByWalk();
            if (componentd0) {
                /* the given offset is asked LAST: its value is read first (0x1039342) and tested
                 * behind the three of the walk (0x1039349, 0x1039353, 0x103935d: at 0x1039367). A
                 * bool: the one test is asked at both ends, at 0x1039367 and as a byte made ahead
                 * of the second plane's test (0x103938f to 0x10393a0) */
                const bool isGiven = unknown1008[9] != 0;
                if (!isDisabled(1) && track270.kind() != 7 && !unknown1008[3]) {
                    /* a value: the byte made at 0x1039391 ahead of the second plane's test and
                     * read behind it (0x103939e) */
                    const bool stays = /* derived name */
                        !planes10c0[0].unknown24 && !planes10c0[1].unknown24 && !isGiven;
                    if (!stays)
                        track270.setOffset(
                            static_cast<const Object016ac7c8 *>(componentd0)->posDelta);
                } else if (isGiven) {
                    /* 0x1039367: the word itself, tested where the walk's three fail */
                    track270.setOffset(static_cast<const Object016ac7c8 *>(componentd0)->posDelta);
                }
            }

            /* 0x10393b3 to 0x1039bf0: the feet and the legs */
            float drop = 0.0f;
            if (!unknown1008[3])
                drop = stepLegs();

            /* 0x1039bf0 to 0x1039f50: the body moved up and down with them */
            /* the four lanes zeroed whole and the second set in the arm; the owner's member
             * takes them as plain data: x a dword, y from its register, z and w ONE quadword
             * (0x1039f57, 0x1039f61, 0x1039f69) */
            Float4Data raised = {0.0f, 0.0f, 0.0f, 0.0f};
            /* the owner's word is made a value ahead of the test of [7] (0x1039c08, 0x1039c0b), an
             * int (0x1039c19) that one block clears for [8] and for [7] both (0x1039c15, entered from
             * 0x1039bf8 and 0x1039c13), tested once behind the join (0x1039c20). INFERRED, that the
             * product is taken ahead of that test (0x1039c31 stands behind it in the base) */
            /* the owner is read from its member at each use (0x103936d, 0x1039bfa, 0x1039c90,
             * 0x1039f50: a load of +0x268 beside each): no local holds it */
            int isMoved = unknown268->unknown1d4 != 1;
            if (unknown1008[8] == 1 || unknown1008[7] == 1)
                isMoved = 0;
            /* +0x2d0 is the one loaded, +0x2f0 the one multiplied by (0x1039c31, 0x1039c3a) */
            const float share = track270.scale80() * track270.share60();
            if (isMoved && share >= 0.00001f) {
                Frame016c1128 root;
                Float4A position(0.0f, 0.0f, 0.0f, 0.0f);
                const float height = track270.offset().y;
                const int above = unknown268->unknown198;
                FUN_013ce2d0(&root.unknown0, above, poses);
                FUN_013ce660(&root.unknown10, above, poses);
                FUN_013ce2d0(&position, track270.bone(), poses);
                const float lift = height - drop;
                const float top = lift + frames1070[0].unknown0.y;
                raised.y = top - position.y;
                position = raisedInto(root, position, top);
                /* the bone's index is read once and handed on (0x1039df8, 0x1039e0f, 0x1039e23), the
                 * poses' pointer once (0x1039dff) */
                const int bone = track270.bone();
                Float4A &out = poses[bone].transform.position;
                out = position;
                out.w = 1.0f;
                FUN_013d0160(&world, bone, 1);
                if (!unknown1008[2]) {
                    Float4A attached(0.0f, 0.0f, 0.0f, 0.0f);
                    FUN_013ce2d0(&attached, unknownfd4, poses);
                    attached = raisedInto(root, attached, lift + frames1070[1].unknown0.y);
                    /* as above (0x1039f0e, 0x1039f25, 0x1039f39; the pointer 0x1039f15) */
                    const int attachedBone = unknownfd4;
                    Float4A &attachedOut = poses[attachedBone].transform.position;
                    attachedOut = attached;
                    attachedOut.w = 1.0f;
                    FUN_013d0160(&world, attachedBone, 1);
                }
            }
            unknown268->unknown1cb0.data() = raised;
        } else {
            /* 0x103936d */
            unknown268->unknown1cb0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        }

        /* 0x1039f74 */
        FUN_013cd5c0();
    }

    /* 0x1039f7e */
    if (pass == 2 && !unknown230)
        unknown230 = 1;
}
