/* src/game/unknown/leaf_01282210.cpp: a point laid on a plane, and the first
 * text of the function that calls it. */
#include "tlg_game_object016c2e58.h"
#include "tlg_game_aimslot00fef530.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_clamp.h"
#include "tlg_game_debug_draw.h"
#include "tlg_game_debugcolor013e8e90.h"
#include "tlg_game_frame.h"
#include "tlg_game_localframe.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_placeframe.h"
#include "tlg_game_query01345900.h"
#include "tlg_game_rayhit013455b0.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_game_walkoffset013e5710.h"
#include "tlg_game_walkoffsetstate013e5710.h"
#include "tlg_device_thunk.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* FUN_0128e5a0: the point moved along the normal onto the plane through
 * another point; a normal without length leaves it. The normal and the plane's
 * point by reference: the link passes their lanes in xmm0 to xmm5. Never
 * inlined (D106): its nine calls are calls (the first at 0x1283f1e). */
static NOINLINE void FUN_0128e5a0(Float4A *point, const Float4A &normal,
                                  const Float4A &origin) /* derived name */
{
    if (fabsf(normal.x) < 1e-10f && fabsf(normal.y) < 1e-10f && fabsf(normal.z) < 1e-10f)
        return;
    const float scale =
        1.0f / sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
    const float x = normal.x * scale;
    const float y = normal.y * scale;
    const float z = normal.z * scale;
    const float d = -(point->x * x + point->y * y + point->z * z);
    const float distance = (x * origin.x + y * origin.y + z * origin.z) + d;
    const Float4A move(distance * x, distance * y, distance * z, 0.0f);
    *point = Float4A(point->x + move.x, point->y + move.y, point->z + move.z, point->w);
}

/* derived names: a value and a point walked toward a target at a speed (leaf_0128e1e0.cpp,
 * leaf_0128e2b0.cpp) */
void FUN_0128e1e0(float *value, float target, float speed, float step);
void FUN_0128e2b0(Vector4Loop *value, const Vector4Loop &target, float speed, float step);

/* derived name: a vector without what lies along a normal (leaf_0128ea60.cpp) */
void FUN_0128ea60(Float4A &out, const Float4 &v, float nx, float ny, float nz);

/* derived name: the batch of rays run (leaf_0128ddf0.cpp) */
void FUN_0128ddf0(View010ef7f0 *batch);

/* derived name: one of a foot's two frames drawn (leaf_0128e3b0.cpp) */
void FUN_0128e3b0(const Foot016c2ed8 *self, int first, const Float4A &colour, int enabled);

/* derived name: a point turned back by a rotation */
Float4A *FUN_0135b050(const Quaternion *rotation, Float4A *point);

/* derived name: a rotation made from a front and an axis, the identity where none is made
 * (0x1284e2a, 0x1284f85) */
static inline void turnFrame(Quaternion &rotation, const Float4A &front, Vector4Loop up)
{
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &front, 0.0f, 0.0f, 0.0f, up.v[0], up.v[1], up.v[2], 0x10)) {
        Vector4Loop turned;
        matrix.getRotation(turned);
        _mm_store_ps(&rotation.xyzw.x, turned.vector());
    } else {
        rotation.xyzw = Float4A(VECTOR_W);
    }
}

/* derived name: the angle between two directions of any length, in degrees, none where one
 * has no length (0x12839ec, 0x1286529) */
static inline float degreesApart(const Float4 &a, const Float4 &b)
{
    const float lengths =
        sqrtf(a.x * a.x + a.y * a.y + a.z * a.z) * sqrtf(b.x * b.x + b.y * b.y + b.z * b.z);
    float degrees = 0.0f;
    if (lengths >= 1e-10f) {
        const float cosine = (a.x * b.x + a.y * b.y + a.z * b.z) / lengths;
        degrees = acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
    }
    return degrees;
}

/* derived name: the way from one point to another, with the second's w (0x1285ee2, 0x1285f51) */
static inline Float4A wayTo(const Float4A &to, const Float4A &from)
{
    return Float4A(to.x - from.x, to.y - from.y, to.z - from.z, to.w);
}

/* derived name: a way turned into a frame's space, the frame a copy: its rotation stands in a place
 * of its own at each site (0x1285cc6, 0x1285d49, 0x1285ec5, 0x1285f38) */
static inline Float4A turnedInto(const Frame016c1128 frame, const Float4A &way)
{
    return directionInto(frame, way);
}

/* derived name: a frame drawn: the axis alone is left of it (0x1286be0, 0x1286cd9); the colours'
 * indexes leave no trace */
static inline void drawFrame(const Frame016c1128 frame, const Float4A &, int enabled)
{
    if (enabled)
        debugDrawVector(axisY(frame.unknown10.xyzw));
}

/* derived names: the point at a leg's end moved across an axis to under the leg's start
 * (0x1285fc4 to 0x1286087, 0x1286172 to 0x1286254) */
static inline Float4A pointUnder(const Float4A &start, const Float4A &end,
                                 const AxisValue01353470 &axis)
{
    const Float4A leg(start.x - end.x, start.y - end.y, start.z - end.z, start.w);
    Float4A across;
    FUN_0128ea60(across, leg.unaligned(), axis.x, axis.y, axis.z);
    return Float4A(end.x + across.x, end.y + across.y, end.z + across.z, end.w);
}

/* derived names: how far a leg's start stands over the height a leg of a length reaches from
 * its end (0x1286097 to 0x1286192, 0x128628d to 0x128637c) */
static inline float overReach(const Float4A &start, const Float4A &end, const Float4A &under,
                              float length)
{
    const float x = end.x - under.x;
    const float y = end.y - under.y;
    const float z = end.z - under.z;
    const float left = length * length - x * x - y * y - z * z;
    const float height = sqrtf(left < 0.0f ? 0.0f : left);
    const float upX = start.x - under.x;
    const float upY = start.y - under.y;
    const float upZ = start.z - under.z;
    return sqrtf(upX * upX + upY * upY + upZ * upZ) - height;
}

inline void Track016d7a88::walkShare(float &share, float target)
{
    FUN_0128e1e0(&share, target, 9.0f, control->step);
    if (restarted)
        share = target;
}

inline void Object016c2e58::offsetByWalk()
{
    Float4A walk;
    FUN_013e5710(walk, this);
    const float period = owner28->rateOf(name30)->values.step;
    track250.unknownc0 = Float4A(period * walk.x, period * walk.y, period * walk.z, walk.w);
}

// NONMATCHING: a first text of the stretches 0x1282210 to 0x1282510, 0x1282612 to 0x1282765 and
// 0x12835aa to 0x1286cee alone; the rest of the function is left out. This text is 15162 bytes
// against 23647; 1975 of its 2414 instructions align with the base's 3849, registers and frame
// slots hidden (round 3068F, in a mini's link). Open: at 0x1284c41 and 0x12853e3 the base hands
// over the foot's own rotation, this text a copy of it; the base reaches the foot from another
// induction (0x12853c5, ours by its own offset); at 0x1284f5b the base copies the normal whole,
// this text reads its lanes; VECTOR_W is two 8-byte words at 0x1284f00 and 0x1285050, here one
// load; at 0x1285ec5 and 0x1285f38 the rotation alone is left of the frame's copy, here its
// position too; at 0x1286868 the second frame is read by 8-byte words, here by lanes. The call at
// 0x1286d03, handed the frame at +0x270, is not written.
/* derived names: the track's three shares are walked to the record's (none
 * while the fade's state is 2), then its three at +0x8c to one, quicker while
 * it does not fade in; the first point of the first entry is laid on the plane
 * through the slope's first frame, across that frame's y axis */
void Object016c2e58::FUN_01282210()
{
    track250.kinds = unknown240->kinds;
    offsetByWalk();

    /* the fade's step and its start go through the table (0x1282339, 0x128238b) */
    Object016d7a88 &fade = track250;
    if (track250.control->restart != 0) {
        track250.unknown7c = 0;
        track250.duration = 0.2f;
    }
    fade.FUN_01486be0();
    if (track250.control->state == 2 && unknown240->kinds.kind == 11) {
        track250.restarted = 1;
        track250.value = 0.0f;
    }
    if (track250.control->state == 0)
        return;
    fade.FUN_013e84b0();
    track250.unknown70 = isWalkOffsetOn();

    track250.walkShare(track250.unknown80,
                       track250.control->state == 2 ? 0.0f : unknown240->parts[0].share);
    track250.walkShare(track250.unknown84[0],
                       track250.control->state == 2 ? 0.0f : unknown240->parts[1].share);
    track250.walkShare(track250.unknown84[1],
                       track250.control->state == 2 ? 0.0f : unknown240->parts[2].share);

    Vector4Loop whole;
    whole.set(1.0f, 1.0f, 1.0f, 0.0f);
    if (track250.restarted) {
        const float first = track250.unknown7c == 1 ? 1.0f : 0.0f;
        track250.unknown8c = first;
        track250.unknown90[0] = first;
        track250.unknown90[1] = first;
    }
    Vector4Loop shares;
    shares.set(track250.unknown8c, track250.unknown90[0], track250.unknown90[1], 1.0f);
    FUN_0128e2b0(&shares, whole, track250.control->direction == 1 ? 8.0f : 10.0f, track250.step());
    track250.unknown8c = shares[0];
    track250.unknown90[0] = shares[1];
    track250.unknown90[1] = shares[2];

    /* derived names: how far and which way the track moves over the slope, in the slope's own
     * frame: none under one unit, all from two and a half (0x12836a2 to 0x12836c3) */
    const Frame016c1128 slope = slopea90.frame();
    const Entry01288cff *ends = &entriesc20.at(0);
    Float4 moving(directionInto(slope, track250.unknowna0).unaligned());
    const float *up = track250.unknown50;
    Float4A across;
    FUN_0128ea60(across, moving, up[0], up[1], up[2]);
    moving = across.unaligned();
    const float length = sqrtf(moving.x * moving.x + moving.y * moving.y + moving.z * moving.z);
    const float share = partBetween(length, 1.0f, 2.5f);
    if (fabsf(length) > 1e-10f) {
        const float scale = 1.0f / length;
        moving.x *= scale;
        moving.y *= scale;
        moving.z *= scale;
    }

    /* the two entries' first points, without what lies along the normal (0x1283738 to 0x12838f6) */
    Float4 first(pointInto(slope, ends[0].unknown0).unaligned());
    Float4 last(pointInto(slope, ends[1].unknown0).unaligned());
    FUN_0128ea60(across, first, up[0], up[1], up[2]);
    first = across.unaligned();
    Float4A acrossLast;
    FUN_0128ea60(acrossLast, last, up[0], up[1], up[2]);
    last = acrossLast.unaligned();

    /* the share goes to the side the last point lies on, by the angle from the way moved: ahead
     * under 90 degrees, behind over them (0x1283ab4 to 0x1283adc) */
    float ahead = 0.0f;
    float behind = 0.0f;
    if (share > 1e-10f) {
        const float x = last.x - first.x;
        const float y = last.y - first.y;
        const float z = last.z - first.z;
        const float apart = sqrtf(x * x + y * y + z * z);
        if (apart > 0.1f) {
            const float degrees = degreesApart(moving, Float4(x, y, z, 0.0f));
            const float part = partBetween(apart, 0.1f, 0.4f);
            ahead = (degrees < 90.0f ? 1.0f - degrees / 90.0f : 0.0f) * (part * share);
            behind = ((degrees < 90.0f ? 90.0f : degrees) - 90.0f) / 90.0f * (part * share);
        }
    }

    /* the track's own share and its two sides' walked there (0x1283aea to 0x1283be5) */
    if (track250.restarted) {
        track250.unknownd0 = 0.0f;
        track250.unknownd4[0] = 0.0f;
        track250.unknownd4[1] = 0.0f;
    }
    Vector4Loop sides;
    sides.set(track250.unknownd0, track250.unknownd4[0], track250.unknownd4[1], 1.0f);
    Vector4Loop asked;
    asked.set(share, behind, ahead, 1.0f);
    FUN_0128e2b0(&sides, asked, 8.5f, track250.step());
    track250.unknownd0 = sides[0];
    track250.unknownd4[0] = sides[1];
    track250.unknownd4[1] = sides[2];

    if (track250.control->state == 1) {
        const Frame016c1128 frame = slopea90.frame();
        Float4A axis;
        FUN_013533f0(&axis, frame.unknown10.xyzw);

        /* derived names: four rays along the slope's axis, one through each of the entries' points.
         * The kind is read ahead of the list's change (0x1283c35, 0x1283c58) */
        const int kind = track250.kind();
        track250.liste0.count = 4;
        Member013455b0 *rays = track250.liste0.items;
        if (kind == 4) {
            /* a landing: the points at their entry's height, less the offset (0x1283cce) */
            Float4A points[4] = {Float4A::zero(), Float4A::zero(), Float4A::zero(),
                                 Float4A::zero()};
            for (int i = 0; i < 2; ++i) {
                points[2 * i] = entriesc20.at(i).unknown0;
                points[2 * i + 1] = entriesc20.at(i).unknown10;
            }
            for (int i = 0; i < 2; ++i) {
                const float height = entriesc20.at(i).unknown20.y - axis.y * _ray_offs_land;
                points[2 * i].y = height;
                points[2 * i + 1].y = height;
            }
            for (int i = 0; i < 4; ++i) {
                const Float4A &point = points[i];
                const float above = _ray_length_land_P;
                rays[i].rotation0 = Float4A(point.x + axis.x * above, point.y + axis.y * above,
                                            point.z + axis.z * above, point.w);
                const float below = _ray_length_land_M;
                rays[i].rotation10 = Float4A(point.x - axis.x * below, point.y - axis.y * below,
                                             point.z - axis.z * below, point.w);
            }
        } else {
            Float4A points[4] = {Float4A::zero(), Float4A::zero(), Float4A::zero(),
                                 Float4A::zero()};
            for (int i = 0; i < 2; ++i) {
                points[2 * i] = entriesc20.at(i).unknown0;
                points[2 * i + 1] = entriesc20.at(i).unknown10;
            }

            /* the two lengths lie between a stand's and a run's by the track's own share (0x1283e64
             * to 0x1283ea2); each point is laid on the slope's plane ahead of its ray (0x1283f1e)
             * */
            const float running = track250.unknownd0;
            const float above =
                running * _ray_length_run_P + (1.0f - running) * _ray_length_stand_P;
            const float below =
                -((1.0f - running) * _ray_length_stand_M + running * _ray_length_run_M);
            const Float4A up(axis.x * above, axis.y * above, axis.z * above, 0.0f);
            const Float4A down(axis.x * below, axis.y * below, axis.z * below, 0.0f);
            for (int i = 0; i < 4; ++i) {
                FUN_0128e5a0(&points[i], axis, frame.unknown0);
                const Float4A &point = points[i];
                rays[i].rotation0 =
                    Float4A(point.x + up.x, point.y + up.y, point.z + up.z, point.w);
                rays[i].rotation10 =
                    Float4A(point.x + down.x, point.y + down.y, point.z + down.z, point.w);
            }
        }
        if (track250.liste0.count != 0) {
            View010ef7f0 view;
            view.data = track250.liste0.items;
            view.count = track250.liste0.count;
            view.unknownc = 0;
            view.unknown10 = track250.liste0.unknown14;
            FUN_0128ddf0(&view);
        }
    }

    if (track250.control->state == 1) {
        /* each foot stands at its entry's third point, laid on the slope's plane, the axis its
         * normal (0x1284269 to 0x12843ff) */
        const Frame016c1128 stand = slopea90.frame();
        const AxisValue01353470 normal = axisY(stand.unknown10.xyzw);
        for (int i = 0; i < 2; ++i) {
            Float4A place(entriesc20.at(i).unknown20.unaligned());
            FUN_0128e5a0(&place, normal, stand.unknown0);
            feeta70.at(i).place = place;
            feeta70.at(i).normal.set(normal.x, normal.y, normal.z, normal.w);
        }

        /* a landing: at the entry's point, less the offset along the axis (0x1284415 to 0x12844e2)
         * */
        if (track250.kind() == 4) {
            for (int i = 0; i < 2; ++i) {
                const Float4A &point = entriesc20.at(i).unknown20;
                const float offset = _ray_offs_land;
                feeta70.at(i).place.set(point.x - normal.x * offset, point.y - normal.y * offset,
                                        point.z - normal.z * offset, point.w);
            }
        }

        /* each foot's two rays, 0x10 for the first and 1 for the second: where both hit, the first
     * counts only a tenth above the second (0x1284598 to 0x12845d8). The foot takes the height and
     * the normal of the one that counts */
        if (track250.liste0.count != 0) {
            const Member013455b0 *hits = track250.liste0.items;
            for (int i = 0; i < 2; ++i) {
                const Member013455b0 &one = hits[2 * i];
                const Member013455b0 &other = hits[2 * i + 1];
                int counts = (isHit(one) ? 0x10 : 0) | (isHit(other) ? 1 : 0);
                if (counts == 0x11) {
                    const float height =
                        lerpPoint(one.rotation0, one.rotation10, one.record20.unknown10).y;
                    const float otherHeight =
                        lerpPoint(other.rotation0, other.rotation10, other.record20.unknown10).y;
                    counts = height > otherHeight + 0.1f ? 0x10 : 1;
                }
                switch (counts) {
                case 1:
                    feeta70.at(i).place.set(
                        entriesc20.at(i).unknown10.x,
                        lerpPoint(other.rotation0, other.rotation10, other.record20.unknown10).y,
                        entriesc20.at(i).unknown10.z, 1.0f);
                    feeta70.at(i).normal = Float4A(other.record20.unknown0.unaligned());
                    feeta70.at(i).isLimited = 2;
                    break;
                case 0x10:
                    feeta70.at(i).place.set(
                        entriesc20.at(i).unknown0.x,
                        lerpPoint(one.rotation0, one.rotation10, one.record20.unknown10).y,
                        entriesc20.at(i).unknown0.z, 1.0f);
                    feeta70.at(i).normal = Float4A(one.record20.unknown0.unaligned());
                    feeta70.at(i).isLimited = 1;
                    break;
                default:
                    feeta70.at(i).isLimited = 0;
                    break;
                }
            }
        }
    } else {
        /* the foot keeps the point its last ray named (0x1284770, 0x1284861) */
        const Frame016c1128 stand = slopea90.frame();
        const AxisValue01353470 normal = axisY(stand.unknown10.xyzw);
        for (int i = 0; i < 2; ++i) {
            Float4A place = Float4A::zero();
            switch (feeta70.at(i).isLimited) {
            case 1:
                place = entriesc20.at(i).unknown0;
                break;
            case 2:
                place = entriesc20.at(i).unknown10;
                break;
            default:
                place = entriesc20.at(i).unknown20;
                break;
            }
            FUN_0128e5a0(&place, normal, stand.unknown0);
            feeta70.at(i).place = place;
            feeta70.at(i).normal.set(normal.x, normal.y, normal.z, normal.w);
        }
    }

    /* derived name: a point of each foot's track, in its joint's space (0x1284924 to 0x1284955) */
    const Float4A tips[2] = {trackd30.placeOf(3), tracke70.placeOf(3)};

    /* the frames as they stood before this step (0x1284962 to 0x1284b2e) */
    recordbb0.frame = recordb40.frame;
    recordbb0.vectors = recordb40.vectors;
    recordbb0.frames = recordb40.frames;

    /* each foot set on the slope from its joint's place, then how far the place lies over the
     * foot's own frame: upright from 0.075 to 0.3 (0x1284b70 to 0x1284cce) */
    for (int i = 0; i < 2; ++i) {
        feeta70.at(i).unknown40 = recordb40.frames.at(i).unknown0;
        const Frame016c1128 &slopeFrame = slopea90.frame();
        JointFrame source;
        source.position = slopeFrame.unknown0;
        source.unknown10 = slopeFrame.unknown10.xyzw;
        feeta70.at(i).FUN_0128cf70(source, &entriesc20.at(i), track250.kind());
        Foot016c2ed8 &foot = feeta70.at(i);
        const Entry01288cff &ends = entriesc20.at(i);
        Float4A over(foot.unknown40[0] - foot.frame.position.x,
                     foot.unknown40[1] - foot.frame.position.y,
                     foot.unknown40[2] - foot.frame.position.z, foot.unknown40[3]);
        Quaternion turned;
        turned.xyzw = foot.frame.unknown10;
        FUN_0135b050(&turned, &over);
        foot.unknown50 = over.y;
        foot.upright = partBetween(over.y, 0.075f, 0.3f);
        foot.FUN_0128d040();

        /* the first of the foot's two frames: the entry's point its kind names, laid on the plane
         * through the foot, turned to the foot's front about its axis (0x1284ce3 to 0x1284f2e) */
        JointFrame placed;
        placed = foot.frame;
        const AxisValue01353470 front = axisX(placed.unknown10);
        Vector4Loop up = foot.axis;
        switch (foot.isLimited) {
        case 0:
        case 3:
            foot.frames[0].unknown0 = ends.unknown20;
            break;
        case 1:
            foot.frames[0].unknown0 = ends.unknown0;
            break;
        case 2:
            foot.frames[0].unknown0 = ends.unknown10;
            break;
        }
        FUN_0128e5a0(&foot.frames[0].unknown0, up.floats(), placed.position);
        turnFrame(foot.frames[0].unknown10, front, up);

        /* the second: the foot's place, turned about its normal (0x1284f32 to 0x1285075) */
        foot.frames[1].unknown0 = Float4A(foot.place.floats().unaligned());
        turnFrame(foot.frames[1].unknown10, front, foot.normal);

        /* the two frames drawn, the colours' indexes without a trace in the bytes; then the second
         * brought a share of the way from the first, unless the share is over one, and drawn again
         * (0x1285085 to 0x1285399) */
        FUN_0128e3b0(&feeta70.at(i), 1, debugColor(0), _disp_footPlane);
        FUN_0128e3b0(&feeta70.at(i), 0, debugColor(2), _disp_footPlane);
        const float weight = track250.unknown90[i] * track250.value * track250.unknown84[i];
        if (!(weight > 1.0f)) {
            Foot016c2ed8 &blended = feeta70.at(i);
            JointFrame013eb0a0 between;
            FUN_00f861d0(between, blended.frames[0], blended.frames[1], weight);
            setFrame(blended.frames[1], between);
        }
        FUN_0128e3b0(&feeta70.at(i), 0, debugColor(4), _disp_footPlane);

        /* derived name: how far the joint goes down: three quarters of what the foot stands over
         * its own frame by, no more than the second frame stands over the first (0x128539e to
         * 0x1285466) */
        Foot016c2ed8 &set = feeta70.at(i);
        const float standing = set.unknown50 - 0.075f;
        const float most = standing < 0.0f ? 0.0f : standing;
        Frame016c1128 &kept = recordbb0.frames.at(i);
        const Frame016c1128 &joint = recordb40.frames.at(i);
        Float4A apart(set.frames[1].unknown0.x - set.frames[0].unknown0.x,
                      set.frames[1].unknown0.y - set.frames[0].unknown0.y,
                      set.frames[1].unknown0.z - set.frames[0].unknown0.z,
                      set.frames[1].unknown0.w);
        const float between = FUN_0135b050(&turned, &apart)->y;
        const float risen = between < 0.0f ? 0.0f : between;
        const float drop = (most < risen ? most : risen) * 0.75f;

        /* derived name: how far it comes up again: where the foot's point, lowered so, lies under
         * the foot's last height, the way to it by the weight (0x1285475 to 0x12857f7) */
        float raised = 0.0f;
        if (set.isLimited != 0) {
            Frame016c1128 lowered(joint);
            lowered = localOf(lowered, set.frames[0]);
            lowered.unknown0.y -= drop;
            place(lowered, set.frames[1], lowered);
            Float4A tip(tips[i]);
            FUN_0134b990(&lowered.unknown10.xyzw, &tip);
            const float height = lowered.unknown0.y + tip.y;
            raised = (height < set.last[1] ? set.last[1] - height : 0.0f) * weight;
        }

        /* the joint taken out of the first frame and into the second (0x1285861 to 0x1285b3e) */
        Frame016c1128 moved(joint);
        moved = localOf(moved, set.frames[0]);
        moved.unknown0.y += raised - drop;
        place(moved, set.frames[1], moved);
        kept = moved;
    }

    /* derived names: how far each foot's joint moved, in the slope's own space; both joints' points
     * go along the slope's axis by the larger height, by the first's where the two are less than
     * 0.001 apart (0x1285b62 to 0x1285ebc) */
    const AxisValue01353470 along = axisY(slopea90.frame().unknown10.xyzw);
    /* derived name: each leg's length ahead of the move (0x1285bbf to 0x1285cac) */
    float lengths[2];
    for (int i = 0; i < 2; ++i) {
        const Float4A &start = slopea90.unknown10->vectors.at(i).floats();
        const Float4A &end = slopea90.unknown10->frames.at(i).unknown0;
        const float x = start.x - end.x;
        const float y = start.y - end.y;
        const float z = start.z - end.z;
        lengths[i] = sqrtf(x * x + y * y + z * z);
    }
    const Float4A moves[2] = {
        turnedInto(slopea90.frame(), wayTo(slopea90.unknown10->frames.at(0).unknown0,
                                           slopea90.unknown8->frames.at(0).unknown0)),
        turnedInto(slopea90.frame(), wayTo(slopea90.unknown10->frames.at(1).unknown0,
                                           slopea90.unknown8->frames.at(1).unknown0))};
    int higher = 0;
    int other = 1;
    if (fabsf(moves[0].y - moves[1].y) >= 0.001f) {
        higher = moves[0].y > moves[1].y ? 0 : 1;
        other = moves[0].y > moves[1].y ? 1 : 0;
    }
    const float lift = moves[higher].y;
    for (int i = 0; i < 2; ++i) {
        Float4A &point = slopea90.unknown10->vectors.at(i).floats();
        const float x = point.x + along.x * lift;
        const float y = point.y + along.y * lift;
        const float z = point.z + along.z * lift;
        point.x = x;
        point.y = y;
        point.z = z;
    }

    /* each leg turned into the slope's space; what the two calls give is not read (0x1285f1f,
     * 0x1285f94) */
    turnedInto(slopea90.frame(), wayTo(slopea90.unknown10->vectors.at(0).floats(),
                                       slopea90.unknown10->frames.at(0).unknown0));
    turnedInto(slopea90.frame(), wayTo(slopea90.unknown10->vectors.at(1).floats(),
                                       slopea90.unknown10->frames.at(1).unknown0));

    /* derived names: what the other leg lacks to reach its foot, by a quarter more, and what the
     * higher foot's leg stands over its shortest: the lift is less by the smaller of the two
     * (0x1285f99 to 0x1286396) */
    const Float4A otherUnder = pointUnder(slopea90.unknown10->vectors.at(other).floats(),
                                          slopea90.unknown10->frames.at(other).unknown0, along);
    const float lacking =
        overReach(slopea90.unknown10->vectors.at(other).floats(),
                  slopea90.unknown10->frames.at(other).unknown0, otherUnder, lengths[other]) *
        1.25f;
    const Float4A higherUnder = pointUnder(slopea90.unknown10->vectors.at(higher).floats(),
                                           slopea90.unknown10->frames.at(higher).unknown0, along);
    const float longest = slopea90.unknown90[higher];
    const float shortest = longest * (lengths[higher] / longest < 0.45f ? 0.15f : 0.45f);
    const float spare =
        overReach(slopea90.unknown10->vectors.at(higher).floats(),
                  slopea90.unknown10->frames.at(higher).unknown0, higherUnder, shortest);
    const Track016d7a88 *const track = slopea90.track;
    const float allowed = (1.0f - track->unknownd4[other]) * lacking;
    const float rise = lift - (spare < allowed ? spare : allowed);
    slopea90.frame40.unknown0 = Float4A(
        slopea90.frame20.unknown0.x + along.x * rise, slopea90.frame20.unknown0.y + along.y * rise,
        slopea90.frame20.unknown0.z + along.z * rise, slopea90.frame20.unknown0.w);
    slopea90.frame40.unknown10 = slopea90.frame20.unknown10;

    /* derived names: the slope's height follows the one asked for: the speed that would reach it in
     * one step mixed with the speed of the step before, the more of that one the further the two
     * directions lie apart, from 45 to 90 degrees (0x1286407 to 0x1286671) */
    float height = slopea90.frame40.unknown0.y;
    if (track->restarted) {
        slopea90.unknown9c = height;
        slopea90.unknown98 = height;
        slopea90.unknowna0 = 0.0f;
        slopea90.unknowna4 = 0.0f;
        slopea90.unknowna8 = 0.0f;
    } else {
        slopea90.unknown9c += track->unknownc0.y;
        slopea90.unknown98 += track->unknownc0.y;
        const float step = track->control->step;
        const float wanted =
            (height - slopea90.unknown9c) / step + slopea90.unknowna4 * track->value;
        const float before = slopea90.unknowna0;
        const float stride = 1.0f - track->unknownd0 * 0.25f;
        const float degrees =
            degreesApart(Float4(wanted, stride, 0.0f, 0.0f), Float4(before, stride, 0.0f, 0.0f));
        const float turned = partBetween(degrees, 45.0f, 90.0f);
        const float kept = (1.0f - turned) * 0.4f + turned * 0.75f;
        const float speed = (1.0f - kept) * wanted + kept * before;
        slopea90.unknown98 += speed * step;
        slopea90.unknown9c = height;
        slopea90.unknowna0 = speed;
        slopea90.unknowna4 = track->control->rate * 0.2f * (height - slopea90.unknown98);
        height = slopea90.unknown98;
    }
    slopea90.frame40.unknown0.y = height;

    /* the frame brought a share of the way from the slope's own, unless the share is over one
     * (0x128668b to 0x1286707); its height is kept */
    const float weight = track250.unknown8c * track250.value * track250.unknown80;
    if (!(weight > 1.0f)) {
        JointFrame013eb0a0 between;
        FUN_00f861d0(between, slopea90.frame20, slopea90.frame40, weight);
        setFrame(slopea90.frame40, between);
    }
    slopea90.unknown60 = slopea90.frame40.unknown0.y;

    /* the frame before taken out of the slope's own frame and into the one it moved to, and its two
     * points laid by it from the places kept in its space (0x1286727 to 0x1286ae5) */
    const Frame016c1128 own = slopea90.frame(); /* a copy (0x1286727, 0x1286736) */
    recordbb0.frame = localOf(recordbb0.frame, own);
    place(recordbb0.frame, slopea90.frame40, recordbb0.frame);
    recordbb0.vectors.at(0).floats() = pointOutOf(
        recordbb0.frame.unknown0, recordbb0.frame.unknown10, recordbb0.unknown50.floats());
    recordbb0.vectors.at(1).floats() = pointOutOf(
        recordbb0.frame.unknown0, recordbb0.frame.unknown10, recordbb0.unknown60.floats());

    /* the slope's two frames drawn (0x1286ae8 to 0x1286cee) */
    drawFrame(slopea90.frame20, debugColor(0), _disp_footPlane);
    drawFrame(slopea90.frame40, debugColor(2), _disp_footPlane);
}
