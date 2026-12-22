/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aea40.h"
#include "tlg_game_object016aeab0.h"
#include "tlg_game_object016a87b8.h"
#include "tlg_game_object016a8830.h"
#include "tlg_game_object016c7598.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: the edge with one of the flags that is reached with the
 * most range left, going from an edge over its node: the edge itself when
 * it has one, the range left added to `left` and the node's position
 * stored; else the best over the node's other open edges, each entered at
 * its other end with its length taken from the range, null when there is
 * none in range. Called by FUN_00349d90 for both ends of an edge and by
 * itself. The marks keep a node's edge from being tried twice in one call */
Object016a87b8 *FUN_003512a0(const Object016a8830 *path, Object016a87b8 *edge,
                             const Object016c7598 *node, u64 flags, float *left, Float4A *position,
                             float range) /* derived name */
{
    if (edge->hasAiFlags(flags)) {
        *left += range;
        *position = node->unknown120;
        return edge;
    }

    Object016a87b8 *best = 0;
    bool tried[128] = {};
    const unsigned count = node->edges.size();
    for (unsigned i = 0; i < count; ++i) {
        const u32 index = node->edges.at(i);
        Object016a87b8 *next = static_cast<Object016a87b8 *>(path->edge(index));
        if (!next || next == edge || tried[index] || !next->isOpen())
            continue;
        if (index < 128)
            tried[index] = true;
        const Object016c7598 *other = static_cast<const Object016c7598 *>(next->first());
        if (other == node)
            other = static_cast<const Object016c7598 *>(next->second());
        const Object016aea40 *first = next->first();
        const Object016aea40 *second = next->second();
        const float dx = second->unknown120.x - first->unknown120.x;
        const float dy = second->unknown120.y - first->unknown120.y;
        const float dz = second->unknown120.z - first->unknown120.z;
        const float rest = range - sqrtf(dx * dx + dy * dy + dz * dz);
        if (rest > 0.0f) {
            float nextLeft = 0.0f;
            Float4A nextPosition;
            Object016a87b8 *found =
                FUN_003512a0(path, next, other, flags, &nextLeft, &nextPosition, rest);
            if (!best) {
                best = found;
                *left += nextLeft;
                *position = nextPosition;
            } else if (nextLeft > *left) {
                best = found;
                *left += nextLeft;
                *position = nextPosition;
            }
        }
    }
    return best;
}
