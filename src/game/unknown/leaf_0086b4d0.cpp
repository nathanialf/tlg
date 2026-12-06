/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node0086b4d0.h"

/* derived names: the runner: its nodes at +0x58, the groups of nodes at +0x70 */
struct Runner0086b4d0 { /* derived name */
    u8 unknown0[0x58];
    Array05943280<Node0086b4d0 *> nodes;     /* +0x58 */
    Array05943280<Node0086b4d0 *> groups[1]; /* +0x70 */
};

/* derived name: the context's group stepped, every node of it, or every node
 * when the group is empty; the results or'ed */
// NONMATCHING: 877 of 882 bytes, structure equal; the allocator swaps r12/r14 (runner, result) and r13/r15 (count, node) and spills the group count once more
int FUN_0086b4d0(Runner0086b4d0 *runner, Object01347c00 *context) /* derived name */
{
    const unsigned count = runner->groups[context->group].size();
    if (count == 0) {
        int result = 0;
        const unsigned nodes = runner->nodes.size();
        for (unsigned i = 0; i < nodes; ++i)
            result |= runner->nodes.at(i)->step(context);
        return result;
    }
    int result = runner->groups[context->group].at(0)->step(context);
    for (unsigned i = 1; i < count; ++i)
        result |= runner->groups[context->group].at(i)->step(context);
    return result;
}
