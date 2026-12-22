/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d4d28.h"
#include "tlg_game_placeframe.h"

/* derived names: slot 4 of the vtable at 0x16d4d50 (FUN_013f0930's bytes): frame `index` of the
 * six keys' sets posed in the world: the length of each key's position kept
 * at +0x80, key 1 placed under frame60, keys 2 to 5 each under the key
 * before, key 0 under key 1; then the last key's frame and the third's kept
 * at +0xa8. */
void Object016d4d50::toWorld(int index)
{
    for (int i = 0; i < 6; ++i)
        values80.at(i) = length(sets28.at(i).frames.at(index).unknown0);
    place(frames40.at(1), frame60, sets28.at(1).frames.at(index));
    for (int i = 2; i < 6; ++i)
        place(frames40.at(i), frames40.at(i - 1), sets28.at(i).frames.at(index));
    place(frames40.at(0), frames40.at(1), sets28.at(0).frames.at(index));
    keepEnds();
}
