/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a node taken out of its parent's children. With a parent
 * at +0x38 the node holds a reference to itself for the length of the work
 * (`lock inc dword [r12]` at 0xc57149 with no null test, the drop at
 * 0xc57198), FUN_00c56780 runs over it, the parent's flag 2 at +0x20 is
 * set, FUN_01351240 takes the node's index (+0x218) out of the parent's
 * children and, when it moved another child there, that child's index is
 * set; then the node's parent is cleared and its index made -1. The class
 * is the scene node's (the parent at +0x38, the children at +0x40, the
 * index -1 from its constructor). */

void FUN_00c55060(Object016b85e0 *node); /* derived name */
void FUN_00c56780(Object016b85e0 *node); /* derived name */

void FUN_00c57120(Object016b85e0 *self) /* derived name */
{
    Object016b85e0 *parent = self->parent;
    if (parent) {
        addReference(self);
        FUN_00c56780(self);
        parent->flags |= 2;
        int index = self->index;
        if (parent->children.removeSwap(index))
            parent->children.at(index)->index = index;
        self->parent = 0;
        self->index = -1;
        dropReference(self);
    }
}

/* derived name: the node taken out of its parent under the world's write
 * lock, held by a WorldWriteLock05938c40 (tlg_game_object01388080.h): the
 * registry's unlock at the end is a call the function returns from (`call
 * 0x14b0568; add rsp, 8; pop rbx; pop rbp; ret` at 0xc572b7), not a jump */
/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 0 rowed callers where the base calls it (round 513D: cost 185 at the
 * link, over its threshold of 175: one signature changes no row) */
void FUN_00c57220(Object016b85e0 *node) /* derived name */
{
    WorldWriteLock05938c40 lock;
    FUN_00c57120(node);
}

/* derived name: the same for the node's children, the last first (each
 * through this function, so their own children before them), then for the
 * node; the index is signed (`dec eax; js`, then `movsxd`) */
void FUN_00c572d0(Object016b85e0 *self) /* derived name */
{
    for (int i = self->children.size() - 1; i >= 0; --i)
        FUN_00c572d0(self->childAt(i));
    WorldWriteLock05938c40 lock;
    FUN_00c57120(self);
}

/* derived name: below, behind its caller as in the executable */
void FUN_00c579f0(Object016b85e0 *self, int value); /* derived name */

/* derived name: FUN_00c579f0 under the world's write lock */
/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 0 rowed callers where the base calls it (round 513D: cost 185 at the
 * link, over its threshold of 175: one signature changes no row) */
void FUN_00c57940(Object016b85e0 *self, int value) /* derived name */
{
    WorldWriteLock05938c40 lock;
    FUN_00c579f0(self, value);
}

/* derived names: a node and every node below it brought in line with its flags (FUN_00c55060): first the node, then each child
 * through this function, over a copy of the children's array made before the first of them (0xc57a2e to 0xc57ab3), as a child's
 * call may change the array itself. The copy is an array of the shared class with room for the count from the start (the lock's
 * store at 0xc57a51, then the block for the capacity read back) filled by the shared array's append (0x13a6db0). `value` is only
 * handed on (0xc57ad3): its meaning is not known */
// NONMATCHING: 285 bytes of 531 (a mini of 551 units with the append's, the destructor's and leaf_008d8960.cpp's units): up to
// 0xc57ae4 the base's blocks and operations, other registers. Left: the base holds the copy's destructor in line (0xc57ae6 to
// 0xc57bd9) where the unit's inliner refuses it (270 of 225, 290 over a member) and calls 0x134f620, as in FUN_008d8960
void FUN_00c579f0(Object016b85e0 *self, int value)
{
    FUN_00c55060(self);
    const unsigned count = self->children.size();
    Array01343a80<Ref00503fb0<Object016b9108>> children(count);
    children.append(self->children);
    for (unsigned i = 0; i < count; ++i)
        FUN_00c579f0(static_cast<Object016b85e0 *>(children.at(i).get()), value);
}
