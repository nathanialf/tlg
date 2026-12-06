/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node0082f070.h"

void FUN_0082bb10(void *object); /* derived name */

/* derived names: takes a node back from `parent` (null for a root), the
 * reverse of FUN_0082e290's step: a node whose stage text rules the current
 * stage out is left alone; the node is asked for state 4; one in state 0,
 * or in state 3 under a parent in state 2, stays; one marked at +0xf8 goes
 * to FUN_0082f070; one in state 2 to FUN_0082bb10; one in state 1 is marked
 * at +0x100. Otherwise one step is taken back: the parent's name out of its
 * names (for a root, its root mark cleared, if it had one), and once no step
 * is left it goes on to FUN_0082e9f0. FUN_0082f320 calls it as a root. */
void FUN_0082eee0(Node0082f070 *node, Node0082f070 *parent)
{
    if (node->outOfStage())
        return;
    node->unknownFC = 0;
    node->request = 4;
    if (node->state == 0)
        return;
    if (parent && node->state == 3 && parent->state == 2)
        return;
    if (node->unknownF8) {
        FUN_0082f070(node);
        node->request = 4;
        return;
    }
    if (node->state == 2) {
        FUN_0082bb10(node);
        return;
    }
    if (node->state == 1) {
        node->unknown100 = 1;
        node->unknown104 = 0;
        return;
    }
    if (parent) {
        --node->steps10c;
        const int index = node->names.indexOf(parent->name);
        if (index >= 0)
            node->names.removeSwap(index);
    } else {
        if (!node->unknown108)
            return;
        node->unknown108 = 0;
        --node->steps10c;
    }
    if (node->steps10c <= 0)
        FUN_0082e9f0(node, 0, 1);
}
