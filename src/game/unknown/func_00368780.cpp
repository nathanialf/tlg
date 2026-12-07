/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00368780 is this file's static initializer, func_0033dd10.cpp's
 * twin up to its last object. It builds the vector constants of tlg_game_vector.h
 * into the file's own copies (config/header_statics.base.txt), then 1 name from a
 * string, registered with Name's destructor (0x1331800), then the file's own
 * table of four 0x1c-byte records, each cleared by its constructor (four 32-byte
 * zero stores over 0x70 bytes). FUN_00367eb0 writes record [n] (n below 4) from a
 * script call's result of seven words or more, FUN_00368030 reads the table. */

/* derived name: seven numbers a script call fills, cleared by the constructor */
struct Record0057cf650 { /* derived name */

    Record0057cf650() : words() {}

    float words[7]; /* +0x0 */
};

extern const char D_15ca420[7];

Name D_57cf7f0(D_15ca420, false);
Record0057cf650 D_57cf650[4];

/* derived names: reads the reader's argument as a table of numbers into the
 * array, or with mode 0 one number (the array's element `element` its
 * default); its body is not written */
void FUN_013487c0(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<float> *values,
                  int index, int mode, int element);

/* derived name: a script C function: its first argument an integer n, its
 * second a table of numbers; with n below 4 and seven numbers or more, the
 * first seven become record [n] of the table; no results.
 * NONMATCHING: single-unit 20/100, 293 bytes against 376 (round 1233E, 2 compiles): the heap index and
 * the block's release are calls here (the link inlines them, as FUN_00e7c8e0). Two classes left,
 * both FUN_00e7c8e0's and about 60 script functions' (`mov rcx, [rbp-0x48]; mov r8, rcx; shr r8,
 * 0x20` before the reader call): (1) the frame: the base puts the readers first under the canary
 * (-0x38, -0x58), then n (-0x60), then the array (-0x80); here reader, array, second reader, n.
 * (2) the second reader's index and mode reach the call as one 8-byte load split in two, the
 * third word as the constant 0: a 12-byte {index, mode, word} passed by value through an inline
 * reader (clang coerces it to i64 + i32; a plain copy of an 8-byte member is split by SROA and
 * forwarded, measured). Lead: the readers' three words as one struct member, read through the
 * engine's shared reader template. */
int FUN_00367eb0(lua_State *state) /* derived name */
{
    long slot = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8d080(&reader, &slot);
    if ((unsigned long)slot < 4) {
        Array05943280<float> values;
        ArgumentReader00c8c290 second(state, 1);
        second.unknown14 = 2;
        FUN_013487c0(&second, state, &values, second.index, second.unknown14, second.unknown18);
        if (values.size() >= 7) {
            for (int i = 0; i < 7; ++i)
                D_57cf650[slot].words[i] = values[i];
        }
    }
    return 0;
}
