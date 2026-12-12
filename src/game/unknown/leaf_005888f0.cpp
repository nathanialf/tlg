/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_array.h"
#include "tlg_game_machine005888f0.h"

/* derived names: the node FUN_005888f0 is given: two children at +0x28 and
 * +0x30, a block at +0x38 handed to the blend when its count at +0x40 is
 * not 0, and the blend's +0x34 at +0x50 */
struct Node005888f0 { /* derived name */
    u8 unknown0[0x28];
    Node583950 *first;  /* +0x28 */
    Node583950 *second; /* +0x30 */
    void *unknown38;    /* +0x38 */
    u32 unknown40;      /* +0x40 */
    u8 unknown44[0xc];
    int unknown50; /* +0x50 */
};

int FUN_00588fa0(void *vm, const CallArguments583950 *arguments); /* derived name */

/* derived names: a handler whose address FUN_00525530 takes: the node made
 * the current one (its value 0 when it is not in the list) and its state
 * byte read; a state of 0 becomes 1 with both children's states cleared, a
 * state past 2 is only left at +0xd8. The first child runs, then the
 * second under the machine's mode 6 (a (6, +0x1c8) pair on its stack while
 * its top is a 1), the mode restored after. When the frame is two levels
 * deeper than before, it is put back and a blend of the node's value
 * queued for FUN_00588fa0 one level deeper. The state then follows the
 * first child's: 0 and 2 take the second's, 1 and 3 their own; left at
 * +0xd8. Returns 0. Handler unknown. */
// NONMATCHING: 158/447 single-unit, 1742 bytes against 1712 (round 1795E: setMode's test of the
// current mode now the base's one masked compare, 0x588b3b..0x588b4c; 158/443, 1706 bytes in round
// 1793E). The shape is the base's (the switch's tail shared with a state past 2: 0x588f85; the
// base's one jump table, 0x15584a4, is that state switch: 0x588f6d, 0x588f72, 0x588f7a,
// 0x588f7f); left: (1) the register allocation: the base keeps the depth in r8d and parks self at
// -0x38 around each handler call, the build spills the depth; (2) setMode(previous) at 0x588d5c:
// the base sends mode 1 straight to its arm from the guard (`cmp edx, 1; je 0x588db3`), mode 3 to
// the slot switch, which holds only 2, 6 and 7 (compares, no table: 0x588d82..0x588e08); the build
// threads mode 3 to the empty slots as well and keeps case 1 in a seven-entry table. A lead from
// SimplifyCFG's rules (3.7.1, FoldValueComparisonIntoPredecessors, SafeToMergeTerminators): the
// slot switch folded into the `mode == 1` test before the `mode == 3` test is merged with it;
// the flag read before the switch (compile 2) blocks both folds: not that; (3) the blend's stores:
// the base in field order (+0x28 the 16-byte zero first), the build +0x40, +0x48 first; (4)
// FUN_00588fa0's address through the GOT (not defined in a single-unit module; `lea` in the base)
int FUN_005888f0(FrameOwner583950 *self, Node005888f0 *node) /* derived name */
{
    Machine005888f0 *machine = self->unknown1b0;
    const char *value = self->cursor.select(node) ? self->cursor.value() : 0;
    u8 *state = self->selectState(node);
    Node583950 *first = node->first;
    Node583950 *second = node->second;
    switch (*state) {
    case 0:
        *state = 1;
        if (first)
            self->clearState(first);
        if (second)
            self->clearState(second);
    case 1:
    case 2: {
        const int depth = self->frame->depth;
        int firstState = 0;
        if (first) {
            self->dispatch(first);
            firstState = self->unknownd8;
            self->unknownf4 = -1.0f;
        }
        int secondState = 0;
        if (second) {
            const int previous = machine->mode;
            machine->setMode(6);
            const int top = machine->stack.at(machine->stack.size() - 1).kind;
            if (top == 1) {
                const Entry005888f0 entry = {6, machine->unknown1c8};
                machine->stack.push(entry);
            }
            self->dispatch(second);
            secondState = self->unknownd8;
            if (top == 1)
                machine->stack.removeLast(1);
            machine->setMode(previous);
        }
        if (self->frame->depth - 2 == depth) {
            self->frame->depth = depth;
            Blend583950 blend;
            blend.weight = *reinterpret_cast<const float *>(value);
            blend.unknown8 = node->unknown40 ? &node->unknown38 : 0;
            blend.shape = 0;
            blend.view = 0;
            blend.sourceId = 0;
            blend.sourceView = 0;
            blend.count = 0;
            blend.unknown34 = node->unknown50;
            blend.node = node;
            self->frame->pushDeeper(FUN_00588fa0, blend);
        }
        switch (firstState) {
        case 0:
            *state = secondState;
            break;
        case 1:
            *state = 1;
            break;
        case 2:
            *state = secondState;
            break;
        case 3:
            *state = 3;
            break;
        }
        break;
    }
    }
    self->unknownd8 = *state;
    return 0;
}
