/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"
#include "tlg_game_soundgeneratorext.h"

/* Called by FUN_00b4c160 (0xb4c467) and by itself. The name looked for is
 * read first, then the node's: the index is extended and the array loaded
 * before the node's name (the name in esi, the array in rcx, the index in
 * rax), and the compare folds the array's entry. */
Object016b85e0 *FUN_00b4c4b0(const SoundGeneratorExt *self, int index, Object016b85e0 *node)
{
    const Name &name = self->strings.at(index);
    if (node->name210 == name)
        return node;
    for (unsigned i = 0; i < node->children.size(); i++) {
        if (Object016b85e0 *found = FUN_00b4c4b0(self, index, node->childAt(i)))
            return found;
    }
    return 0;
}
