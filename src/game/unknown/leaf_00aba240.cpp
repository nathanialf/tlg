/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_character00724ca0.h"
#include "tlg_game_charactersensorext.h"
#include "tlg_game_links00aabe40.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_query01345900.h"

extern const Type00503fb0 *D_5814678; /* derived name: CharacterSensorExt's type */

extern Name D_582ab90; /* derived name (func_00abc0a0.cpp) */

/* derived names: what a query hits, seen from here (FUN_00758bb0's): an int
 * at +0x30 that must be set for the hit to count */
struct Hit00aba240 : Object016b9108 { /* derived name */
    u8 unknown24[0xc];
    int unknown30; /* +0x30 */
};

/* derived name: whether something counted stands between a node's place moved
 * by an offset in its own frame and another node's: one query of the world's
 * scene under the scene's reader count */
static bool isBlocked(const Object016b85e0 *from, const Float4A &offset, const Object016b85e0 *to)
{
    const Float4A start =
        from->unknown120 + Vector0077bac0(FUN_01343bb0(offset, from->unknown140.xyzw));
    Object01345900 query;
    query.member10.rotation0 = start;
    query.member10.rotation10 = to->unknown120;
    query.unknown0 = 0x8000;
    query.unknown4 = 0;
    CommandQueue05938c40 *scene = D_5938c40->queue;
    scene->lockRead();
    scene->query(&query);
    scene->unlockRead();
    const float fraction = query.member10.record20.unknown10;
    if (fraction < 0.0f || fraction > 1.0f)
        return false;
    const Hit00aba240 *hit =
        static_cast<const Hit00aba240 *>(query.member10.record20.unknown78.get());
    return hit && hit->unknown30 != 0;
}

/* derived names: whether something stands between a node and an item (called
 * by FUN_00aba840 with the owner's node): 0 unless the node's sensor holds
 * the name at 0x582ab90; the way goes from the node the node's character
 * refers to, moved by its shape's translation, to the item's node */
int FUN_00aba240(Object016b85e0 *node, const Object00aabe40 *interest) /* derived name */
{
    const CharacterSensorExt *sensor;
    const Object016ac7c8 *character;
    const Object016b85e0 *place;
    if (node) {
        sensor = static_cast<const CharacterSensorExt *>(node->component(D_5814678));
        character = static_cast<const Object016ac7c8 *>(node->component(D_5814e08));
        if (character) {
            place = character->entity();
            if (sensor && place && sensor->holds(D_582ab90) &&
                isBlocked(place, character->PhysicsShape.get()->translation,
                          interest->node28.get()))
                return 1;
        }
    }
    return 0;
}
