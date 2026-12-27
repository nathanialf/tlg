/* derived names: a point held against a plane, as the clip of a segment by one plane
 * (FUN_00a66630) and by a box's faces (FUN_00a66ab0) do in line */
#ifndef TLG_GAME_PLANE_CLIP_H
#define TLG_GAME_PLANE_CLIP_H

#include "tlg_math.h"

/* derived names: a point's distance from the origin along a plane's normal (the
 * plane's x, y and z; its w is its own distance) */
inline float along(const Float4A &plane, const Float4A &p) /* derived name */
{
    return plane.x * p.x + plane.y * p.y + plane.z * p.z;
}

/* derived name: how far the point lies along the normal beyond a distance: the
 * plane's (0xa66688, 0xa666b6, 0xa66c7b, 0xa66cf6) or another point's (0xa666e1,
 * 0xa66d0d) */
inline float beyond(const Float4A &plane, const Float4A &p, float from) /* derived name */
{
    return plane.x * p.x + plane.y * p.y + plane.z * p.z - from;
}

#endif
