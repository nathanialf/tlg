/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_counted004b7b20.h"
#include "tlg_game_object0046bf30.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_57d79c0; /* derived name: the found object's type */

/* derived names: the object of the type D_57d79c0 points to (or of one
 * derived from it) among the array's references whose node's grandparent
 * is the node, looked for under the array's lock; null for a null node (no
 * lock taken, 0x4b756b) and when none is: both leave through the one null
 * return (0x4b7575 and 0x4b76d9 to 0x4b76db). The array is the one
 * FUN_004b7700 appends its made objects to (0x4b78e1, FUN_004b7170);
 * FUN_00482460 asks with the node of the object at its +0xf8 first
 * (0x4824bf). */
Object0046bf30 *FUN_004b7550(Array01343a80<Ref00503fb0<Counted004b7b20>> *objects,
                             const Object016b85e0 *node)
{
    if (node) {
        objects->lock.lock();
        Object016b9108 *object;
        bool found = false;
        const int count = objects->size();
        for (int i = 0; i < count; ++i) {
            object = objects->at(i).get();
            if (!object || !object->isKindOf(D_57d79c0))
                continue;
            const Object016b85e0 *node28 = static_cast<Object0046bf30 *>(object)->node28;
            if ((node28 ? (node28->parent ? node28->parent->parent : 0) : 0) == node) {
                found = true;
                break;
            }
        }
        objects->lock.unlock();
        if (found)
            return static_cast<Object0046bf30 *>(object);
    }
    return 0;
}
