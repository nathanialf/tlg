/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node0082f070.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_sce_kernel.h"

extern float D_5946d78; /* derived name: the seconds in one tick of the time stamp counter */
extern int D_581c5e4;   /* derived name: the requests of all nodes not yet done */

extern "C" unsigned long sceKernelReadTsc(void); /* the time stamp counter */

void FUN_0136fe70(void *object, void *node, const Name &name); /* derived name: not traced */

/* derived names: asks a node and its children (first) for state 1, for a node whose stage text does
 * not rule the current stage out: its region made (FUN_0082de80), then, from state 0 and unless it is
 * held (+0x100, then +0x104 is set and no more), the loader asked for each name of its two lists and
 * for the empty name last, FUN_0136fe70 called with the node as each is done; the node keeps the
 * requests, their number and the time */
// NONMATCHING: 1,368 bytes for 1,368, 311 of 318 instructions in place (round 2850S). Left: the raised count of the
// last request is stored ahead of the compare with the capacity here, behind it in the base (0x82e90c, 0x82e913), and
// the address of FUN_0136fe70, which has no text yet, is a load here (0x82e693, 0x82e7a6, 0x82e8dc)
void FUN_0082e490(Node0082f070 *node)
{
    if (node->outOfStage())
        return;
    for (Node0082f070 *const *child = node->children.begin(), *const *end = node->children.end();
         child != end; ++child)
        FUN_0082e490(*child);
    FUN_0082de80(node);
    node->request = 1;
    if (node->unknown100) {
        node->unknown104 = 1;
        return;
    }
    if (node->state != 0)
        return;
    node->time114 = sceKernelReadTsc() * D_5946d78;
    const unsigned count = node->names50.size();
    const unsigned count2 = node->names80.size();
    const unsigned total = count + count2 + 1;
    node->state = 1;
    int found;
    do {
        found = node->waiting110;
    } while (compareAndSwap(&node->waiting110, found, total) != found);
    __sync_fetch_and_add(&D_581c5e4, total);
    node->pending128.clearOwned(total);
    for (unsigned i = 0; i < count; ++i)
        node->pending128.pushOwned(
            D_5938c40->unknown38->request(node->names50.at(i), FUN_0136fe70, node, 1, 0));
    for (unsigned i = 0; i < count2; ++i)
        node->pending128.pushOwned(
            D_5938c40->unknown38->request(node->names80.at(i), FUN_0136fe70, node, 1, 0));
    node->pending128.pushOwned(D_5938c40->unknown38->request(Name(), FUN_0136fe70, node, 1, 0));
}
