/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived names: an optional integer argument, the default when it is
 * absent (FUN_00dc0440); Lua's luaL_where (FUN_00dd41f0,
 * leaf_00dd41f0.cpp), luaL_traceback by its arguments (FUN_00d96830) and
 * lua_error by its use: the error at the stack's top raised with the code
 * -100 (FUN_00db3c80); their bodies not written */
int FUN_00dc0440(lua_State *s, int argument, int def);
void FUN_00dd41f0(lua_State *s, int level);
void FUN_00d96830(lua_State *s, lua_State *thread, int level);
int FUN_00db3c80(lua_State *state, int code);

/* derived name: Lua's luaB_error, the base library's "error" (its entry in
 * the table at 0x16bc780): the message at argument 1 raised; a string or a
 * number given the position of the call `level` levels up before it and
 * the traceback from there after it */
// NONMATCHING: two instructions of the insert's loop preheader in the other order (the base's `dec edx`
// before `lea rsi, [rax-0x10]`); everything else equal (104/106, 423 bytes)
int FUN_00deeac0(lua_State *s) /* derived name */
{
    const int level = FUN_00dc0440(s, 2, 1);
    setTop(s, 1);
    if (level > 0) {
        const HksObject *message = s->base;
        if (message < s->top) {
            const int type = message->type & 0xf;
            if (type == 3 || type == 4) {
                FUN_00dd41f0(s, level);
                hksi_lua_insert(s, 1);
                void *newline = FUN_00db9de0(s, "\n", 1, 0x6b36abba);
                HksObject *top = s->top;
                top->type = 4;
                top->value.pointer = newline;
                s->top = top + 1;
                FUN_00d96830(s, s, level - 1);
                FUN_00d94bc0(s, 4);
            }
        }
    }
    return FUN_00db3c80(s, -100);
}
