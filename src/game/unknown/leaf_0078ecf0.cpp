/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ad548.h"

/* derived name: the edge's support taken (both read before the count is
 * raised, `mov r13, [r12+0x78]; mov rsi, [r12+0x80]` at 0x78ed07; the new
 * pointer first in the exchange's compare, `cmp r13, rbx` at 0x78ed54), the
 * distance from the edge's point to the given one kept (the square root's
 * estimate under -ffast-math: `vrsqrtss`, zero for zero) and the point kept */
void Object016ad548::FUN_0078ecf0(const PathPoint00b0bbf0 *edge,
                                  const Float4A &point) /* derived name */
{
    link100.setTarget(edge->support.value, edge->support.object);
    const float dx = point.x - edge->position.x;
    const float dy = point.y - edge->position.y;
    const float dz = point.z - edge->position.z;
    link100.distance = sqrtf(dx * dx + dy * dy + dz * dz);
    link100.point = point;
}
