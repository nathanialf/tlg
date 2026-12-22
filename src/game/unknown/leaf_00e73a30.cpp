/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_type.h"
#include "tlg_hks_string.h"
#include "tlg_game_object016b85e0.h"

/* derived name: a script function: called with one argument, the name of
 * the type of the node the argument names, when this thread may use the
 * node, as a string (nil when the type's name has no string); nil
 * otherwise. Returns one value. */
int FUN_00e73a30(lua_State *state) /* derived name */
{
    if (argumentCount(state) == 1) {
        Name name = Name(HashedString(state, 1));
        Object016b85e0 *node = static_cast<Object016b85e0 *>(D_17ac870[name.index].record18);
        if (node && ((node->flags16 & 4) || threadMayUse())) {
            pushString(state, D_17ac870[node->type->name.index].string0);
            return 1;
        }
    }
    pushNil(state);
    return 1;
}
