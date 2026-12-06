/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node0139c910.h"

/* derived names: sets the int at +0x450 of a node and, when it changed, of
 * every node below it: the other node of each of its linked sockets (the pointers from
 * +0x3e8, their count at +0xe4, each socket's node at +0x10), recursively.
 * Called directly. Class and method unknown. */
void FUN_0139c910(Node0139c910 *node, int value) /* derived name */
{
    if (node->unknown450 == value)
        return;
    node->unknown450 = value;
    for (int i = 0; i < node->linkCount; i++)
        FUN_0139c910(node->linkedSockets[i]->other, value);
}
