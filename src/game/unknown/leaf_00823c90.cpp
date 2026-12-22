/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7948.h"

/* derived name: slot 16 of the graph (tlg_game_object016c7948.h): the
 * text's name (interned as a copy) compared with each edge's; the first
 * edge that has it is taken out (slot 15, given its index) and the answer
 * is 1, else 0; the name is released last. */
int Object016c7948::removeEdgeNamed(const char *string)
{
    const unsigned interned = Name::intern(string);
    Name wanted(interned);
    int found = 0;
    for (unsigned i = 0; i < PathEdge.size(); ++i) {
        if (PathEdge.at(i).get()->name == wanted) {
            removeEdge(i);
            found = 1;
            break;
        }
    }
    return found;
}
