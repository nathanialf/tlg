/* derived names: a segment held against a plane and cut by it, as the clip by one
 * plane (FUN_00a66630) and by a box's faces (FUN_00a66ab0) do in line */
#ifndef TLG_GAME_PLANE_CLIP_H
#define TLG_GAME_PLANE_CLIP_H

#include "tlg_libc.h"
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

/* derived name: whether both ends of the segment lie behind the plane: the test of
 * the clip by one plane (0xa66650 to 0xa666a0) and of the box's first loop over
 * its faces (0xa66c37 to 0xa66c8c) */
inline bool areBehind(const Float4A &plane, const Float4A &a, const Float4A &b) /* derived name */
{
    return along(plane, a) - plane.w < 0.0f && beyond(plane, b, plane.w) < 0.0f;
}

/* derived name: the end of the segment that lies behind the plane moved onto it
 * (its w kept from a), the ends left alone when both lie on one side or the
 * segment runs along the plane: the clip by one plane (from 0xa666ba) and the
 * box's second loop over its faces (0xa66cb7 to 0xa66d99) */
inline void cutByPlane(const Float4A &plane, Float4A *a, Float4A *b) /* derived name */
{
    const float alongA = along(plane, *a);
    const float da = alongA - plane.w;
    if (beyond(plane, *b, plane.w) * da > 0.0f)
        return;
    const float denominator = beyond(plane, *b, alongA);
    if (fabsf(denominator) > 1e-5f) {
        const float ratio = -da / denominator;
        const float t = ratio < 0.0f ? 0.0f : (ratio < 1.0f ? ratio : 1.0f);
        const Float4A point(a->x + t * (b->x - a->x), a->y + t * (b->y - a->y),
                            a->z + t * (b->z - a->z), a->w);
        if (da < 0.0f)
            *a = point;
        else
            *b = point;
    }
}

#endif
