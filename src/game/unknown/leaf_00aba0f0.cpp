/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_attachingprojectileext.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_name.h"
#include "tlg_game_names057d3430.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_playerinterest.h"

GameObjectExt *FUN_002a45c0(Object016b85e0 *node, const Name *key, int unknown2); /* derived name */

/* derived names: whether the player may use an interest (called by
 * FUN_003f4c10 and FUN_00aba840 with one whose recognition flag 1 is set):
 * true when its record's sub type is one of the six names of the static
 * list D_57d3430 (func_003f6c20.cpp), else when its node has a record
 * (FUN_002a45c0, under the player's key at +0x620) that is not passed over
 * (flag 1 of +0x5c clear, +0x30 set) and whose sub type is not in the
 * player's list at +0x628, and the node has no component of the type
 * D_5823930 points to that is attached (+0x7c). */
int FUN_00aba0f0(const Object016a96d0 *player, const Object00aabe40 *interest) /* derived name */
{
    Object016b85e0 *node = interest->node28.get();
    GameObjectExt *record = FUN_002a45c0(node, &player->name620, 1);
    bool usable = record && !(record->flags5c & 1) && record->unknown30 != 0 &&
                  !player->names628.contains(record->name58);
    bool attached = false;
    const AttachingProjectileExt *attachment = findAttachingProjectile(node, &attached);
    const bool listed = isListedName(interest->gameObjectExt.get()->name58);
    bool allowed = record && usable;
    if (attachment)
        allowed &= !attached;
    allowed |= listed;
    return allowed;
}
