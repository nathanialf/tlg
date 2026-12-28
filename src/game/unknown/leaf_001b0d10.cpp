/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_hks.h"

extern Object05945a38 *D_5945a38;

/* derived name: the properties of a type and of its parents, appended to
 * the array (FUN_00cba3b0) */
void FUN_00cba3b0(const Type00503fb0 *type, Array002e2940<const Property00e78f90 *> *properties);

void lua_pushinteger(lua_State *L, int n); /* hks_lua_pushinteger.cpp */

/* the script C function "GetPropNameList" (FUN_001bd010 registers it): the
 * type the first argument names; when there is one, pushes a table of the
 * names of its properties, numbered from 1 (nil for a property without a
 * name string), and returns 1, else returns 0 */
int FUN_001b0d10(lua_State *state) /* derived name */
{
    Name name = nameArgument(state, 1);
    Type00503fb0 *type = D_5945a38->type(name);
    if (!type)
        return 0;
    Array002e2940<const Property00e78f90 *> properties;
    FUN_00cba3b0(type, &properties);
    FUN_00d91880(state, 0, 0);
    for (unsigned i = 0; i < properties.size(); ++i) {
        const Property00e78f90 *property = properties.at(i);
        lua_pushinteger(state, i + 1);
        pushString(state, property->name14.string());
        setTable(state);
    }
    return 1;
}
