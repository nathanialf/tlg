/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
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
 * NONMATCHING: 84/100, 376 bytes as the base, in a mini with argumentreader00c8c290.cpp,
 * func_00503fb0.cpp, leaf_0139e0d0.cpp and leaf_00ebf3f0.cpp (round 1743E). The values are the
 * array with the lock word at +0x14 (tlg_game_array01343a80.h: the volatile store `mov dword
 * [rbp-0x6c], 0` at 0x367f3a keeps its place), an address-taken local for the strong protector.
 * The second reader's index and mode reach the call as one 8-byte load split in two (`mov rcx,
 * [rbp-0x48]; mov r8, rcx; shr r8, 0x20`): the four-argument constructor is a call in this unit
 * and inlined by the link. The size test is `!(size < 7)` over the copy with ONE exit: the branch
 * is `ult 7` to the array's end, the block's load is made available on that edge by a block of its
 * own right after the test (`mov rax, [rbp-0x80]; jmp` at 0x367f8f), so selection inverts the
 * test (`cmp 6; ja` at 0x367f89) and the short block stays first. An early `return 0` copies the
 * array's end instead and gives `cmp 7; jae`; `size >= 7` gives `cmp 6; jbe` with the copy first.
 * Left: the copy's three registers only (0x367f99 to 0x367fd0): the base has the record's offset
 * in rcx, the table in rdx and the word in esi, this has rdx, rsi and ecx. Lead (round 1743E,
 * from FUN_00a90880: the allocator gives the registers in instruction order): the base forms the
 * record's address (the slot's load times 0x1c, the table) AFTER the values' block is read and
 * BEFORE the first word is read; here word 0 is read first (the assignment's right side), so it
 * takes rcx. Not compiled (the function's four were spent): the record taken by reference inside
 * the test, after the block's read. */
int FUN_00367eb0(lua_State *state) /* derived name */
{
    long slot = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8d080(&reader, &slot);
    if ((unsigned long)slot < 4) {
        Array01343a80<float> values;
        ArgumentReader00c8c290 second(state, 1, 2, 0);
        FUN_013487c0(&second, state, &values, second.index, second.unknown14, second.unknown18);
        if (!(values.size() < 7)) {
            for (int i = 0; i < 7; ++i)
                D_57cf650[slot].words[i] = values[i];
        }
    }
    return 0;
}
