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
// NONMATCHING: 116/148 in a mini with leaf_00ebf3f0.cpp and leaf_0139e0d0.cpp (three compiles;
// single-unit 41/148, the block's release and the heap index are inlined at the link): the
// loop only. The base keeps the index 32-bit (`movsxd r12, r12d` at each element) and loads the
// block after the count's test (and again on the empty path), as if the array were not
// escaping: FUN_00cba3b0's body may give the link a nocapture argument; here the index is
// widened and the block cached before the test. Round 1279D: with FUN_00cba3b0 written
// (leaf_00cba3b0.cpp, a draft) in the mini, the link marks the array nocapture and the type
// readonly, and this is 116/148 at 581 bytes: the same residual, so the array's escape alone
// is not what the base's link knew.
int FUN_001b0d10(lua_State *state) /* derived name */
{
    Name name = nameArgument(state, 1);
    Type00503fb0 *type = D_5945a38->type(name);
    if (!type)
        return 0;
    Array002e2940<const Property00e78f90 *> properties;
    FUN_00cba3b0(type, &properties);
    FUN_00d91880(state, 0, 0);
    const unsigned count = properties.size();
    const Property00e78f90 *const *entries = properties.begin();
    for (int i = 0; i < count;) {
        const Property00e78f90 *property = entries[i];
        pushInteger(state, ++i);
        pushString(state, property->name14.string());
        setTable(state);
    }
    return 1;
}
