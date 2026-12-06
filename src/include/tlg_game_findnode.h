/* src/include/tlg_game_findnode.h: a node of a tree found by name under the
 * world's reader lock (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_FINDNODE_H
#define TLG_GAME_FINDNODE_H

#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

/* the node of the tree under `node` (itself included) whose name at +0x210
 * is `name`, null when none (leaf_0048fe20.cpp); the caller holds the
 * world's reader lock */
Object016b85e0 *FUN_0048fe20(const Name &name, Object016b85e0 *node);

/* the node of a name in the tree under `root`, looked up under the world's
 * reader lock: the arguments are formed before the lock is taken (the root
 * read, `mov r15, [r14+0x28]` at 0x48e077; a list entry's address, `lea
 * rbx, [rax+r12*8]` at 0x454cd1) */
static inline Object016b85e0 *findNode(const Name &name, Object016b85e0 *root) /* derived name */
{
    D_5938c40->world->lockRead();
    Object016b85e0 *found = FUN_0048fe20(name, root);
    D_5938c40->world->unlockRead();
    return found;
}

#endif
