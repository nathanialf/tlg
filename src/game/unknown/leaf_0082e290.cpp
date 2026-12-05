/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node0082f070.h"
#include "tlg_libc.h"

/* derived names: the record at +0x100 of the object the pointer at
 * 0x57c9390 holds: the current stage's name at +0x24 */
struct Stage057c9390 { /* derived name */
    u8 unknown0[0x24];
    Name name24; /* +0x24 */
};

struct Game057c9390_100 { /* derived name */
    u8 unknown0[0x100];
    Stage057c9390 *stage100; /* +0x100 */
};

extern Game057c9390_100 *D_57c9390;

void FUN_0082e490(Node0082f070 *node);                            /* derived name: not traced */
void FUN_0082e9f0(Node0082f070 *node, int unknown, int unknown2); /* derived name: not traced */

/* derived names: steps a node toward state 3 for `parent` (null for a
 * root): a node whose stage text rules the current stage out is left
 * alone (1); the node is asked for state 2; one in state 3 already has its
 * tree handed on (FUN_0082de00) and the parent's name added to its names;
 * one in state 2 steps its children first (0 from any of them gives 0),
 * then reaches state 3, its pending entries emptied, and goes on to
 * FUN_0082e9f0; any other state goes to FUN_0082e490 and gives 0 */
int FUN_0082e290(Node0082f070 *node, Node0082f070 *parent, int unknown)
{
    if (node->stage30.index != 0) {
        const Name &stage = D_57c9390->stage100->name24;
        if (stage.index == 0)
            return 1;
        const char *text = node->stage30.string();
        if ((strstr(text, stage.string()) != 0) == (text[0] == '~'))
            return 1;
    }
    node->request = 2;
    if (node->state == 3) {
        FUN_0082de00(node);
        if (parent) {
            ++node->steps10c;
            node->names.add(parent->name);
        }
        return 1;
    }
    if (node->state != 2) {
        FUN_0082e490(node);
        return 0;
    }
    for (Node0082f070 *const *child = node->children.begin(), *const *end = node->children.end();
         child != end; ++child)
        if (!FUN_0082e290(*child, node, unknown))
            return 0;
    node->unknown100 = 0;
    node->state = 3;
    ++node->steps10c;
    node->pending128.clear();
    if (!parent)
        node->unknown108 = 1;
    FUN_0082e9f0(node, 1, unknown);
    return 1;
}
