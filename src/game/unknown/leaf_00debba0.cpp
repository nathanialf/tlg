/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived names: an optional integer argument, the default when it is
 * absent (FUN_00dc0440), and Lua's luaL_traceback by its arguments: the
 * traceback of a thread from a level pushed (FUN_00d96830); their bodies
 * not written */
int FUN_00dc0440(lua_State *s, int argument, int def);
void FUN_00d96830(lua_State *s, lua_State *thread, int level);

/* derived name: Lua's db_errorfb, the debug library's "traceback" (its
 * entry in the table at 0x16bc960): a function as the message returned as
 * it is; else the traceback of the thread (argument 1 when it is one, then
 * removed) from the level, after the message and a newline when the
 * message is a string or a number */
// NONMATCHING: hksi_lua_remove's assertion at index 1 (the class of FUN_00ded280, FUN_00ded3d0): the
// base computes the offset as `~(count - 1)` and keeps both compares; here it folds to -count (every
// spelling of the offset tried folds the same: d772/rmv.cpp); the rest equal
int FUN_00debba0(lua_State *s) /* derived name */
{
    lua_State *thread = s;
    if (hksi_lua_type(s, 1) == 8) {
        thread = toThread(s, 1);
        hksi_lua_remove(s, 1);
    }
    const HksObject *message = s->base;
    if (message < s->top) {
        const int type = message->type & 0xf;
        if (type == 9 || type == 10) {
            setTop(s, 1);
            return 1;
        }
    }
    const int level = FUN_00dc0440(s, 2, thread == s);
    message = s->base;
    if (message < s->top) {
        const int type = message->type & 0xf;
        if (type == 3 || type == 4) {
            setTop(s, 1);
            void *newline = FUN_00db9de0(s, "\n", 1, 0x6b36abba);
            HksObject *top = s->top;
            top->type = 4;
            top->value.pointer = newline;
            s->top = top + 1;
            FUN_00d96830(s, thread, level);
            FUN_00d94bc0(s, 3);
            return 1;
        }
    }
    FUN_00d96830(s, thread, level);
    return 1;
}
