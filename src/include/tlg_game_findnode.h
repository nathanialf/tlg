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

/* the child of `node` whose name at +0x210 is `name`, null when none,
 * looked up under the world's reader lock: the name is formed before the
 * lock is taken and the children walked by address, an empty reference
 * passed over (FUN_00ac5be0: the name built at 0xac5cab, the lock at
 * 0xac5cdc, `mov r15, [rcx]; test r15, r15` at 0xac5d10; the same walk
 * written out at 0x45ccb0 and 0x43bdc0); returned as the root class the
 * children are held as, the caller casting down where it reads a node's
 * fields (the count and data at +0x48/+0x40 read through it at 0xac5d88) */
static inline Object016b9108 *findChild(const Name &name,
                                        const Object016b85e0 *node) /* derived name */
{
    D_5938c40->world->lockRead();
    Object016b9108 *found = 0;
    for (const Ref00503fb0<Object016b9108> *child = node->children.begin(),
                                           *end = child + node->children.size();
         child != end; ++child) {
        Object016b9108 *object = child->get();
        if (object && static_cast<Object016b85e0 *>(object)->name210 == name) {
            found = object;
            break;
        }
    }
    D_5938c40->world->unlockRead();
    return found;
}

/* the same child kept as the node it is: the reader count of the child found
 * is taken and given back through the register that holds the child
 * (FUN_00728510, 0x728947 and 0x7289a0; Object016aa140::linked(),
 * FUN_004b1030). As findChild() has it the count's address is one value for
 * both, and FUN_00ac5be0 is not equal with this one */
static inline Object016b85e0 *findChildNode(const Name &name,
                                            const Object016b85e0 *node) /* derived name */
{
    D_5938c40->world->lockRead();
    Object016b85e0 *found = 0;
    for (const Ref00503fb0<Object016b9108> *child = node->children.begin(),
                                           *end = child + node->children.size();
         child != end; ++child) {
        Object016b85e0 *object = static_cast<Object016b85e0 *>(child->get());
        if (object && object->name210 == name) {
            found = object;
            break;
        }
    }
    D_5938c40->world->unlockRead();
    return found;
}

#endif
