/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_ai2volumeentity.h"

/* FUN_002c0750 (tlg_game_ai2volumeentity.h) */
void Ai2VolumeEntity::FUN_002c0750(Object016b9108 *volume)
{
    Ai2VolumeObject.lock.lock();
    for (unsigned i = 0; i < Ai2VolumeObject.size(); ++i) {
        if (Ai2VolumeObject.at(i).get() == volume) {
            Ai2VolumeObject.removeAt(i);
            break;
        }
    }
    Ai2VolumeObject.lock.unlock();
}
