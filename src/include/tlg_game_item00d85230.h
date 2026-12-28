/* src/include/tlg_game_item00d85230.h: the fur buffers Object016bad40
 * hands its references to (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_ITEM00D85230_H
#define TLG_GAME_ITEM00D85230_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016bac50.h"

/* the objects of the components under a node (leaf_00d85ad0.cpp) */
void FUN_00d85ad0(Object016b85e0 *node, Array05943280<Object016b9108 *> *objects,
                  bool skip); /* derived name */

/* derived name: the fur buffer of a hash among the gathered objects, null for none (two sites:
 * slot 7 of Object016bad40, 0xd852f0, and the hook of its type, 0xd85770) */
inline Object016bac50 *bufferOfHash(const Array05943280<Object016b9108 *> &objects, u32 hash)
{
    for (unsigned i = 0; i < objects.size(); ++i) {
        Object016bac50 *buffer = static_cast<Object016bac50 *>(objects.at(i));
        if (buffer->saveHash == hash)
            return buffer;
    }
    return 0;
}

#endif
