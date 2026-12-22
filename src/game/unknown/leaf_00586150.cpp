/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_array.h"
#include "tlg_game_machine005888f0.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b78f0.h"

/* the type "AnimationBlend2N" registers (leaf_00bdd2f0.cpp) */
extern Type00503fb0 *D_58b62c0;

int FUN_00c0c0b0(FrameOwner583950 *self, Object016b9108 *node); /* derived name */

/* derived names: a handler whose address Object016ab238's constructor takes
 * beside FUN_00585cb0's (0x525724), that one's body over a blend of many
 * children (AnimationBlend2N): its state byte taken from the owner's first list, 2
 * becomes 1, FUN_00c0c0b0 runs with the node, and when that has added two
 * entries or more to the machine's array the first of them is removed, or
 * the second when the value lies under half way between its two children.
 * Returns 0. */
int FUN_00586150(FrameOwner583950 *self, Object016b9108 *node) /* derived name */
{
    if (!node->isKindOf(D_58b62c0))
        return 0;
    Machine005888f0 *machine = self->unknown1b0;
    const BlendValue016b78f0 *value =
        self->cursor.select(node)
            ? reinterpret_cast<const BlendValue016b78f0 *>(self->cursor.value())
            : 0;
    u8 *state = self->selectState(node);
    const unsigned first = machine->entries.size();
    if (*state == 2)
        *state = 1;
    FUN_00c0c0b0(self, node);
    if (value && machine->entries.size() - first >= 2) {
        const float share = static_cast<Object016b78f0 *>(node)->share(*value);
        machine->entries.removeAt(first + (share < 0.5f));
    }
    return 0;
}
