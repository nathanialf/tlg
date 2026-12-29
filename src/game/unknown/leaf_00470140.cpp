/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_simplesoldierai2ext.h"

extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */
extern const Name D_57d5630;    /* derived name */

/* derived names: a script C function: pushes whether the component of the
 * object its first argument holds has its last ended slot of index 14
 * ended, or else has the name D_57d5630 at its part at +0x340 and a record
 * of kind 3 or 4 at its part at +0x370; false without a component. Returns
 * 1. */
int FUN_00470140(lua_State *state) /* derived name */
{
    bool result = false;
    Object016b9108 *object = nodeArgument(state);
    SimpleSoldierAi2Ext *component =
        object ? static_cast<SimpleSoldierAi2Ext *>(
                     static_cast<Object016b85e0 *>(object)->component(D_57d4a68))
               : 0;
    if (component) {
        if (component->list->hasEnded(14))
            result = true;
        else if (component->motion340->name24 == D_57d5630) {
            const State00abf750 *mode = component->modes->mode;
            result = mode && (unsigned)(mode->kind - 3) < 2;
        }
    }
    pushBoolean(state, result);
    return 1;
}
