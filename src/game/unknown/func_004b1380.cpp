/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object007b2d50.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016aa140.h"
#include "tlg_game_vector.h"

/* derived names: FUN_004b1380 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_156edcd[12];
extern const char D_156edd9[21];
extern const char D_15cb414[7];

Name D_57d79d0(D_15cb414, false);
Name D_57d79c8(D_156edcd, false);
Name D_57d79cc(D_156edd9, false);

/* the component kept at +0x80 while it is active (its int at +0x30), else
 * found again: with the node held and its bit 0 set, the node's
 * grandparent (bit 0 set too) is searched under the world's reader lock,
 * child by child, for a child of theirs named D_57d79cc; the first one
 * found gives its component of the type D_57db090 points to, or none. The
 * result is kept, and the reference read again */
Object01343880 *Object016aa140::linked()
{
    Object01343880 *held = held80.get();
    if (!held || !held->unknown30) {
        held80.clear();
        Object016b85e0 *node = held28.get();
        if (node && (node->unknown24 & 1)) {
            Object01343880 *found = 0;
            Object016b85e0 *root = node->parent->parent;
            if (root && (root->unknown24 & 1)) {
                D_5938c40->world->lockRead();
                const int count = root->children.size();
                for (int i = 0; i < count; ++i) {
                    Object016b85e0 *child = root->childAt(i);
                    if (!child)
                        continue;
                    D_5938c40->world->lockRead();
                    Object016b85e0 *named = 0;
                    for (Ref00503fb0<Object016b9108> *entry = child->children.begin(),
                                                     *end = entry + child->children.size();
                         entry != end; ++entry) {
                        Object016b85e0 *object = static_cast<Object016b85e0 *>(entry->get());
                        if (object && object->name210 == D_57d79cc) {
                            named = object;
                            break;
                        }
                    }
                    D_5938c40->world->unlockRead();
                    if (named) {
                        found = named->component(D_57db090);
                        break;
                    }
                }
                D_5938c40->world->unlockRead();
            }
            held80.set(found);
        }
    }
    return held80.get();
}
