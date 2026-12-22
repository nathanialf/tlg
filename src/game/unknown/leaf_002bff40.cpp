/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_ai2volumeentity.h"

/* FUN_002bff40, the complete destructor (tlg_game_ai2volumeentity.h): the
 * reference emptied by compare-and-swap and both arrays emptied with their
 * blocks given back; the members' destructors and the base's follow */
Ai2VolumeEntity::~Ai2VolumeEntity()
{
    Ai2VolumeSensors.clear();
    Ai2VolumeObject.clear();
    Ai2PathSpaceCheckParam.clear();
}
