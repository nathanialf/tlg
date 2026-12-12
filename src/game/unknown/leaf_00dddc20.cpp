/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived names: the argument error (FUN_00dd3450, tlg_hks.h), Lua's
 * luaL_checklstring out of line (FUN_00dd3730, leaf_00dd3730.cpp),
 * luaL_checkinteger and luaL_checknumber by their arguments (FUN_00dbf960,
 * FUN_00dbf4d0), luaL_addvalue (FUN_00dd30b0, vm-aux.cpp) and the print
 * into a buffer (FUN_00d95b60, leaf_00dd2820.cpp) */
const char *FUN_00dd3730(lua_State *s, int argument, size_t *length);
int FUN_00dbf960(lua_State *s, int argument);
float FUN_00dbf4d0(lua_State *s, int argument);
void FUN_00dd30b0(luaL_Buffer *buffer);
int FUN_00d95b60(char *buffer, size_t size, const char *format, ...);

/* derived name: "string.format" (as func_00dc2c10.cpp registers it): the
 * format at argument 1 copied into a buffer, each directive replaced by its
 * argument's print. "%%" a percent sign; "%q" the string quoted (a quote, a
 * backslash and a newline after a backslash, a zero as "\000"); any other
 * directive is matched by the pattern in the closure's first upvalue
 * (FUN_00dc2730) and must start where the percent sign is: its text, 63
 * characters at most, is the C format of an integer (c d i o u x X), a
 * number (e E f g G) or a string (s: "%s" alone adds the value itself).
 * The errors: too few arguments, a directive the pattern does not match,
 * an unknown conversion. One result. */
// NONMATCHING: draft (rounds 1774C and 1776C, 5 compiles): 2359 bytes for 2420 in a module with
// hks_assert.cpp and leaf_00dd2820.cpp (the print's size argument is dropped at the link, as the
// base has it: no `mov esi` before 0xdde1c1). The structure is the base's (every call, every
// buffer loop, both bit tests, the frame 0xae8). Settled by the bytes in round 1776C: the scan
// tests the index of the character just read (`i - 1 < length`: the base compares the index
// before its increment, 0xdde39d, and forms index + 1 once, 0xdde394); the quoted character's
// tests are a chain of compares, not a switch (the base's are byte tests: `test bl, bl`, `movzx
// eax, bl; cmp eax, 0x22`, 0xddde2b to 0xdddf66), the zero tested first (the base tests 0x22
// before 0x5c and jumps to the default, 0xdddf4a). What is left is the register allocation, in
// the function's order: (1) the base keeps the scan's index in rbx and index + 1 in rdx, here the
// reverse (0xdde390); (2) the base holds the quoted character in ebx, so only the escape path
// saves it (0xdddf6c, with the loop's two constants, one block in front of the escape loop) and
// the default's store is its own block (0xdde010); here it is in eax, saved in both test blocks,
// and the two stores are one block (the 61 bytes); the quoted loop's index starts as `mov eax,
// 0` before the length's compare in the base (0xddddde), `xor ecx, ecx` after it here; (3) the
// base never keeps the buffer's address in a register (`lea rdi, [rbp - 0x248]` at each call,
// the end in r13); here it is in r13 and the end in r12; (4) the loop's test after the tail: the
// base's two copies use the same registers and are one again (`jmp 0xdddd47`), here they differ.
int FUN_00dddc20(lua_State *state) /* derived name */
{
    const int top = argumentCount(state);
    size_t length = 0;
    const char *format = hksi_luaL_checklstring(state, 1, &length);
    long start = 0;
    long end = 0;
    HksPattern *pattern =
        static_cast<HksPattern *>(userdataOf(indexToHksObjectFast(state, lua_upvalueindex(1))));
    luaL_Buffer b;
    hksi_luaL_buffinit(state, &b);
    int argument = 2;
    int last = 0;
    size_t i = 0;
    while (i <= length) {
        char c;
        do {
            c = format[i];
            ++i;
        } while (c != '%' && i - 1 < length);
        if (last < static_cast<int>(i - 1))
            hksi_luaL_addlstring(&b, format + last, i - last - 1);
        if (i == length + 1)
            break;
        if (format[i] == '%') {
            last = static_cast<int>(i);
            ++i;
            continue;
        }
        if (format[i] == 'q') {
            size_t l = 0;
            if (argument > top)
                FUN_00dd3450(state, argument, "more arguments expected in string.format");
            const char *string = FUN_00dd3730(state, argument, &l);
            luaL_addchar(&b, '"');
            for (size_t k = 0; k < l; ++k) {
                const char q = string[k];
                if (q == '\0') {
                    hksi_luaL_addlstring(&b, "\\", 1);
                    hksi_luaL_addlstring(&b, "000", 3);
                } else if (q == '"' || q == '\\' || q == '\n') {
                    hksi_luaL_addlstring(&b, "\\", 1);
                    luaL_addchar(&b, q);
                } else {
                    luaL_addchar(&b, q);
                }
            }
            luaL_addchar(&b, '"');
            ++i;
        } else {
            if (!FUN_00dc2730(pattern, format, i, length, &start, &end, 0) ||
                start != static_cast<long>(i)) {
                FUN_00dbe320(state, "Illegal %%%c at the end of the format", format[i]);
                return 1;
            }
            size_t n = end - i + 1;
            if (n > 63)
                n = 63;
            const char conversion = format[end - 1];
            if (argument > top)
                FUN_00dd3450(state, argument, "more arguments expected in string.format");
            char form[64];
            memcpy(form, format + i - 1, n);
            form[n] = '\0';
            switch (conversion) {
            case 'c':
            case 'd':
            case 'i':
            case 'o':
            case 'u':
            case 'x':
            case 'X': {
                const int value = FUN_00dbf960(state, argument);
                luaL_addsize(&b, FUN_00d95b60(luaL_prepbuffer(&b), sizeof b.buffer, form, value));
                break;
            }
            case 'e':
            case 'E':
            case 'f':
            case 'g':
            case 'G': {
                const float value = FUN_00dbf4d0(state, argument);
                luaL_addsize(&b, FUN_00d95b60(luaL_prepbuffer(&b), sizeof b.buffer, form, value));
                break;
            }
            case 's': {
                const char *string = FUN_00dd3730(state, argument, 0);
                if (n == 2) {
                    pushValue(state, argument);
                    FUN_00dd30b0(&b);
                } else {
                    char text[0x800];
                    hksi_luaL_addlstring(&b, text, FUN_00d95b60(text, sizeof text, form, string));
                }
                break;
            }
            default:
                FUN_00dbe320(state, "string format: unknown format\n");
                return 1;
            }
            i = end;
        }
        last = static_cast<int>(i);
        ++argument;
    }
    luaL_pushresult(&b);
    return 1;
}
