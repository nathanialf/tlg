/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node0139c910.h"

/* derived names: socket `index` of the node parted. Its end, joined (state 2:
 * taken out of the joined ends, the last moved into its place) or joining
 * (3), is made free (1) and placed again at its point of the node's shape;
 * the socket is taken out of the links the same way, cleared (state 4, no
 * other, index -1) and its point kept before it is set to the origin; the
 * links one fewer, the parted count one more (FUN_00b65b10 calls it from
 * both sides) */
// NONMATCHING: 14/111, 574 bytes against 553 (round 1301S, two compiles): the end's address
// (&ends[index], compared in the joined-ends search) is the switch load's base in the entry
// block here, so instcombine keeps the state load as a zero GEP over it (shouldMergeGEPs: the
// base has other uses) and the `state = 1` store goes through the register (`lea rdx` in the
// entry, `mov [rdx], 1`); the base folds the store to [rbx+rcx*4+0x338] and makes the lea in
// the search's preheader only. Lead: a form where the compared pointer is not the GEP the
// switch reads through at instcombine time.
void FUN_0139c970(Node0139c910 *node, int index)
{
    switch (node->ends[index].state) {
    case 2:
        for (int i = 0; i < node->endCount; ++i) {
            if (node->joinedEnds[i] == &node->ends[index]) {
                node->joinedEnds[i] = node->joinedEnds[node->endCount - 1];
                node->joinedEnds[node->endCount - 1] = 0;
                --node->endCount;
                break;
            }
        }
        /* fall through */
    case 3: {
        End0139c910 &end = node->ends[index];
        end.state = 1;
        const Point0139c660 &point = D_5834fe0[node->shape][index];
        const Matrix0139c660 &placement = node->placement;
        end.position.x =
            point.x * placement.m[0][0] + point.y * placement.m[1][0] + placement.m[2][0];
        end.position.y =
            point.x * placement.m[0][1] + point.y * placement.m[1][1] + placement.m[2][1];
        end.socket = index;
        break;
    }
    }
    Socket0139c910 &socket = node->sockets[index];
    for (int i = 0; i < node->linkCount; ++i) {
        if (node->linkedSockets[i] == &socket) {
            node->linkedSockets[i] = node->linkedSockets[node->linkCount - 1];
            node->linkedNodes[i] = node->linkedNodes[node->linkCount - 1];
            node->linkedSockets[node->linkCount - 1] = 0;
            node->linkedNodes[node->linkCount - 1] = 0;
            break;
        }
    }
    socket.state = 4;
    socket.otherSocket = 0;
    socket.other = 0;
    socket.otherIndex = -1;
    socket.joined = false;
    socket.unknown20 = 2.0f;
    socket.unknown24 = 1.0f;
    socket.previous = socket.current;
    socket.current = Point0139c660::zero();
    node->unknownec = 2.0f;
    --node->linkCount;
    ++node->unknowne0;
}
