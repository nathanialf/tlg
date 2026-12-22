/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object016a9200.h"
#include "tlg_game_object016a9238.h"
#include "tlg_math.h"

void FUN_0020c3b0(Float4A *rotation, float x, float y, float z); /* derived name */

/* derived name: the rotation of three angles, as FUN_003eadc0 makes it too
 * (0x3eb320, 0x3eb8bf) */
static inline Float4A rotationOf(const Float4 &angles) /* derived name */
{
    Float4A rotation;
    FUN_0020c3b0(&rotation, angles.x, angles.y, angles.z);
    return rotation;
}

/* Ai2ObstacleExt: for each of the three pool owners there is and the types
 * name (bits 0 to 2; FUN_003eadc0 hands its navmeshType on), a new obstacle
 * for each of the extension's: at its offset turned by its own angles and by
 * the extension's rotation, half its height below; the handle kept. Then the
 * radii summed. */
// NONMATCHING: 111 of 113, 482 of 482 bytes (2 compiles, round 2214B): one pair in the other order
// before the last loop: the base loads the count, then makes the sum zero (0x3e848b, 0x3e848e); here
// the zero comes first. Lead, not compiled: the count declared before the sum
void Object016a9238::FUN_003e8300(const Array05943280<Owner00908fb0 *> &owners, u32 types)
{
    for (int i = 0; i < 3; ++i) {
        if (!owners.at(i) || !(types & (1 << i)))
            continue;
        const unsigned count = Ai2Obstacle.size();
        for (unsigned j = 0; j < count; ++j) {
            Object016a9200 *obstacle = static_cast<Object016a9200 *>(Ai2Obstacle.at(j).get());
            const Float4A turned =
                FUN_01343bb0(obstacle->translation(), rotationOf(obstacle->rotation()));
            const Float4A offset = FUN_01343bb0(turned, rotation);
            Float4A point = position + Vector0077bac0(offset);
            point.y -= obstacle->height * 0.5f;
            obstacle->handles[i] =
                FUN_00908fb0(owners.at(i), point, obstacle->radius, obstacle->height);
        }
    }
    float sum = 0.0f;
    const unsigned count = Ai2Obstacle.size();
    for (unsigned i = 0; i < count; ++i)
        sum += static_cast<Object016a9200 *>(Ai2Obstacle.at(i).get())->radius;
    radii = sum;
}
