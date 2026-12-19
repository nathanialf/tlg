/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: Lua's luaL_where (FUN_00dd41f0), hksi_lua_pushvfstring
 * (FUN_00dd44b0, leaf_00d96630.cpp) and luaL_traceback by its arguments
 * (FUN_00d96830); hksi_hks_error (FUN_00db3c80, vm-core.cpp) as the API
 * returns it here, 64 bits wide as luaL_error's own result: the definition
 * sets no return register, so what is returned is undefined (the base's
 * rax at 0xdbe521 is the stack guard's); an int widened would be a zero
 * (`xor eax, eax`, round 2066S) */
void FUN_00dd41f0(lua_State *s, int level);
const char *FUN_00dd44b0(lua_State *s, const char *format, va_list arguments);
void FUN_00d96830(lua_State *s, lua_State *thread, int level);
long FUN_00db3c80(lua_State *state, int code);

/* luaL_error (the name from its assertion message): the position of the
 * call, the message formatted, a newline and the traceback joined and
 * raised as the state's error (the code -100); the call timed */
long FUN_00dbe320(lua_State *s, const char *format, ...)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x1f092402, "s != NULL", "luaL_error", "Parameter 's' must be a valid state pointer",
               HKS_VM_AUX_FILE, 515);
        __builtin_trap();
    }
    HksApiTimer timer(s);
    va_list arguments;
    va_start(arguments, format);
    FUN_00dd41f0(s, 0);
    FUN_00dd44b0(s, format, arguments);
    va_end(arguments);
    void *newline = FUN_00db9de0(s, "\n", 1, 0x6b36abba);
    HksObject *top = s->top;
    top->type = 4;
    top->value.pointer = newline;
    s->top = top + 1;
    FUN_00d96830(s, s, 0);
    FUN_00d94bc0(s, 4);
    return FUN_00db3c80(s, -100);
}
