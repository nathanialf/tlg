/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_characteranimationext.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016aaa40.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the distance between two points (their x, y and z) */
static inline float distance(const Float4A &from, const Float4A &to)
{
    const float x = from.x - to.x;
    const float y = from.y - to.y;
    const float z = from.z - to.z;
    return sqrtf(x * x + y * y + z * z);
}

/* derived names: slot 22 of the vtable at 0x16aaa40 (FUN_00502410), the
 * body the overrides call first: the debug pool's layer reset, then, when
 * the node holds a CharacterAnimationExt, the name of the part it plays
 * last kept at +0x11c and its sound markers turned off while the world's
 * focus is more than 30 away from the node. The arguments are the
 * overrides' (FUN_004e6d40). */
void Object016aaa40::slot22(void *argument, Float4A *position, Float4A *rotation, float)
{
    if (Pool016aaa40 *pool = pool198.get())
        pool->resetLayer();
    Object016b85e0 *node = static_cast<Object016b85e0 *>(unknown28);
    if (CharacterAnimationExt *animation =
            static_cast<CharacterAnimationExt *>(node->component(D_57db090))) {
        if (animation->parts.size())
            unknown11c = animation->parts.at(animation->parts.size() - 1)->name;
        /* from the node the world follows (+0x2c8 of the world) */
        if (distance(node->unknown120,
                     static_cast<Object016b85e0 *>(D_5938c40->world->focus2c8.get())->unknown120) >
            30.0f)
            animation->isSoundMarkerOff = 1;
        else
            animation->isSoundMarkerOff = 0;
    }
}
