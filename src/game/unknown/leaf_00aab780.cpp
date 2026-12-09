/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_libc.h"
#include "tlg_math.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

/* derived names: the last points of a node a name names (at +0x1e00 of
 * FUN_00aa55a0's object, which sets the name and clears the count before
 * each call): the points kept at +0x30, at most the count at +0x28, the
 * last point plus the weighted steps between them at +0x10, the length of
 * the path at +0x20 */
struct Trail00aab780 { /* derived name */
    Name name;         /* +0x0 */
    u8 unknown4[0xc];
    Float4A smoothed;              /* +0x10 */
    float length;                  /* +0x20 */
    float weight;                  /* +0x24 */
    unsigned limit;                /* +0x28 */
    Array05943280<Float4A> points; /* +0x30 */
};

/* derived name: the node's point at +0x120 appended to the trail (the
 * oldest points dropped first while the trail is full); with four points
 * or more the smoothed point is the new point plus the weighted steps
 * between the points, and the length is the sum of the steps' lengths */
// NONMATCHING: 171/177 at 728 bytes for 728 in a mini with func_00503fb0.cpp (round 1430C, 3 compiles):
// left the smoothing loop's operand order: the base has weight * dx, weight * dy, dz * weight and
// (product + x), (y + product), (z + product), where the build puts the weight and the sums first
// in all three (Reassociate's ranks: the order the lanes, the weight and the sums are loaded in)
// Round 1643C (1 compile, dumps c1643/w/aab780_all.ll): with -ffast-math Reassociate puts the
// operand of higher rank first, a tie kept in source order; a load's rank is its place among the
// loop block's loads (Reassociate.cpp 3.7.1:298), an operation's 1 + its operands' highest. The
// base's six orders need, at that pass: the weight loaded after x's and y's lanes and no later than
// z's (z * weight on a tie), the smoothed x read before the weight, y and z read after it, and all
// six lanes read before the first store (the base's loads come first). Writing z's difference
// inside its statement after the x store gave all six orders (160/177: its lanes then load after
// the stores). Lead: smoothed.x read before the lanes, the weight read right after z's lanes.
void FUN_00aab780(Trail00aab780 *trail)
{
    Object016b85e0 *node = findNamed<Object016b85e0>(trail->name, D_5939080);
    if (!node)
        return;
    while (trail->points.size() >= trail->limit)
        trail->points.removeAt(0);
    const Float4A &position = node->unknown120;
    *trail->points.append() = position;
    const unsigned count = trail->points.size();
    trail->smoothed = position;
    if (count >= 4) {
        for (unsigned i = 1; i < count; ++i) {
            const Float4A &point = trail->points.at(i);
            const Float4A &previous = trail->points.at(i - 1);
            const float x = point.x - previous.x;
            const float y = point.y - previous.y;
            const float z = point.z - previous.z;
            trail->smoothed.x += trail->weight * x;
            trail->smoothed.y += trail->weight * y;
            trail->smoothed.z += z * trail->weight;
        }
    }
    trail->length = 0.0f;
    for (unsigned i = 1; i < count; ++i) {
        const Float4A &point = trail->points.at(i);
        const Float4A &previous = trail->points.at(i - 1);
        const float x = previous.x - point.x;
        const float y = previous.y - point.y;
        const float z = previous.z - point.z;
        trail->length += sqrtf(x * x + y * y + z * z);
    }
}
