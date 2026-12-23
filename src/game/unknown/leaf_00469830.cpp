/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a script C function: reads its first argument as an object
 * through FUN_00c8c290; when it is a node of the type D_5939080 points to (or
 * one derived from it), the node's first component of the type D_57d4a68
 * points to (found under the node's read lock, component()) is handed to
 * FUN_0045bad0 and the object that gives is pushed; returns 1, else 0. */
extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */

Object016b85e0 *FUN_0045bad0(SimpleSoldierAi2Ext *soldier); /* derived name */

int FUN_00469830(lua_State *state) /* derived name */
{
    Object016b9108 *object = nodeArgument(state);
    if (!object)
        return 0;
    Object01343880 *component = static_cast<Object016b85e0 *>(object)->component(D_57d4a68);
    if (!component)
        return 0;
    FUN_00c89360(state, FUN_0045bad0(static_cast<SimpleSoldierAi2Ext *>(component)));
    return 1;
}
