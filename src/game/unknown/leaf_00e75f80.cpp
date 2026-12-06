/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object05945a38.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived name: a script C function: the first argument read as an object
 * (FUN_00c8c290) is given the name the second argument holds, or the empty
 * name without one (the empty string with its hash, the seed, and the mark of
 * an argument that held no string: `mov word [rbp-0x5a], 1`), through the
 * object registry (FUN_00cbc2d0); pushes whether that succeeded, false
 * without an argument or an object. One result. */
// NONMATCHING: 360 bytes against 383, the empty name's arm: the base stores the
// empty string's four fields into the argument's own HashedString slot (one
// stack slot shared with FUN_00e81bd0's output, -0x68; the name at -0x58) and
// passes the constants, its mark through `mov al, 1` into the shared `movzx
// ecx, al`; here the default is a separate constant (no stores, `mov ecx, 1`)
// and the slots are swapped. One local filled in either arm merged the two
// arms' loads behind one address instead (352 bytes, 33 equal).
int FUN_00e75f80(lua_State *state) /* derived name */
{
    int count = argumentCount(state);
    if (count >= 1) {
        Object016b9108 *read = 0;
        ArgumentReader00c8c290 reader(state);
        FUN_00c8c290(&reader, &read);
        Object016b9108 *object = read;
        if (object) {
            const HashedString empty = {"", hashString("", 0), 0, 1};
            Name name = count >= 2 ? nameArgument(state, 2) : Name(empty);
            pushBoolean(state, FUN_00cbc2d0(D_5945a38, object, name) != 0);
            return 1;
        }
    }
    pushBoolean(state, false);
    return 1;
}
