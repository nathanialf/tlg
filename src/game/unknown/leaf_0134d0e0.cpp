/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8830.h"
#include "tlg_game_object016c7598.h"

/* derived names: every node's list of its edges emptied, its block kept
 * (only the count stored, `mov dword [rcx+0x250], 0`), then each edge given
 * its index in PathEdge and put in the lists of the two nodes it joins,
 * where it is not there yet. Called by slot 11 and slots 13 to 16 of the
 * class and of Object016cb520 (tlg_game_object016cb520.h), whose own copy
 * the executable folds with this one: a graph's node is of the class with
 * the list at +0x248. */
void Object016c7608::FUN_0134d0e0()
{
    for (unsigned i = 0; i < PathNode.size(); ++i)
        static_cast<Object016c7598 *>(PathNode.at(i).get())->edges.removeAll();
    for (unsigned i = 0; i < PathEdge.size(); ++i) {
        Object016aeab0 *edge = PathEdge.at(i).get();
        edge->setIndex(i);
        Object016c7598 *from = static_cast<Object016c7598 *>(edge->first());
        if (!from->hasEdge(i))
            from->edges.push(i);
        Object016c7598 *to = static_cast<Object016c7598 *>(edge->second());
        if (!to->hasEdge(i))
            to->edges.push(i);
    }
}
