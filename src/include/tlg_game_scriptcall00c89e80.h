/* src/include/tlg_game_scriptcall00c89e80.h: the record FUN_00c89e80 hands
 * the function it runs a script function with, the callers' arguments that
 * follow it, and the call's error report (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_SCRIPTCALL00C89E80_H
#define TLG_GAME_SCRIPTCALL00C89E80_H

#include "tlg_types.h"
#include "tlg_game_log.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: what FUN_00c89e80 hands the function it is given: the
 * state it runs on and an int FUN_00c89e80 sets to 1 before the call
 * (0xc8a52b); the callers' own arguments follow (FUN_00b75960's, FUN_00a85560's) */
struct ScriptCall00c89e80 { /* derived name */
    lua_State *state;       /* +0x0 */
    /* +0x8: the arguments already pushed over the function (FUN_00b75ac0
     * finds the function below them and calls it with one more) */
    int arguments; /* derived name */
};

/* derived name: the script function a name stands for, looked up on the
 * state, and the given function run with the call's record */
void FUN_00c89e80(lua_State *state, const Name *name, int (*function)(ScriptCall00c89e80 *),
                  ScriptCall00c89e80 *call);

/* derived names: the second argument: the time step and the two objects
 * FUN_00b75ac0 hands the script as "dt", "entity" and "ai2Ext" */
struct Sender00b75960 { /* derived name */
    u8 unknown0[0xc];
    float dt; /* +0xc */
    u8 unknown10[0xe0];
    Object016b9108 *entity; /* +0xf0 */
    Object016b9108 *ai2Ext; /* +0xf8 */
};

/* derived names: the third argument, an object of the root class: the name
 * handed to the script as "userData" (+0x2c), the names one of which the
 * event picks (+0x44) and the "execScriptArg" one (+0x54, read through a
 * copy); and the fourth, as far as the index at +0x24 of the name it picks */
struct Owner00b75960 : Object016b9108 { /* derived name */
    u8 unknown24[0x4];
    Name scriptName; /* +0x28: the script function FUN_00a85560 runs, none when empty */
    Name userData;   /* +0x2c */
    u8 unknown30[0x14];
    Name names[4];     /* +0x44; its extent not traced past the "execScriptArg" name */
    Name argumentName; /* +0x54 */

    Name scriptArgument() const /* derived name */
    {
        return argumentName;
    }
};

extern const char D_15b8a71[7]; /* "entity" */
extern const char D_15ae1d3[7]; /* "ai2Ext" */
extern const char D_15b3726[3]; /* "dt" */
extern const char D_14b310d[9]; /* "userData" */
extern const char D_15b37e6[];  /* "\nLUAERR: %s\n" */
extern const char D_15b37d4[];  /* "Lua unknown error" */

/* derived name: Lua's lua_pcall (FUN_00d95600, its body not written) */
int FUN_00d95600(lua_State *s, int nargs, int nresults, int errfunc);

/* derived name: a failed call's message taken off the stack and logged as
 * the script's ("Lua unknown error" when it reads as no string) */
inline void logScriptError(lua_State *state)
{
    const char *error = stringAtUnchecked(state, -1);
    pop(state, 1);
    FUN_00c831d0(state, D_15b37e6, error ? error : D_15b37d4);
}

/* derived names: the fourth argument: the index of the name FUN_00b75960
 * picks, the int FUN_00a85560 stores the script's result in */
struct Event00b75960 { /* derived name */
    u8 unknown0[0x24];
    int index; /* +0x24 */
};

#endif
