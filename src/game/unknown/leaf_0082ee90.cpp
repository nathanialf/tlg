/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node0082f070.h"

/* derived names: a callback whose address the function before it (ending at
 * 0x82ee88) stores with a context pointer into an array of 16-byte entries
 * (callback, context). Dispatches on the node's state (a four-case jump
 * table, 0x15587a4): 0 gives 1; 1 and any other value give 0; 2 steps the
 * node (FUN_0082e290, as a root, with 1) and gives 0; 3 gives whether the
 * int at +0xd0 is zero. Class and method unknown. */
int FUN_0082ee90(Node0082f070 *self)
{
    switch (self->state) {
    case 0:
        return 1;
    case 1:
        return 0;
    case 2:
        FUN_0082e290(self, 0, 1);
        return 0;
    case 3:
        return self->unknownD0 == 0;
    default:
        return 0;
    }
}
