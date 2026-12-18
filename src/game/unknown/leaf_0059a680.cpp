/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"

/* derived names: a node with a list of nodes, the array at +0x30 and its
 * count at +0x38 (FUN_0059a680). */
struct NodeArray59a680 /* derived name */
{
    u8 unknown0[0x30];
    Node583950 **nodes; /* +0x30 */
    unsigned count;     /* +0x38 */
};

/* derived names: a handler whose address FUN_00525530 takes: with its
 * argument in the owner's list and in the state 1 (lea at 0x526029), dispatches each node of
 * its list through the owner's handler table; returns 0. Handler unknown. */
// NONMATCHING: 19/76, 202 bytes of 218 single (round 2034C, 3 compiles; 27/76 with the test before the loop, whose
// zero arms thread to the return): the state tested in the loop (LoopUnswitch hoists it under the rotated loop's
// guard) gives the base's order, the count first (`mov r15d, [rsi+0x38]; test r15, r15; je` at 0x59a700) and
// then the state, with every zero arm joining. Left: the base keeps the state an i8 phi (`mov al, byte [rcx]`
// at 0x59a6f2, `movzx eax, al; cmp eax, 1` at 0x59a709: EmitCmp widening an i8 compare) with each zero arm its
// own block; here InstCombine's FoldOpIntoPhi (InstructionCombining.cpp:759) moves the zext into the load's arm
// (`%phitmp`, unit IR), so the phi is i32 and its zeros are set before the branches (`xor edi, edi`). The same
// with `u8 current = 0; if (state) current = *state;`. Lead: what makes FoldOpIntoPhi refuse (the load's arm
// reachable from the zext's block, an incoming phi after LoopSimplify, cookbook 6952 and 11750)
int FUN_0059a680(Owner583950 *self, NodeArray59a680 *node) /* derived name */
{
    const u8 *state = self->selectState(node);
    const u8 current = state ? *state : 0;
    Node583950 **end = node->nodes + node->count;
    for (Node583950 **child = node->nodes; child != end; ++child) {
        if (current == 1)
            self->dispatch(*child);
    }
    return 0;
}
