/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_item011b62f0.h"
#include "tlg_game_request016d5800.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: the ground between two points classified (FUN_011b86b0):
 * the mesh's height under 21 points evenly spaced from the first to the
 * second, a point without one given a neighbour's; 0 where the two are less
 * than a hundredth apart (called by FUN_011b43d0) */
int FUN_011b6430(const Float4 &from, const Float4 &to, Mesh00912740 *mesh) /* derived name */
{
    const float x = to.x - from.x;
    const float y = to.y - from.y;
    const float z = to.z - from.z;
    if (x * x + y * y + z * z < 1e-4f)
        return 0;
    Item011b62f0 items[21];
    Height016d5800 heights[21];
    Object016d5800 request(heights, from, to, 0.2f, 21, 3.0f);
    FUN_00912740(mesh, &request);
    const float stepX = x / 20.0f;
    const float stepY = y / 20.0f;
    const float stepZ = z / 20.0f;
    for (int i = 0; i < 21; ++i) {
        items[i].point =
            Float4A(from.x + stepX * i, from.y + stepY * i, from.z + stepZ * i, from.w);
        if (heights[i].found) {
            items[i].state = 1;
            items[i].point.y = heights[i].height;
        } else {
            items[i].state = 0;
        }
    }
    FUN_011b8890(items);
    return FUN_011b86b0(items, 20, sqrtf(x * x + z * z));
}
