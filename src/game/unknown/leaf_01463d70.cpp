/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_curve01463d70.h"
#include "tlg_libc.h"

/* FUN_01463d70: the line walked from point 6 by `distance` over the ground:
 * each segment's length on x and z taken off the distance until one holds
 * it, then the point within that segment (w the near point's); the line's
 * end when the distance runs past it. Called twice by FUN_0119aa00. */
// NONMATCHING: 1401 bytes for 1423, the loops unrolled as the base's (six and five segments,
// one shared tail). Left: the base's tail reads the near point again (x through a pointer
// carried out of the loop, `lea r8, [rcx + 0x60]` in each exit; y, z, w by the index) and keeps
// only the far point's x and z in registers; here all four loop values reach the tail. A loop
// carrying the near x and z as floats gives the fresh reads (by index, 1343 bytes) but not the
// pointer; a while loop is not unrolled (701 bytes).
int Curve01463d70::FUN_01463d70(float distance, Float4A *out) const
{
    if (distance > 0.0f) {
        for (int i = 6; i > 0; --i) {
            const Float4A &near = points[i];
            const Float4A &far = points[i - 1];
            float x = far.x - near.x;
            float z = far.z - near.z;
            float length = sqrtf(x * x + z * z);
            if (distance <= length) {
                float t = distance / length;
                out->set((1.0f - t) * near.x + t * far.x, (1.0f - t) * near.y + t * far.y,
                         (1.0f - t) * near.z + t * far.z, near.w);
                return i - 1;
            }
            distance -= length;
        }
        *out = points[0];
        return 0;
    }
    distance = -distance;
    for (int i = 6; i < 11; ++i) {
        const Float4A &near = points[i];
        const Float4A &far = points[i + 1];
        float x = far.x - near.x;
        float z = far.z - near.z;
        float length = sqrtf(x * x + z * z);
        if (distance <= length) {
            float t = distance / length;
            out->set((1.0f - t) * near.x + t * far.x, (1.0f - t) * near.y + t * far.y,
                     (1.0f - t) * near.z + t * far.z, near.w);
            return i + 1;
        }
        distance -= length;
    }
    *out = points[11];
    return 11;
}
