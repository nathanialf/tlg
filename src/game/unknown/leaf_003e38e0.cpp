/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"

/* derived names: the script C function "Ai2DispNote" (its registration
 * string): as FUN_003e12d0, for a command of the class at 0x16a9198: a
 * vector from the second argument, a number from the third (FUN_00c8d380),
 * the value from the fourth, the word at +0xc made opaque (0x3e3afb, after
 * the value's store) and the note's name from the fifth (FUN_00c91140).
 * Returns 0. */
int FUN_003e38e0(lua_State *state) /* derived name */
{
    if ((D_5938c40->unknowne8->flags6c & 8) && D_5938c40->unknown1f4 != 0) {
        Object016b9108 *object = 0;
        ArgumentReader00c8c290 reader(state);
        FUN_00c8c290(&reader, &object);
        Holder003e4440 *holder = static_cast<Holder003e4440 *>(object);
        if (holder && holder->isKindOf(D_5829020)) {
            Object0134f580 *command = new Object0134f580;
            ArgumentReader00c8c290 second(state, 1);
            FUN_00c8edb0(&second, &command->unknown20);
            ArgumentReader00c8c290 third(state, 2);
            FUN_00c8d380(&third, &command->unknown30);
            long value = 0;
            ArgumentReader00c8c290 fourth(state, 3);
            FUN_00c8d080(&fourth, &value);
            command->unknown10 = (int)value;
            command->unknownc = 0xff000000;
            ArgumentReader00c8c290 fifth(state, 4);
            FUN_00c91140(&fifth, &command->unknown34);
            holder->commands.add(Ref00503fb0<Command003e4440>(command));
        }
    }
    return 0;
}
