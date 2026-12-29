/* src/include/tlg_game_footturn.h: the turns of a foot's normal, for the two feet whose steps are
 * FUN_01045f90 (func_01046bb0.cpp) and FUN_0128d040 (func_0128dc30.cpp). */
#ifndef TLG_GAME_FOOTTURN_H
#define TLG_GAME_FOOTTURN_H

#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived name: a foot's normal drawn in a colour: nothing in this build, as drawAxis()
 * (tlg_game_debugcolor013e8e90.h). Four sites in FUN_01045f90 and four in FUN_0128d040: the palette is made
 * at each (0x1045faf, 0x104643d, 0x1046800, 0x1046ac8). It takes the foot and not the foot's
 * vectors: the base makes the address of `normal` anew at 0x10467d0 and at 0x1046a1c, so none of
 * the three sites ahead of the second names it. That the normal is what is drawn (it alone changes
 * between the sites) and the colours are INFERRED */
template <class Foot> static inline void drawNormal(const Foot &, const Float4A &) {}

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

/* derived name: a turn of `degrees` about an axis over the unit's own VECTOR_HALF, the half angle's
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
 * sites in each foot's step: its slot stands ahead of the turn's in both (0x10463df, 0x10463e3; in FUN_0128d040
 * 0x128d4c7, 0x128d4cb), which is all this body rests on: it is INFERRED, and a point declared
 * ahead of the turn in the body that holds both is not excluded. The four floats are read behind
 * the call with a float's alignment (0x1046434, 0x128d51f) */
static inline void turnedBy(Vector4Loop &result, const Float4A &turn, const Vector4Loop &vector)
{
    Vector4Loop point(vector);
    const Float4Data &moved = *FUN_0134b990(&turn, &point.floats());
    result.set(moved.x, moved.y, moved.z, moved.w);
}

#endif
