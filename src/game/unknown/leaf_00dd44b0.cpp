/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* vm-core.cpp's by its assertions, in a unit of its own: hashString is
 * inlined into each of its units' one caller (tlg_hks_string.h) */
extern const char D_15b8c8e[10]; /* "s != NULL" */
extern const char D_15bd024[22]; /* "hksi_lua_pushvfstring" */
extern const char D_15b8c98[44]; /* the state parameter's message */
extern const char D_15bb8e9[20]; /* "S_STACK_NOT_FULL(s)" */
extern const char D_15bb8fd[19]; /* "API stack overflow" */

/* hksi_lua_pushvfstring (the name from its assertion messages): the text
 * formatted into a buffer of 512 characters (cut at 511), made a string of
 * the VM's table and pushed; its text returned; timed as an API call */
// NONMATCHING: 1059 bytes for 1050, single-unit (round 1375E, 3 compiles): every block the base's. Left: the
// base keeps the saved second counter in r15 and loads the stack guard's address again at the end; here the
// guard's address is held in r15 and the counter spilled (FUN_00d96630's and FUN_00dbe320's class); the
// cut at 511 is `cmp eax, 512; cmovl` in the base, `cmp eax, 511; cmovle` here (InstCombine's min/max
// canonicalisation, visitSelectInstWithICmp, applies when the compare has one use); the hash's schedule.
const char *FUN_00dd44b0(lua_State *s, const char *format, va_list arguments)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x1a01a276, D_15b8c8e, D_15bd024, D_15b8c98, HKS_VM_CORE_FILE, 1207);
        __builtin_trap();
    }
    HksApiTimer timer(s);
    if (!(s->top < s->last)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xdbb05c0f, D_15bb8e9, D_15bd024, D_15bb8fd, HKS_VM_CORE_FILE, 1211);
        __builtin_trap();
    }
    char buffer[512];
    const int count = vsnprintf(buffer, sizeof(buffer), format, arguments);
    buffer[sizeof(buffer) - 1] = 0;
    const int length = count < 512 ? count : 511;
    HksString *string =
        FUN_00dd06f0(&s->global->strings, s, 0, buffer, length, hashString(buffer, length));
    HksObject *top = s->top;
    top->type = 4;
    top->value.pointer = string;
    s->top = top + 1;
    return string->data;
}
