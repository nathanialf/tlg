/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_object016b6c98.h"
#include "tlg_game_object016b85e0.h"

/* derived names: slot 10 of the vtable at 0x16b6c98. The node's rows at
 * +0x120 and +0x140 are copied to +0x40 and +0x50 when there is a node;
 * then, with a reference at +0x70, the node's component is found into +0x60
 * (FUN_009f5540) and, when it holds its ints at +0x58 and +0xb0, the name
 * of the object at +0x70 ends in "_REPLACED" and the node's own begins with
 * "locRM_", the component's int at +0x58 is set to 0. */
void Object016b6c98::slot10()
{
    Object016b85e0 *node = static_cast<Object016b85e0 *>(unknown28);
    if (node) {
        unknown40 = node->unknown120;
        unknown50 = node->unknown140;
    }
    if (held70.get()) {
        FUN_009f5540(&held60, node);
        Held00b772a0 *held = static_cast<Held00b772a0 *>(held60.get());
        if (held && held->unknown58 && held->unknownb0) {
            const Name &replaced = static_cast<Object016b85e0 *>(held70.get())->name210;
            const size_t length = replaced.length();
            if (length >= 9 && strcmp(replaced.string() + length - 9, "_REPLACED") == 0 &&
                strncmp(node->name210.string(), "locRM_", 6) == 0)
                held->set58(0);
        }
    }
}
