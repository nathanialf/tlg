/* A body's half axes: the game region. */
#pragma once

#include "tlg_math.h"

float FUN_0113fa30(float ax, float ay, float az, float bx, float by, float bz); /* derived name */

/* derived names: how far a body reaches every way from its middle: four of them in the neck's step (0x111e109 to 0x111e190), read by a
 * way's signs at four sites (0x111ee09 to 0x111eefc, 0x111f0af to 0x111f1a2). Up to left are one vector there and the depth stands apart. */
struct HalfAxes0111e0ed {
    HalfAxes0111e0ed(float up_, float down_, float right_, float left_, float depth_)
        : up(up_), down(down_), right(right_), left(left_), depth(depth_)
    {
    }

    float up;
    float down;
    float right;
    float left;
    float depth;
};

/* derived names: how far each of two such bodies reaches along a way, one within the other: two sites (0x111ee09 to 0x111eefc, 0x111f0af to
 * 0x111f1a2). leaf_0113fa30.cpp */
void reachesAlong(const HalfAxes0111e0ed &inner, const HalfAxes0111e0ed &outer, const Float4A &way,
                  float &near, float &far);
