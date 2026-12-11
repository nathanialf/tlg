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
 * NONMATCHING: 37/100, 371 bytes against 376, in a mini with func_00503fb0.cpp, leaf_0139e0d0.cpp
 * and leaf_00ebf3f0.cpp (round 1737E). The frame is the base's: the values are the array with the
 * int at +0x14 (`mov dword [rbp-0x6c], 0` at 0x367f3a), whose type has no tail padding, so the
 * strong protector places it after n as an address-taken local and not with the readers. Left:
 * (1) the second reader's index and mode reach the call as one 8-byte load split in two (`mov rcx,
 * [rbp-0x48]; mov r8, rcx; shr r8, 0x20`), the element as the constant 0. Measured: the three words
 * as a nested struct returned by value give it (78/100, 376 bytes) but lose the merged index and
 * mode store of FUN_00a14bf0 and its three siblings (rows), so the words stay flat. Lead, not
 * compiled: GVN's widening of two adjacent int loads (GVN.cpp GetLoadValueForLoad) where the
 * reader's constructor is a call in the unit and inlined at the link. (2) `cmp 6; ja` over the
 * short block where this has `cmp 7; jae`: the branch inverted at selection, its true block next in
 * the IR's order. (3) the store at +0x14 comes after the reader's first two stores: the scheduler
 * after allocation moves it (the order at selection is the base's). */
int FUN_00367eb0(lua_State *state) /* derived name */
{
    long slot = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8d080(&reader, &slot);
    if ((unsigned long)slot < 4) {
        Array002e2940<float> values;
        ArgumentReader00c8c290 second(state, 1, 2, 0);
        FUN_013487c0(&second, state, &values, second.index, second.unknown14, second.unknown18);
        if (values.size() < 7)
            return 0;
        for (int i = 0; i < 7; ++i)
            D_57cf650[slot].words[i] = values[i];
    }
    return 0;
}
