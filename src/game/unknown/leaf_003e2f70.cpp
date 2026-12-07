/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"

/* derived names: the script C function "Ai2DrawEye" (its registration
 * string): as FUN_003e12d0, for a command of the class at 0x16a9108: a
 * vector from the second argument, two numbers from the third and fourth
 * (FUN_00c8d380) and the value from the fifth, read as an int with no value
 * names (FUN_00c8cb60). Returns 0. */
int FUN_003e2f70(lua_State *state) /* derived name */
{
    if ((D_5938c40->unknowne8->flags6c & 8) && D_5938c40->unknown1f4 != 0) {
        Object016b9108 *object = 0;
        ArgumentReader00c8c290 reader(state);
        FUN_00c8c290(&reader, &object);
        Holder003e4440 *holder = static_cast<Holder003e4440 *>(object);
        if (holder && holder->isKindOf(D_5829020)) {
            Object016a9108 *command = new Object016a9108;
            ArgumentReader00c8c290 second(state, 1);
            FUN_00c8edb0(&second, &command->unknown20);
            ArgumentReader00c8c290 third(state, 2);
            FUN_00c8d380(&third, &command->unknown30);
            ArgumentReader00c8c290 fourth(state, 3);
            FUN_00c8d380(&fourth, &command->unknown34);
            int value = 0;
            ArgumentReader00c8c290 fifth(state, 4);
            FUN_00c8cb60(&fifth, &value, 0);
            command->unknown10 = value;
            holder->commands.add(Ref00503fb0<Command003e4440>(command));
        }
    }
    return 0;
}
