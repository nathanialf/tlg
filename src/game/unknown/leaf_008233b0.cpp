/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7948.h"

/* derived names: the node of the graph whose name is the string's taken out
 * of PathNode, every edge of PathEdge that ends at it removed first, the
 * last first, through slot 15; whether there was one. Called by FUN_00359990
 * and FUN_008271e0 with a name's string. */
int Object016c7948::FUN_008233b0(const char *string)
{
    Name name(Name::intern(string));
    int removed = 0;
    for (unsigned i = 0; i < PathNode.size(); ++i) {
        Object016aea40 *node = PathNode.at(i).get();
        if (node->name == name) {
            for (int j = PathEdge.size() - 1; j >= 0; --j) {
                Object016aeab0 *edge = PathEdge.at(j).get();
                if (edge->first() == node || edge->second() == node)
                    removeEdge(j);
            }
            PathNode.removeAt(i);
            removed = 1;
            break;
        }
    }
    return removed;
}
