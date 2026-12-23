/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d7a28.h"
#include "tlg_game_localframe.h"

/* derived names: slot 1 (FUN_013f03c0's bytes) of the vtable at 0x16d54c0: key 1's rotation made
 * frame60's turned by the rotation key 1 has in its set at unknown9c; then
 * keys 5 down to 2 taken relative to the key before, key 0 relative to key 1
 * and key 1 relative to frame60, each stored as frame `index` of the key's
 * set */
void Object016d54c0::toLocal(int index)
{
    Quaternion &rotation = frames40.at(1).unknown10;
    Quaternion product;
    FUN_013439c0(&product.xyzw, &frame60.unknown10.xyzw,
                 &sets28.at(1).frames.at(unknown9c).unknown10.xyzw);
    rotation = product;
    for (int i = 5; i > 1; --i)
        sets28.at(i).frames.at(index) = underRotation(
            offsetFrom(frames40.at(i), frames40.at(i - 1).unknown0), frames40.at(i - 1).unknown10);
    const Float4A &origin = frames40.at(1).unknown0;
    const Quaternion &parent = frames40.at(1).unknown10;
    sets28.at(0).frames.at(index) = underRotation(offsetFrom(frames40.at(0), origin), parent);
    sets28.at(1).frames.at(index) =
        underRotation(offsetFrom(frames40.at(1), frame60.unknown0), frame60.unknown10);
}
