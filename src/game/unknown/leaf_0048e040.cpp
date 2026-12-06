/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_findnode.h"

/* derived names: a list of names ended by the name at 0x57d6b70 */
extern const Name D_57d6ed8[]; /* derived name */
extern const Name D_57d6b70;   /* derived name: the list's end */

/* derived names: for each name of the list at 0x57d6ed8, the node of that
 * name in the tree under the component's node (FUN_0048fe20, under the
 * world's reader lock) gets bit 9 of its word at +0x24 cleared when `on`,
 * set otherwise (a bit that holds the node off) */
void FUN_0048e040(Component00503fb0 *component, bool on) /* derived name */
{
    for (const Name *name = D_57d6ed8; !(*name == D_57d6b70); ++name) {
        if (Object016b85e0 *found = findNode(*name, component->node)) {
            if (on)
                found->unknown24 &= ~0x200;
            else
                found->unknown24 |= 0x200;
        }
    }
}
