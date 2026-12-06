/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a list of names ended by the name at 0x57d6b70 */
extern const Name D_57d6ed8[]; /* derived name */
extern const Name D_57d6b70;   /* derived name: the list's end */

Object016b85e0 *FUN_0048fe20(const Name &name, Object016b85e0 *node);

/* the node of a name in the tree under `root`, looked up under the world's
 * reader lock (the root read before the lock is taken: `mov r15, [r14+0x28]`
 * at 0x48e077) */
static inline Object016b85e0 *findNode(const Name &name, Object016b85e0 *root) /* derived name */
{
    D_5938c40->world->lockRead();
    Object016b85e0 *found = FUN_0048fe20(name, root);
    D_5938c40->world->unlockRead();
    return found;
}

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
