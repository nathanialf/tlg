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
// NONMATCHING: 159/184, 870 bytes as the base, in the reader family's mini with leaf_003e4440.cpp,
// func_003243b0.cpp and leaf_0134c2c0.cpp (the vector reader and its operation) AND
// leaf_00c8d080.cpp (the reader of a long): the whole module's measure (round 1750's census).
// With the long reader's body in the module the mode's address is known not to be kept and the
// mode is loaded once into r12 after its read and tested twice from the register, as the base
// (0x3e3735); without that unit: 89/184, two tests of memory. Left, one class, 25 instructions:
// the holder and the command swap r14 and r15 (the base: the holder in r14 from 0x3e35fb, the
// command in r15 from 0x3e363c; this build the other way round); every other instruction and
// register is the base's. Read in the mini's machine dump before allocation (round 1752E): the
// command's range is the longer of the two here (from the allocation to the reference's release)
// and the holder's ends at the append's call; no source claim for the base's order yet.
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
