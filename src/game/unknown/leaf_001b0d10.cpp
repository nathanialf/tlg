/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_hks.h"

extern Object05945a38 *D_5945a38;

/* derived name: the properties of a type and of its parents, appended to
 * the array (FUN_00cba3b0) */
void FUN_00cba3b0(const Type00503fb0 *type, Array002e2940<const Property00e78f90 *> *properties);

/* the script C function "GetPropNameList" (FUN_001bd010 registers it): the
 * type the first argument names; when there is one, pushes a table of the
 * names of its properties, numbered from 1 (nil for a property without a
 * name string), and returns 1, else returns 0 */
// NONMATCHING: 146/148, 564 bytes as the base (round 2206C, in a mini with leaf_00cba3b0.cpp, whose body tells
// the link the array is not kept): the loop's preheader reads the array's block before the stack's top
// (0x1b0e08, 0x1b0e0c), the top first here; FUN_007d8ca0's residue, the one other list loop of this kind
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
        pushInteger(state, i + 1);
        pushString(state, property->name14.string());
        setTable(state);
    }
    return 1;
}
