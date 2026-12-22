/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* Round 582D (scratch d582): an exchange written as an inline function whose body is `lock cmpxchg` (eax out, or its own sete) gives no pushfq anywhere in the module: the flags copied are a compiler exchange's. */
#include "tlg_game_ai2volumeentity.h"

/* the count, read under the array's lock */
int Ai2VolumeEntity::FUN_002c0420()
{
    Ai2VolumeObject.lock.lock();
    int count = Ai2VolumeObject.size();
    Ai2VolumeObject.lock.unlock();
    return count;
}

/* the volume at `index`, read under the array's lock; null past the
 * count (`cmp [rsi+0x248], eax; jbe`, the index then sign-extended) */
Object016b9108 *Ai2VolumeEntity::FUN_002c0550(int index)
{
    Ai2VolumeObject.lock.lock();
    Object016b9108 *volume =
        static_cast<unsigned>(index) < Ai2VolumeObject.size() ? Ai2VolumeObject.at(index).get() : 0;
    Ai2VolumeObject.lock.unlock();
    return volume;
}
