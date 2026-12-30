/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016ace40.h"
#include "tlg_libc.h"

/* derived names: the first link takes a new target: the pair it had is kept in the second with its
 * distance, the pair is set from the point's support (both read and the reference held before the
 * pair's is exchanged, then the value stored), and the distance from the point's position to the
 * given one and that position are stored. The distance is sqrtf's: under -ffast-math LLVM 3.7 makes
 * it the reciprocal square root estimate refined once and multiplied by the argument, 0 for 0
 * (DAGCombiner::BuildRsqrtEstimate). Its two callers are slots 6 and 8 (0x7764e0, 0x7779f9) */
void Object016ace40::FUN_00776990(const PathPoint00b0bbf0 *point, const Float4A *position)
{
    FUN_00777d30(&link130, &link100);
    link130.distance = link100.distance;
    link100.setTarget(point->support.value, point->support.object);
    float x = position->x - point->position.x;
    float y = position->y - point->position.y;
    float z = position->z - point->position.z;
    link100.distance = sqrtf(x * x + y * y + z * z);
    link100.unknown20 = *position;
}
