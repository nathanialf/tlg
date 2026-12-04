/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_hks.h"

/* derived names: the object at +0x20 of the record at +0x58 of the object
 * at 0x57c9390, its name at +0xc set by "PhysicsSetSplashEffect" */
struct Splash057c9390_58_20 { /* derived name */

    void setEffect(Name name) /* derived name */
    {
        effect = name;
    }

    u8 unknown0[0xc];
    Name effect; /* +0xc, derived name */
};

struct Member057c9390_58 { /* derived name */
    u8 unknown0[0x20];
    Splash057c9390_58_20 *unknown20; /* +0x20 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x58];
    Member057c9390_58 *unknown58; /* +0x58 */
};

extern Object057c9390 *D_57c9390;

/* derived name: Lua's lua_isstring: whether an argument is a string or a
 * number (tags 4 and 3), false past the frame's top */
static inline bool isString(lua_State *state, int argument)
{
    const HksObject *value = state->base + (argument - 1);
    if (!(value < state->top))
        return false;
    const int type = value->type & 0xf;
    return type == 3 || type == 4;
}

/* derived names: the script C function "PhysicsSetSplashEffect" (its
 * description "set splash effect"; FUN_001bd010 registers it through
 * FUN_00c87e30, lea at 0x1d30eb): with one argument, a string, the name it
 * holds becomes the splash effect's; returns 0. */
// NONMATCHING: register assignment only: the base keeps the name's index in r12 and the splash
// object in rbx (four saved registers), the build the index in r13, the object in r12 and the
// release's -1 in rbx (five); the code is otherwise the base's
int FUN_00a15b00(lua_State *state) /* derived name */
{
    if (argumentCount(state) == 1 && isString(state, 1)) {
        Name name = nameArgument(state, 1);
        D_57c9390->unknown58->unknown20->setEffect(name);
    }
    return 0;
}
