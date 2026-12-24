/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_element01063ac0.h"

/* derived name: how far a point is under a plane, from the foot of the
 * plane's normal: the point's lanes are read ahead of its differences, and
 * the two ends' sums have one form (0x1063fca to 0x1064025), as
 * FUN_01003810's distanceUnder (func_01000ba0.cpp) */
static inline float distanceUnder(float footX, float footY, float footZ, float nx, float ny,
                                  float nz, float x, float y, float z)
{
    const float awayX = footX - x;
    const float awayY = footY - y;
    const float awayZ = footZ - z;
    return awayX * nx + awayY * ny + awayZ * nz;
}

/* derived names: where the segment from (x, y, z) to `to` crosses the plane
 * through (px, py, pz) across the unit normal (nx, ny, nz): the ends' signed
 * distances from the plane (under 1e-5 taken as on it); 0 when both are on it
 * or both on one side, else 1 and the point between them at the distances'
 * ratio, its w the end's. Its three calls are FUN_010532f0's (0x1054d07,
 * 0x1054d76, 0x1054e77), each with the point, the normal and the start as nine
 * floats, eight in registers and the last on the stack, and the result tested as
 * an int. The same instructions stand at 0xf52d40, 0x1003810 and 0x12149b0. */
int FUN_01063fa0(Vector01063ac0 *hit, const Vector01063ac0 &to, float px, float py, float pz,
                 float nx, float ny, float nz, float x, float y, float z)
{
    const float height = px * nx + py * ny + pz * nz;
    const float footX = nx * height;
    const float footY = ny * height;
    const float footZ = nz * height;
    float first = distanceUnder(footX, footY, footZ, nx, ny, nz, x, y, z);
    float second = distanceUnder(footX, footY, footZ, nx, ny, nz, to.x, to.y, to.z);
    if (fabsf(first) < 1e-5f)
        first = 0.0f;
    if (fabsf(second) < 1e-5f)
        second = 0.0f;
    if (second == 0.0f && first == 0.0f)
        return 0;
    if (!((first >= 0.0f && second <= 0.0f) || (first <= 0.0f && second >= 0.0f)))
        return 0;
    const float share = fabsf(first) / (fabsf(first) + fabsf(second));
    const float alongX = to.x - x;
    const float alongY = to.y - y;
    const float alongZ = to.z - z;
    *hit = Vector01063ac0(x + alongX * share, y + alongY * share, z + alongZ * share, to.w);
    return 1;
}
