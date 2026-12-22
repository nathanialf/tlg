/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object05945a38.h"
#include "tlg_game_object0135f9e0.h"
#include "tlg_game_object016ac3a8.h"
#include "tlg_game_object016c77b8.h"

/* derived name: the type of the holder made at +0x40 (`mov rsi,
 * [0x59459e8]` at 0x618c6d) */
extern Type00503fb0 *D_59459e8;

/* derived name: with a node, the reference at +0x40 emptied by
 * compare-and-swap and set to a new holder of the type at 0x59459e8 made
 * under the empty name; then each child of the node of the type at
 * 0x58136c8 (or one derived from it) is appended to the holder */
void FUN_00618ba0(Object016abea0 *editor)
{
    if (!editor->entity.get())
        return;
    editor->volumes.clear();
    editor->volumes.set(static_cast<Object0135f9e0 *>(D_5945a38->object(Name(), D_59459e8)));
    Object016b85e0 *node = editor->entity.get();
    for (unsigned i = 0; i < node->children.size(); ++i) {
        Object016b85e0 *child = node->children.at(i);
        if (child->isKindOf(D_58136c8))
            editor->volumes.get()->add(child);
    }
}
