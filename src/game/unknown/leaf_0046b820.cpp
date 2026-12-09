/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

void lua_pushboolean(lua_State *L, int b); /* hks_lua_pushboolean.cpp */

extern const Type00503fb0 *D_57d49c0; /* derived name: the component's type (leaf_00236cb0.cpp) */
extern Type00503fb0 *D_57d4a68;       /* derived name: the component's type */

/* derived name: a script C function: for a node argument (of the type
 * D_5939080 points to or one derived from it), its first component of the
 * type D_57d49c0 points to (or one derived from it): when that component is
 * of that type, or else of the type D_57d4a68 points to, pushes it, its
 * name's string and whether it was the second; else three nils. Returns 3.
 * Both types are compared before either's parents are walked (`cmp rax,
 * rdx` at 0x46b927, `cmp rax, rcx` at 0x46b933, then the two walks), and
 * the answer is pushed by Lua's lua_pushboolean, a call at the unit stage
 * (hks_lua_pushboolean.cpp has why the base shows that). */
int FUN_0046b820(lua_State *state) /* derived name */
{
    if (Object016b9108 *object = nodeArgument(state)) {
        if (Object016b9108 *component =
                static_cast<Object016b85e0 *>(object)->findComponent(D_57d49c0)) {
            const Type00503fb0 *type = component->type;
            int second;
            if (type == D_57d49c0)
                second = 0;
            else if (type == D_57d4a68)
                second = 1;
            else if (derivesFrom(type, D_57d49c0))
                second = 0;
            else if (derivesFrom(type, D_57d4a68))
                second = 1;
            else
                second = -1;
            if (second >= 0) {
                FUN_00c89360(state, component);
                FUN_013aacc0(state, component->name.string(), component->name.length());
                lua_pushboolean(state, second);
                return 3;
            }
        }
    }
    pushNil(state);
    pushNil(state);
    pushNil(state);
    return 3;
}
