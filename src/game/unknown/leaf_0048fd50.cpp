/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_findnode.h"
#include "tlg_game_object00ace100.h"

extern const Name D_57d6fe8; /* derived name: the name of the node switched */

/* derived names: the node named by the Name at 0x57d6fe8 under `node`
 * (FUN_0048fe20, under the world's reader lock); when it is of the class the
 * pointer at 0x593a6c0 holds, bit 0 of its flags at +0x240 is cleared when
 * asked, set otherwise. FUN_0045ccb0 passes its mode and the node at +0x28
 * of its holder. */
void FUN_0048fd50(Object016b85e0 *node, int on) /* derived name */
{
    Object016b85e0 *found = findNode(D_57d6fe8, node);
    if (found && found->isKindOf(D_593a6c0))
        static_cast<Object00ace100 *>(found)->switchOn(on);
}
