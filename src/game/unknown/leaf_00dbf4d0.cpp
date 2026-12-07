/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* luaL_checknumber (the name from its assertion message) as a function of
 * its own (called by leaf_00dbf3f0.cpp's math functions): the argument's
 * number through any pseudo-index (Lua's lua_tonumber, 0 when the index
 * reaches nothing); when it is 0 and the argument holds no number (Lua's
 * lua_isnumber, the value handed over with no nil test), the argument
 * error "number expected" */
float FUN_00dbf4d0(lua_State *s, int argument)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x1a10f4a2, "s != NULL", "luaL_checknumber",
               "Parameter 's' must be a valid state pointer", HKS_VM_AUX_FILE, 343);
        __builtin_trap();
    }
    HksObject *value;
    const float number = indexToHksObjectSafe(s, argument, &value) ? 0 : FUN_00db6f40(s, value);
    if (number == 0 && (indexToHksObjectSafe(s, argument, &value) || !FUN_00db70c0(s, value)))
        FUN_00dd38c0(s, argument, "number");
    return number;
}
