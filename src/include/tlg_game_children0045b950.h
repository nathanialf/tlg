/* src/include/tlg_game_children0045b950.h: a scene node's children walked
 * under the world's reader lock (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_CHILDREN0045B950_H
#define TLG_GAME_CHILDREN0045B950_H

#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the walk of a node's children as FUN_0045b950,
 * FUN_0045bad0 and FUN_0045f4e0 hold it: the world's reader lock taken
 * before the count is read (once, as an int: `movsxd r13, [r12+0x48]`) and
 * given back on every way out of the loop, the way out past the last child
 * numbered apart from a return inside the body (`mov r15d, 2`, `cmp r15d,
 * 2` after the lock's release): an object of the loop's own statement whose
 * destructor gives the lock back. The children's array is read from the
 * node at each step. */
template <class Node> class ChildIterator0045b950 /* derived name */
{
  public:
    ChildIterator0045b950(const Node *node) : node(node), index(0)
    {
        D_5938c40->world->lockRead();
        count = node->children.size();
    }

    ~ChildIterator0045b950()
    {
        D_5938c40->world->unlockRead();
    }

    bool done() const
    {
        return index >= count;
    }

    void next()
    {
        ++index;
    }

    Object016b85e0 *get() const
    {
        return node->children.at(index).get();
    }

  private:
    const Node *node;
    int count;
    int index;
};

#endif
