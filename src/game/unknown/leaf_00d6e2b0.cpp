/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object00d30550.h"

/* derived names: the global arrays of references at 0x5989e88 and
 * 0x5989ea0 with their spin locks at +0x14 (0x5989e9c, 0x5989eb4;
 * leaf_00d6e7b0.cpp, func_00d701d0.cpp) */
extern Array01343a80<AtomicRef0045c470<Object016b9108>> D_5989e88;
extern Array01343a80<AtomicRef0045c470<Object016b9108>> D_5989ea0;

/* derived name: the array's unordered removal, out of line (leaf_00d703b0.cpp) */
void FUN_00d703b0(Array05943280<AtomicRef0045c470<Object016b9108>> *array, int index);

/* derived names: FUN_00d6e030 is FUN_00d6e2b0 over the array at 0x5989e88
 * (FUN_00b997d0 calls it, 0xb99bdb; its lock at 0x5989e9c, 0xd6e057): the
 * same bytes but for the array's address */
void FUN_00d6e030(Array01343a80<Object016ba268 *> *objects) /* derived name */
{
    D_5989e88.lock.lock();
    objects->reserve(D_5989e88.size());
    for (int i = 0; i < int(D_5989e88.size()); ++i) {
        Object016b9108 *object = D_5989e88.at(i).get();
        if (object->references == 1 && (object->flags16 & 2)) {
            FUN_00d703b0(&D_5989e88, i);
            --i;
        } else {
            objects->push(static_cast<Object016ba268 *>(object));
        }
    }
    D_5989e88.lock.unlock();
}

/* derived names: the objects of the array copied into `objects` under its
 * lock (FUN_00e941d0 calls it, 0xe942a6): room made for all of them first
 * (`cmp [r14+0xc], eax; jae`, 0xd6e396), then FUN_00d6e7b0's walk, every
 * object the array holds the last reference to and whose flag 2 at +0x16 is
 * set taken out of it, the others appended */
void FUN_00d6e2b0(Array01343a80<Object016ba268 *> *objects) /* derived name */
{
    D_5989ea0.lock.lock();
    objects->reserve(D_5989ea0.size());
    for (int i = 0; i < int(D_5989ea0.size()); ++i) {
        Object016b9108 *object = D_5989ea0.at(i).get();
        if (object->references == 1 && (object->flags16 & 2)) {
            FUN_00d703b0(&D_5989ea0, i);
            --i;
        } else {
            objects->push(static_cast<Object016ba268 *>(object));
        }
    }
    D_5989ea0.lock.unlock();
}

/* derived name: FUN_00d6e530, called by FUN_00e944f0 (0xe94662), is the
 * function above again: the same bytes over the same array (its lock at
 * 0x5989eb4, 0xd6e557), a function of its own in the base */
void FUN_00d6e530(Array01343a80<Object016ba268 *> *objects) /* derived name */
{
    D_5989ea0.lock.lock();
    objects->reserve(D_5989ea0.size());
    for (int i = 0; i < int(D_5989ea0.size()); ++i) {
        Object016b9108 *object = D_5989ea0.at(i).get();
        if (object->references == 1 && (object->flags16 & 2)) {
            FUN_00d703b0(&D_5989ea0, i);
            --i;
        } else {
            objects->push(static_cast<Object016ba268 *>(object));
        }
    }
    D_5989ea0.lock.unlock();
}
