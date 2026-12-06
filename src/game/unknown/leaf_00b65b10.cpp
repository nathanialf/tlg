/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node0139c910.h"

/* derived name: the last group number handed out; read and written by
 * direct address here */
static int D_58352e0;

/* derived names: slot 0 of the vtable at 0x16b6b78 (FUN_00b659b0 is slot 0
 * of its sibling 0x16b6b50; leaf_00b65860.cpp): each joined socket parted
 * from the other node's and from this one, this node given a new group
 * number each time; then the node marked unjoined and its int at +0x8 set
 * to -1 */
void FUN_00b65b10(Node0139c910 *node) /* derived name */
{
    if (node->joined) {
        for (int i = 0; i < 8; ++i) {
            Socket0139c910 &socket = node->sockets[i];
            if (socket.state == 2) {
                FUN_0139c970(socket.other, socket.otherSocket);
                FUN_0139c970(node, i);
                FUN_0139c910(node, ++D_58352e0);
            }
        }
    }
    node->unknowne0 = 0;
    node->joined = false;
    node->unknown8 = -1;
}
