/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_collector00ce2470.h"

/* derived names: a node in no queue (neither link set) is taken into the queue at
 * +0x148 when it is of kind 7, with each of its children after it (their
 * count read once), into the one at +0x110 otherwise */
void FUN_00ce2470(Collector00ce2470 *collector, const Ref00503fb0<Node00ce2470> &node)
{
    if (node.get()->next || node.get()->pprev)
        return;
    if (node.get()->kind != 7) {
        FUN_013b0c60(&collector->queue110, node.get());
        return;
    }
    FUN_013b0c60(&collector->queue148, node.get());
    Node00ce2470 *parent = node.get();
    const unsigned count = parent->children.size();
    for (unsigned i = 0; i < count; ++i)
        FUN_00ce2470(collector, parent->children.at(i));
}
