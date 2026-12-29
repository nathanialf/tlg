/* src/game/unknown/leaf_01282210.cpp: a point laid on a plane, and the first
 * text of the function that calls it. */
#include "tlg_game_object016c2e58.h"
#include "tlg_game_aimslot00fef530.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_clamp.h"
#include "tlg_game_frame.h"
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
void FUN_0128ea60(Float4 &out, const Float4 &v, float nx, float ny, float nz);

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

// NONMATCHING: a first text of the stretches 0x128224a to 0x12823ee, 0x12823f6 to 0x1282510,
// 0x1282612 to 0x1282765, 0x12835aa to 0x1283bed, 0x1283bff to 0x1283c4f, 0x1283e1c to 0x1283e31
// and 0x1283f16 to 0x1283f1e alone; the rest of the function is left out. Known wrong: the test
// at 0x1282310 is of the control's +0x8 (restart), here of its +0x0; the record's two words are
// one move of 8 bytes at 0x1282252, here two. This text is 2631 bytes against 23647; 408 of its
// 469 instructions align with the base's 3849, registers and frame slots hidden (round 3060F, in
// a mini's link).
/* derived names: the track's three shares are walked to the record's (none
 * while the fade's state is 2), then its three at +0x8c to one, quicker while
 * it does not fade in; the first point of the first entry is laid on the plane
 * through the slope's first frame, across that frame's y axis */
void Object016c2e58::FUN_01282210()
{
    track250.unknown74 = unknown240->unknown19c;
    track250.unknown78 = unknown240->unknown1a0;
    offsetByWalk();

    /* the fade's step and its start go through the table (0x1282339, 0x128238b) */
    Object016d7a88 &fade = track250;
    if (track250.control->direction != 0) {
        track250.unknown7c = 0;
        track250.duration = 0.2f;
    }
    fade.FUN_01486be0();
    if (track250.control->state == 2 && unknown240->unknown19c == 11) {
        track250.restarted = 1;
        track250.value = 0.0f;
    }
    if (track250.control->state == 0)
        return;
    fade.FUN_013e84b0();
    track250.unknown70 = isWalkOffsetOn();

    track250.walkShare(track250.unknown80,
                       track250.control->state == 2 ? 0.0f : unknown240->parts[0].share);
    track250.walkShare(track250.unknown84,
                       track250.control->state == 2 ? 0.0f : unknown240->parts[1].share);
    track250.walkShare(track250.unknown88,
                       track250.control->state == 2 ? 0.0f : unknown240->parts[2].share);

    Vector4Loop whole;
    whole.set(1.0f, 1.0f, 1.0f, 0.0f);
    if (track250.restarted) {
        const float first = track250.unknown7c == 1 ? 1.0f : 0.0f;
        track250.unknown8c = first;
        track250.unknown90 = first;
        track250.unknown94 = first;
    }
    Vector4Loop shares;
    shares.set(track250.unknown8c, track250.unknown90, track250.unknown94, 1.0f);
    FUN_0128e2b0(&shares, whole, track250.control->direction == 1 ? 8.0f : 10.0f, track250.step());
    track250.unknown8c = shares[0];
    track250.unknown90 = shares[1];
    track250.unknown94 = shares[2];

    /* derived names: how far and which way the track moves over the slope, in the slope's own
     * frame: none under one unit, all from two and a half (0x12836a2 to 0x12836c3) */
    const Frame016c1128 slope = slopea90.frame();
    const Entry01288cff *ends = &entriesc20.at(0);
    Float4 moving(directionInto(slope, track250.unknowna0).unaligned());
    const float *up = track250.unknown50;
    Float4 across;
    FUN_0128ea60(across, moving, up[0], up[1], up[2]);
    moving = across;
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
    first = across;
    Float4 acrossLast;
    FUN_0128ea60(acrossLast, last, up[0], up[1], up[2]);
    last = acrossLast;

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
            const float lengths =
                sqrtf(moving.x * moving.x + moving.y * moving.y + moving.z * moving.z) * apart;
            float degrees = 0.0f;
            if (lengths >= 1e-10f) {
                const float cosine = (moving.x * x + moving.y * y + moving.z * z) / lengths;
                degrees =
                    acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
            }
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

    const Frame016c1128 frame = slopea90.frame();
    Float4A axis;
    FUN_013533f0(&axis, frame.unknown10.xyzw);
    Float4A point = entriesc20.at(0).unknown0;
    FUN_0128e5a0(&point, axis, frame.unknown0);
}
