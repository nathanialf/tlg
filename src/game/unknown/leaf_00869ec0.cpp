/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node0086b4d0.h"

/* derived names: a runner of the class whose vtable is at 0x16af078
 * (config/vtables.derived.base.txt): its nodes at +0x58, as FUN_0086b4d0's
 * runner holds them (leaf_0086b4d0.cpp) */
struct Runner00869ec0 { /* derived name */
    u8 unknown0[0x58];
    Array05943280<Node0086b4d0 *> nodes; /* +0x58 */
};

/* derived name: slot 5 of the vtable at 0x16af078: every node stepped, the
 * results or'ed (FUN_0086b4d0's path for an empty group) */
// NONMATCHING: 328 bytes as the base, structure equal: the loop counter's zero is made before the
// result's (the base: result first) and step()'s running/finished flags take r12/r13 where the
// base has r13/r12 (declaring finished first in tlg_game_node0086b4d0.h orders the zeros as the
// base but puts the cmove first; not kept), FUN_0086b4d0's allocator class
int FUN_00869ec0(Runner00869ec0 *runner, Object01347c00 *context) /* derived name */
{
    int result = 0;
    const unsigned nodes = runner->nodes.size();
    for (unsigned i = 0; i < nodes; ++i)
        result |= runner->nodes.at(i)->step(context);
    return result;
}
