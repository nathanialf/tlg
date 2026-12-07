/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"

/* derived names: a script C function (its name not traced): when the game
 * object at 0x5938c40 lets commands be made and the first argument is an
 * object of the type D_5829020 points to (or one derived from it), makes a
 * command of the class at 0x16a8f58, reads its two vectors from the second
 * and third arguments and its value from the fourth, and appends a counted
 * reference to it to the object's commands (FUN_003e4440, which takes the
 * reference by value). Returns 0. The holder is the argument's object read
 * once, the value tested and walked: read again from the local after the
 * walk (the reader's call took its address), the reload kept the link's
 * GVN from carrying the temporary's pointer over the append (a block
 * between the walk's exit and the append), and the release read the
 * temporary again (round 1277S). */
int FUN_003e12d0(lua_State *state) /* derived name */
{
    if ((D_5938c40->unknowne8->flags6c & 8) && D_5938c40->unknown1f4 != 0) {
        Object016b9108 *object = 0;
        ArgumentReader00c8c290 reader(state);
        FUN_00c8c290(&reader, &object);
        Holder003e4440 *holder = static_cast<Holder003e4440 *>(object);
        if (holder && holder->isKindOf(D_5829020)) {
            Object016a8f58 *command = new Object016a8f58;
            ArgumentReader00c8c290 second(state, 1);
            FUN_00c8edb0(&second, &command->unknown20);
            ArgumentReader00c8c290 third(state, 2);
            FUN_00c8edb0(&third, &command->unknown30);
            long value = 0;
            ArgumentReader00c8c290 fourth(state, 3);
            FUN_00c8d080(&fourth, &value);
            command->unknown10 = (int)value;
            holder->commands.add(Ref00503fb0<Command003e4440>(command));
        }
    }
    return 0;
}
