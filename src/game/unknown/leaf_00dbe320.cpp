/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: Lua's luaL_where (FUN_00dd41f0), hksi_lua_pushvfstring
 * (FUN_00dd44b0, leaf_00d96630.cpp), luaL_traceback by its arguments
 * (FUN_00d96830) and lua_error by its use (FUN_00db3c80) as
 * leaf_00deeac0.cpp declares them; their bodies not written */
void FUN_00dd41f0(lua_State *s, int level);
const char *FUN_00dd44b0(lua_State *s, const char *format, va_list arguments);
void FUN_00d96830(lua_State *s, lua_State *thread, int level);
int FUN_00db3c80(lua_State *state, int code);

/* luaL_error (the name from its assertion message): the position of the
 * call, the message formatted, a newline and the traceback joined and
 * raised as the state's error (the code -100); the call timed */
// NONMATCHING: 623 bytes for 611 single-unit (round 1332E, 1 compile): every instruction the base's but
// the result: here lua_error's int is kept across the timer's end (`mov ecx, eax`, `movsxd rax, ecx`) and
// the guard's address held in r13; the base returns nothing defined (FUN_00db3c80's own result is the
// timer's rdtsc leftovers, so the link's IPSCCP sees an undefined return). Waits on FUN_00db3c80's body in
// a mini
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
