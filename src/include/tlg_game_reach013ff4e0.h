/* src/include/tlg_game_reach013ff4e0.h: the steps slot 7 of Object016d5760
 * and its seven copies take on a position and a turn (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_REACH013FF4E0_H
#define TLG_GAME_REACH013FF4E0_H

#include "tlg_game_ease01401530.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_joint01403320.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_rotation.h"
#include "tlg_math.h"

/* derived names: a position less another, times a factor and on another
 * again, its w kept: the three lanes worked out before the first is stored
 * (0x13ff703..0x13ff733, 0x13ff7a0..0x13ff7be, 0x13ff7da..0x13ff80a) */
static inline void takeOff(Float4A &point, const Float4A &by) /* derived name */
{
    const float x = point.x - by.x, y = point.y - by.y, z = point.z - by.z;
    point.x = x;
    point.y = y;
    point.z = z;
}

static inline void scaleBy(Float4A &point, float factor) /* derived name */
{
    const float x = factor * point.x, y = factor * point.y, z = factor * point.z;
    point.x = x;
    point.y = y;
    point.z = z;
}

static inline void putOn(Float4A &point, const Float4A &by) /* derived name */
{
    const float x = point.x + by.x, y = point.y + by.y, z = point.z + by.z;
    point.x = x;
    point.y = y;
    point.z = z;
}

/* derived name: a turn scaled by a weight, handed back by value (the
 * temporary's slot stays its own, 0x13ffcb5) */
static inline Float4A scaledTurn(const Float4A &turn, float weight) /* derived name */
{
    Float4A scaled;
    FUN_013f33a0(&scaled, &turn, weight);
    return scaled;
}

/* derived name: a position turned in place through a local copy (the lanes
 * copied one by one, 0x13ff74f..0x13ff76c) */
static inline void turnBy(Float4A &point, const Float4A &turn) /* derived name */
{
    Float4A moved(static_cast<const Float4Data &>(point));
    const Float4A &result = *FUN_0134b990(&turn, &moved);
    point = Float4A(result[0], result[1], result[2], result[3]);
}

/* derived name: a direction made unit length in place, its w kept: the three
 * lanes worked out before the first is stored */
static inline void makeUnit(Float4 &direction) /* derived name */
{
    const float scale = 1.0f / sqrtf(lengthSquared(direction.x, direction.y, direction.z));
    const float x = scale * direction.x, y = scale * direction.y, z = scale * direction.z;
    direction.x = x;
    direction.y = y;
    direction.z = z;
}

/* derived name: a direction the other way, its w kept, handed back by value */
static inline Float4 reversed(const Float4A &direction) /* derived name */
{
    return Float4(-direction.x, -direction.y, -direction.z, direction.w);
}

#endif
