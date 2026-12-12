/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object0136f730.h"
#include "tlg_game_renderable008f3650.h"

extern const Type00503fb0 *D_5948b00; /* derived name: the node's type (leaf_00811d10.cpp) */

/* derived names: the node's children of the node's type walked first, each
 * under a reference of its own, then every part of the node's renderables
 * (the counts read once) that shows `from` is made to show `to`, which is
 * marked (+0x1e4) */
// NONMATCHING: in a mini with func_00503fb0.cpp (c1407/p13a0.sh) 1325 bytes for 905 (2 compiles):
// the unit's LoopUnswitch splits the parts' loop on `to` (stage-1 IR `.lr.ph.split.us`), where the
// base keeps one loop with both tests of r13 inside (0x8115dd, 0x811670): its loop was over the
// pass's size threshold of 100 or not there when the pass ran. The same loop as a renderable's
// method in leaf_008f3650.cpp is not inlined in the mini (403 bytes, the call kept). Before it,
// the walk of the children is the base's but for the release's null test after the recursive call
void FUN_008113a0(Object016b85e0 *node, Node00811730 *from, Node00811730 *to) /* derived name */
{
    if (!node)
        return;
    const unsigned childCount = node->children.size();
    for (unsigned i = 0; i < childCount; ++i) {
        Ref00503fb0<Object016b85e0> child(node->childAt(i));
        if (child.get()->isKindOf(D_5948b00))
            FUN_008113a0(child.get(), from, to);
    }
    const unsigned componentCount = node->components.size();
    for (unsigned i = 0; i < componentCount; ++i) {
        Object016b9108 *component = node->componentAt(i);
        if (!component || !component->isKindOf(D_5948180))
            continue;
        Renderable008f3650 *renderable = static_cast<Renderable008f3650 *>(component);
        const unsigned partCount = renderable->parts.size();
        for (unsigned j = 0; j < partCount; ++j) {
            AtomicRef0045c470<Part008113a0> part(renderable->parts.at(j));
            Node00811730 *shown = part.get()->shown();
            if (shown && shown == from) {
                part.get()->node28.set(to);
                if (to)
                    to->unknown1e4 = 1;
            }
        }
    }
}
