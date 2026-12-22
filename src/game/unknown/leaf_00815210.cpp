/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae630.h"
#include "tlg_game_shared.h"

void FUN_008153f0(Object016ae630 *object, Object016b9108 *held); /* derived name; not traced */

/* FUN_00815210, the first call of Object016ae630's destructor (also called by
 * FUN_001f4f10): under the mutex at +0x2a8, each object of the references at
 * +0x280 that only this array holds (its count 1) is handed to FUN_008153f0,
 * last first; +0x23c is cleared, the render objects at +0x2f0 and +0x270
 * released and forgotten, and the reference at +0x2c0 emptied */
void FUN_00815210(Object016ae630 *object)
{
    object->mutex.lock();
    for (int i = object->references280.size() - 1; i >= 0; --i) {
        Object016b9108 *held = object->references280.at(i).get();
        if (held->references == 1)
            FUN_008153f0(object, held);
    }
    object->alive = 0;
    releaseAndClear(object->shared2f0);
    object->constants240.buffer.reset();
    object->reference2c0.clear();
    object->mutex.unlock();
}
