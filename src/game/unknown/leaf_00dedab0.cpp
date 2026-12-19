/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: Lua's luaB_type by its body: the name of its first
 * argument's type pushed, the shared state's interned type names standing
 * from index 27 of its names (the type tag's low four bits); one result. */
int FUN_00dedab0(lua_State *state) /* derived name */
{
    const HksObject *name = &state->global->unknown208[(state->base->type & 0xf) + 27];
    HksObject *top = state->top;
    HKS_SET_OBJECT(top, name);
    state->top = top + 1;
    return 1;
}
