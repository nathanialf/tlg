/* src/include/tlg_game_crossing00ff2bf0.h: what FUN_00ff2bf0 (func_01000ba0.cpp) and its twin FUN_0125f2c0
 * (leaf_0125f2c0.cpp) both do with the edges they cut: their bodies hold the same instructions, each in its own unit. */
#ifndef TLG_GAME_CROSSING00FF2BF0_H
#define TLG_GAME_CROSSING00FF2BF0_H

#include "tlg_types.h"
#include "tlg_game_frame.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"

/* derived name: how far a point (by value: the second end's three lanes are
 * read together, before its differences) is under a plane, from the foot of
 * the plane's normal */
static inline float distanceUnder(float footX, float footY, float footZ, float normalX,
                                  float normalY, float normalZ, Float4A point)
{
    const float x = footX - point.x;
    const float y = footY - point.y;
    const float z = footZ - point.z;
    return x * normalX + y * normalY + z * normalZ;
}

/* derived name: a point taken into a frame, its lanes read back one by one
 * (0xff334b to 0xff3371) */
static inline Float4 pointLanesInto(const Frame016c1128 &frame, const Float4A &point)
{
    Float4A moved(point[0], point[1], point[2], point[3]);
    const float x = point[0] - frame.unknown0[0];
    const float y = point[1] - frame.unknown0[1];
    const float z = point[2] - frame.unknown0[2];
    moved.x = x;
    moved.y = y;
    moved.z = z;
    FUN_0135b050(&frame.unknown10, &moved);
    return Float4(moved[0], moved[1], moved[2], moved[3]);
}

/* derived name: a point's distance from another, squared */
static inline float distanceSquared(const Float4A &a, const Float4 &b)
{
    const float x = a.x - b.x;
    const float y = a.y - b.y;
    const float z = a.z - b.z;
    return x * x + y * y + z * z;
}

#endif
