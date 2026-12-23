/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016a78c8.h"
#include "tlg_game_object016aed28.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */

void FUN_00431030(SimpleSoldierAi2Ext *self); /* derived name; leaf_00431030.cpp */

/* derived names: a script C function of one argument: the node it holds
 * (null when it is not a node: not tested before the search), its first
 * component of the type D_57d4a68 points to, searched under the node's
 * reader count; with one, FUN_00431030 on it, then the node's name appended
 * with a zero word to the list at +0x98 of the world's object at +0x900,
 * under the list's lock; returns 0 (no results). */
int FUN_00466640(lua_State *state) /* derived name */
{
    if (argumentCount(state) != 1)
        return 0;
    Object016b9108 *object = objectArgument(state);
    Object016b85e0 *node =
        object && object->isKindOf(D_5939080) ? static_cast<Object016b85e0 *>(object) : 0;
    SimpleSoldierAi2Ext *component = static_cast<SimpleSoldierAi2Ext *>(node->component(D_57d4a68));
    if (!component)
        return 0;
    FUN_00431030(component);
    List0047f7e0 *list = D_57c9390->game()->object900->list98;
    list->entries.lock.lock();
    Entry0047f7e0 *entry = new (list->entries.appendOwned()) Entry0047f7e0;
    entry->name = node->name;
    entry->value4 = 0;
    list->entries.lock.unlock();
    return 0;
}
