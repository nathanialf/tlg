/* src/game/unknown/heading.cpp: the directions on the ground of
 * tlg_game_heading.h (game region; docs/TARGETS.md). */
#include "tlg_game_heading.h"
#include "tlg_game_vector.h"

void normalizeXZ(Float4 &v)
{
    /* read once, ahead of the test: the scale is the first factor of both
     * products (0x2ee685, 0x41dfb1, 0x41ea29) */
    const float x = v.x;
    const float z = v.z;
    const float lengthSquared = x * x + z * z;
    const float scale =
        lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    v.x = scale * x;
    v.z = scale * z;
}

float lengthSquaredXZ(const Float4 &v)
{
    return v.x * v.x + v.z * v.z;
}

Float4A levelDirection(const Float4A &v)
{
    Float4 level(v.x, 0.0f, v.z, v.w);
    normalizeXZ(level);
    return level;
}

/* the cosine kept to [-1, 1], then once more by the arc cosine's own bounds
 * (0x2ee6c1 to 0x2ee6f6) */
float degreesBetweenXYZ(const Float4 &a, const Float4 &b)
{
    /* x leads the sum and is worked out first, the second operand of each
     * product is the first of the two (0x2ee6a9 to 0x2ee6b1): three terms, of
     * which that of y is zero at the uses seen */
    float cosine = a.x * b.x + a.y * b.y + a.z * b.z;
    if (cosine > 1.0f)
        cosine = 1.0f;
    else if (cosine < -1.0f)
        cosine = -1.0f;
    return acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
}

/* y leads the sum, then x, then z (0x1117c24, 0x1117c30) */
float dotProductXYZ(const Float4A &a, const Float4A &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

float dotProductXZ(const Float4A &a, const Float4A &b)
{
    return a.x * b.x + a.z * b.z;
}

/* the same clamps (0x441c5e to 0x441c72, 0x441c7a to 0x441c97) */
float degreesBetweenXYZ(const Float4A &a, const Float4A &b)
{
    float cosine = a.x * b.x + a.y * b.y + a.z * b.z;
    if (cosine > 1.0f)
        cosine = 1.0f;
    else if (cosine < -1.0f)
        cosine = -1.0f;
    return acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
}
