/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2930.h"

/* derived name: reads the argument the reader names, or with an index of
 * its own, as a list of vectors into the array (the elements read through
 * FUN_00c8edb0); count 0 takes as many as the list holds. The reader's index
 * is set to -1 for each element's read and put back after it. */
void FUN_0134be00(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<Float4A> *out,
                  int index, int kind, int count);

/* derived names: the script C function "Ai2DrawPolygon" (its registration
 * string): as FUN_003e12d0, for a command of the class at 0x16a9168: the
 * points from the second argument (a reader of kind 2: `mov qword
 * [rbp-0x5c], 2` at 0x3e36ac), the mode from the third, the value from the
 * fourth and, when the mode is 1, an alpha from the fifth into the top byte
 * of the word at +0xc. Returns 0. */
// NONMATCHING: probe (with leaf_003e4440, func_00503fb0, func_00c14bc0, leaf_0139e0d0) 50/184, 870 bytes
// as the base (round 1737E: the reader made with its words (2, 0); the 8-byte load's lead is in
// func_00368780.cpp's note). (1) the second reader is made with kind 2 and 0 at +0x14 and +0x18 in one store
// (`mov qword [rbp-0x5c], 2`: both from the constructor's member list, cookbook 4857) and its index
// and kind reach FUN_0134be00 as one 8-byte load split (`mov rcx, [rbp-0x60]; mov r8, rcx; shr r8,
// 0x20`: an 8-byte {index, kind} passed by value to an inline reader method, a layout question for
// ArgumentReader00c8c290); this build stores 2 after the constructor and forwards both; (2) the mode
// is loaded once into r12 after its read and tested twice from the register across the fourth read,
// where this build tests memory twice (the local's address escaped; a helper that returns the value
// colours the readers' slots together: frame 0x88 against 0xd8); (3) the TLS heap index is a general
// dynamic call in the probe (`%fs:0` initial exec in the base).
int FUN_003e3570(lua_State *state) /* derived name */
{
    if ((D_5938c40->unknowne8->flags6c & 8) && D_5938c40->unknown1f4 != 0) {
        Object016b9108 *object = 0;
        ArgumentReader00c8c290 reader(state);
        FUN_00c8c290(&reader, &object);
        Object016b2930 *holder = static_cast<Object016b2930 *>(object);
        if (holder && holder->isKindOf(D_5829020)) {
            Object0134f4d0 *command = new Object0134f4d0;
            ArgumentReader00c8c290 second(state, 1, 2, 0);
            FUN_0134be00(&second, state, &command->points, second.index, second.unknown14,
                         second.unknown18);
            long mode = 0;
            ArgumentReader00c8c290 third(state, 2);
            FUN_00c8d080(&third, &mode);
            command->unknown30 = mode != 1;
            long value = 0;
            ArgumentReader00c8c290 fourth(state, 3);
            FUN_00c8d080(&fourth, &value);
            command->unknown10 = value;
            if (mode == 1) {
                long alpha = 0;
                ArgumentReader00c8c290 fifth(state, 4);
                FUN_00c8d080(&fifth, &alpha);
                command->unknownc = alpha << 24;
            }
            holder->commands.add(Ref00503fb0<Command003e4440>(command));
        }
    }
    return 0;
}
