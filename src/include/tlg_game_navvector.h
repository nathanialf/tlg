/* Point helpers of the navigation code (three floats, x, y and z), inlined
 * at every use. All names derived. */
#ifndef TLG_GAME_NAVVECTOR_H
#define TLG_GAME_NAVVECTOR_H

/* derived name: a value times itself */
template <class T> inline T navSquared(T a) /* derived name */
{
    return a * a;
}

/* derived name: the squared distance between two points */
inline float navSquaredDistance(const float *from, const float *to) /* derived name */
{
    const float dx = to[0] - from[0];
    const float dy = to[1] - from[1];
    const float dz = to[2] - from[2];
    return dx * dx + dy * dy + dz * dz;
}

/* derived names: the square root the navigation code takes, defined out of
 * line with the allocation hooks (leaf_00b25420.cpp), so a unit's own
 * optimisation sees a call (its loads are not shared across it) and the
 * link inlines it; and the distance between two points through it */
float navSquareRoot(float x); /* derived name */

inline float navDistance(const float *from, const float *to) /* derived name */
{
    const float dx = to[0] - from[0];
    const float dy = to[1] - from[1];
    const float dz = to[2] - from[2];
    return navSquareRoot(dx * dx + dy * dy + dz * dz);
}

/* derived name: a point copied */
inline void navCopyPoint(float *destination, const float *source) /* derived name */
{
    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
}

/* derived name: the point a fraction t of the way from one point to another */
inline void navInterpolate(float *destination, const float *from, const float *to,
                           const float t) /* derived name */
{
    destination[0] = from[0] + (to[0] - from[0]) * t;
    destination[1] = from[1] + (to[1] - from[1]) * t;
    destination[2] = from[2] + (to[2] - from[2]) * t;
}

/* derived name: the difference of two points */
inline void navDifference(float *result, const float *to, const float *from) /* derived name */
{
    result[0] = to[0] - from[0];
    result[1] = to[1] - from[1];
    result[2] = to[2] - from[2];
}

/* derived name: the product of two differences across (x and z) */
inline float navDotAcross(const float *first, const float *second) /* derived name */
{
    return first[0] * second[0] + first[2] * second[2];
}

/* derived name: two points closer than 1/16384. The threshold is a guarded
 * static (0x581fdf8, its guard 0x581fdf0) made on first use, its value
 * 0x31800000 stored by the guard's block, shared by every inlined copy
 * (FUN_00907f70, FUN_009174c0). */
inline bool navSamePoint(const float *first, const float *second) /* derived name */
{
    static const float D_581fdf8 = navSquared(1.0f / 16384.0f);
    const float distance = navSquaredDistance(first, second);
    return distance < D_581fdf8;
}

#endif
