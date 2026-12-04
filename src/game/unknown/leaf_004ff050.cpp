/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: two arrays of references to scene nodes another thread
 * may replace, held by pointer: the nodes to choose from and the ones to
 * pass over */
struct Nodes004ff050 {                                            /* derived name */
    Array05943280<AtomicRef0045c470<Object016b85e0>> *candidates; /* +0x0 */
    Array05943280<AtomicRef0045c470<Object016b85e0>> *excluded;   /* +0x8 */
};

/* the distance from a point to a node's position at +0x120 (the square
 * root's estimate under -ffast-math: `vrsqrtss`, zero for zero) */
static inline float distanceTo(const Float4A &point, const Object016b85e0 *node) /* derived name */
{
    const float dx = point.x - node->unknown120.x;
    const float dy = point.y - node->unknown120.y;
    const float dz = point.z - node->unknown120.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

/* derived names: the candidate nearest the point that is not among the
 * excluded (the first candidate when it is the only one, none for none),
 * found by the constructor (FUN_004ff050: the reference made empty with a
 * plain store, `mov qword [r12], 0`, and nothing returned); its one caller,
 * FUN_004f52d0, is not traced */
class Nearest004ff050 /* derived name */
{
  public:
    Nearest004ff050(const Nodes004ff050 &nodes, const Float4A &point);

  private:
    AtomicRef0045c470<Object016b85e0> nearest; /* +0x0 */
};

Nearest004ff050::Nearest004ff050(const Nodes004ff050 &nodes, const Float4A &point)
{
    if (!nodes.candidates->size())
        return;
    nearest = nodes.candidates->at(0);
    if (nodes.candidates->size() < 2)
        return;
    float best = distanceTo(point, nearest.get());
    for (unsigned i = 1; i < nodes.candidates->size(); ++i) {
        if (nodes.excluded->indexOf(nodes.candidates->at(i)) >= 0)
            continue;
        const float distance = distanceTo(point, nodes.candidates->at(i).get());
        if (distance < best) {
            nearest = nodes.candidates->at(i);
            best = distance;
        }
    }
}
