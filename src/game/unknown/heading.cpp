/* src/game/unknown/heading.cpp: the directions on the ground of
 * tlg_game_heading.h (game region; docs/TARGETS.md). */
#include "tlg_game_heading.h"
#include "tlg_game_vector.h"

void normalizeXZ(Float4 &v)
{
    const float lengthSquared = v.x * v.x + v.z * v.z;
    const float scale =
        lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    v.x = scale * v.x;
    v.z = scale * v.z;
}

/* the cosine kept to [-1, 1], then once more by the arc cosine's own bounds
 * (0x2ee6c1 to 0x2ee6f6) */
float degreesBetweenXZ(const Float4 &a, const Float4 &b)
{
    float cosine = a.x * b.x + a.z * b.z;
    if (cosine > 1.0f)
        cosine = 1.0f;
    else if (cosine < -1.0f)
        cosine = -1.0f;
    return acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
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
