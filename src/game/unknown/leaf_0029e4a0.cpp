/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016a7be0.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: the lower and the higher of two values, by value (the base
 * chooses between two values, not two addresses: 0x29e3c7 and 0x29e3d4,
 * 0x29e42a and 0x29e439, 0x29e472 and 0x29e483) */
static inline float lower(float a, float b) /* derived name */
{
    return a < b ? a : b;
}

static inline float higher(float a, float b) /* derived name */
{
    return a > b ? a : b;
}

/* derived names: the level of a track at a time, one level per step: the
 * first at 0, the last at the length or past it, else the two levels around
 * the time mixed by how far into its step it falls (left as it is where the
 * track has no step for it). In line twice in FUN_0029e280, twice in
 * FUN_0029e4a0 and twice in FUN_0029e630 (0x29e785, 0x29e818); the time held
 * to the length for the two end tests alone shows at 0x29e347 (the walk
 * starts from the time itself, 0x29e37a); the length comes by reference: it
 * is read again there, behind the first copy's stores, and stands first in
 * the test at 0x29e35d; the walk is tested at its head and counts from 1 the
 * level at the end of the step: its guard is `count > 1` (0x29e2e3), its
 * register one below the index (0x29e2fa, 0x29e2fe) */
static inline void levelAt(float *level, const Array01343a80<float> &levels, float time,
                           const float &length, float step) /* derived name */
{
    const unsigned count = levels.size();
    const float end = lower(length, time);
    if (end == 0.0f) {
        *level = levels.at(0);
        return;
    }
    if (length == end) {
        *level = levels.at(count - 1);
        return;
    }
    for (unsigned i = 1; i < count; ++i) {
        if (time <= step) {
            const float first = levels.at(i - 1);
            *level = (levels.at(i) - first) * (time / step) + first;
            return;
        }
        time -= step;
    }
}

/* derived names: the lowest and the highest level of a track between two
 * times (called by FUN_002a14e0, FUN_002a1700, FUN_002a1920 and
 * FUN_0029e940): both clamped to [0, the surface's distance], ahead of the
 * readiness test (the clamps' zero is not the first end test's, made again at
 * 0x29e2b5; in FUN_0029e4a0 at 0x29e4cd); 0 unless the surface is ready and
 * the first is below the second; else the levels at the two times and every
 * level whose step falls strictly between them (with the mode set, those
 * above 0 alone, 0x29e424), and 1. */
int FUN_0029e280(Object016a7be0 *track, const Array01343a80<float> &levels, float *minimum,
                 float *maximum, int mode, float from, float to, float step)
{
    if (from < 0.0f)
        from = 0.0f;
    if (from > track->distance)
        from = track->distance;
    if (to < 0.0f)
        to = 0.0f;
    if (to > track->distance)
        to = track->distance;
    if (track->isReady != 1 || from >= to)
        return 0;
    float level = 0.0f;
    levelAt(&level, levels, from, track->distance, step);
    *minimum = level;
    *maximum = level;
    levelAt(&level, levels, to, track->distance, step);
    *minimum = lower(*minimum, level);
    *maximum = higher(*maximum, level);
    const unsigned count = levels.size();
    for (unsigned i = 0; i < count; ++i) {
        const float time = i * step;
        if (from < time) {
            if (time >= to)
                break;
            if (mode && levels.at(i) <= 0.0f)
                continue;
            *minimum = lower(*minimum, levels.at(i));
            *maximum = higher(*maximum, levels.at(i));
        }
    }
    return 1;
}

/* derived names: the average level of a track between two times (called by
 * FUN_002a1e10): both clamped to [0, length]; 0 unless the mode is 1 and
 * the first is below the second; else the levels at the two times and every
 * level whose step falls strictly between them, averaged into `average`,
 * and 1. */
int FUN_0029e4a0(int mode, const Array01343a80<float> &levels, float *average, float length,
                 float from, float to, float step)
{
    if (from < 0.0f)
        from = 0.0f;
    if (from > length)
        from = length;
    if (to < 0.0f)
        to = 0.0f;
    if (to > length)
        to = length;
    if (mode != 1 || from >= to)
        return 0;
    float level = 0.0f;
    levelAt(&level, levels, from, length, step);
    float sum = level;
    levelAt(&level, levels, to, length, step);
    sum += level;
    unsigned count = 2;
    for (unsigned i = 0; i < levels.size(); ++i) {
        const float time = i * step;
        if (from < time) {
            if (time >= to)
                break;
            sum += levels.at(i);
            ++count;
        }
    }
    *average = sum / count;
    return 1;
}

/* derived name: a vector made of unit length, lane by lane, zero where it is
 * shorter than 0.00001: the divisor is the constant ones or the length spread
 * over four lanes, read through the address chosen (0x29e703, 0x29e70b), and
 * so is the answer, a Float4 (single loads, 0x29e73d and 0x29e741), as
 * levelDirectionOr()'s in func_00a104a0.cpp; the zero stands below the
 * quotient in the frame (0x29e738). In line in FUN_0029e940 too (0x2a0617) */
static inline Float4A unitOrZero(const Float4A &v)
{
    const float length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    const bool tiny = length < 0.00001f;
    const Float4A lengths(length, length, length, length);
    const Float4Data &divisor = tiny ? FLOAT4_ONE : static_cast<const Float4Data &>(lengths);
    const Float4 quotient(v.x / divisor.x, v.y / divisor.y, v.z / divisor.z, v.w / divisor.w);
    const Float4 zero(0.0f, 0.0f, 0.0f, 0.0f);
    const Float4 &unit = tiny ? zero : quotient;
    return Float4A(unit.x, unit.y, unit.z, v.w);
}

/* derived name: a direction turned a quarter about the vertical, level. The
 * direction is a copy: its x is read ahead of its z (0x29e696, 0x29e69b; z's
 * square stands first in the sum, 0x29e6bb) */
static inline Float4A sideOf(Float4A direction)
{
    return Float4A(-direction.z, 0.0f, direction.x, 0.0f);
}

/* derived name: the level direction across the path a length along it, 1
 * where the path has a direction there. Its own slot for the direction stands
 * above the caller's point (0x29e681, 0x29e66b); in line in FUN_0029e940 too
 * (0x2a05fb to 0x2a0617) */
static inline int sideAt(const Object016a7be0 *track, Float4A &side, float along)
{
    Float4A direction;
    if (track->pathDirectionAt(direction, along) != 1)
        return 0;
    side = unitOrZero(sideOf(direction));
    return 1;
}

/* derived name: a margin's level a length along the path, left as it is
 * unless the widths are measured: both flags are asked again for each of the
 * two (0x29e750, 0x29e770; 0x29e810). It is written through a pointer, as the
 * class's lowestLevel() writes its own: the caller's two zeros are set ahead
 * of the tests (0x29e74e, 0x29e76b) and the levels stay whole words until
 * the caller reads them (0x29e8b1, 0x29e8b5) */
static inline void marginAt(const Object016a7be0 *track, const Array01343a80<float> &margins,
                            float along, float *margin)
{
    if ((track->flags & 4) && (track->flags1fc & 0x10))
        levelAt(margin, margins, along, track->distance, track->widthInterval);
}

/* derived names: FUN_0029e630 (called twice by FUN_010eab40): the point a
 * length along the path moved to halfway between its two margins, each held
 * to 1 once both are read (0x29e8c6, 0x29e8ca); nothing unless the widths are
 * measured. The side is not set where the path has no direction (0x29e690
 * goes past it with its registers as they are) */
// NONMATCHING: 804 bytes for 782, 110 of 196 instructions aligned. The frame, the calls and the
// unit side are the base's up to 0x29e73d. Left: the side's three loads (x, y, z in the base; x,
// z, y here), and the first margin's walk: its blend stands in line in the base (0x29e7e1), ours
// goes on to a block both margins share (the array's address in a register).
void Object016a7be0::middleAt(Float4A &point, float along) const
{
    if (!(flags & 4) || !(flags1fc & 0x10))
        return;
    Float4A position;
    pathPointAt(position, along);
    Float4A side;
    sideAt(this, side, along);
    float rightMargin = 0.0f;
    marginAt(this, rightMargins, along, &rightMargin);
    float leftMargin = 0.0f;
    marginAt(this, leftMargins, along, &leftMargin);
    const float right = lower(1.0f, rightMargin);
    const float left = lower(1.0f, leftMargin);
    const Float4A rightEdge(position.x + side.x * right, position.y + side.y * right,
                            position.z + side.z * right, position.w);
    const Float4A leftEdge(position.x - side.x * left, position.y - side.y * left,
                           position.z - side.z * left, position.w);
    point = Float4A((rightEdge.x + leftEdge.x) * 0.5f, (rightEdge.y + leftEdge.y) * 0.5f,
                    (rightEdge.z + leftEdge.z) * 0.5f, position.w);
}
