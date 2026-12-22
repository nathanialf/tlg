/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clipposition01475660.h"

/* derived name: the applier FUN_0148a400 calls, with FUN_013f9e20's bytes */
void FUN_01489ca0(ClipOwner013f9e20 *owner, const int &mode, u64 key,
                  const ClipPosition013fa6f0 *position, float weight);

/* derived name: FUN_013fa6f0's copy over FUN_01489ca0: each clip of the list at
 * its time handed to the applier with the weight; a clip without frames is
 * handed as all zero */
void FUN_0148a400(ClipOwner013f9e20 *owner, const ClipList013fa6f0 *clips,
                  float weight) /* derived name */
{
    const int count = clips->count;
    for (int i = 0; i < count; ++i) {
        ClipPosition013fa6f0 position;
        const ClipEntry013fa6f0 &entry = clips->entries[i];
        placeClip(&position, entry.time, entry.clip);
        FUN_01489ca0(owner, 1, clipKey(clips->entries[i]), &position, weight);
    }
}
