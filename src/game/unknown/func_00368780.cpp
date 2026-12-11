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
 * Equal in a mini with argumentreader00c8c290.cpp, func_00503fb0.cpp, leaf_0139e0d0.cpp and
 * leaf_00ebf3f0.cpp (round 1745E; single unit the reader's constructor is a call). The values are
 * the array with the lock word at +0x14 (tlg_game_array01343a80.h: the volatile store `mov dword
 * [rbp-0x6c], 0` at 0x367f3a keeps its place), an address-taken local for the strong protector.
 * The second reader's index and mode reach the call as one 8-byte load split in two (`mov rcx,
 * [rbp-0x48]; mov r8, rcx; shr r8, 0x20`): the four-argument constructor is a call in this unit
 * and inlined by the link. The size test is `!(size < 7)` over the copy with ONE exit: the branch
 * is `ult 7` to the array's end, the block's load is made available on that edge by a block of its
 * own right after the test (`mov rax, [rbp-0x80]; jmp` at 0x367f8f), so selection inverts the
 * test (`cmp 6; ja` at 0x367f89) and the short block stays first. An early `return 0` copies the
 * array's end instead and gives `cmp 7; jae`; `size >= 7` gives `cmp 6; jbe` with the copy first.
 * The record is taken by reference and its seven words are written one statement each: the
 * record's address (`imul rcx, [rbp-0x60], 0x1c; lea rdx, [rip+D_57cf650]` at 0x367f99) is
 * formed before the first word is read (`mov esi, [rax]`), so the allocator gives it rcx and rdx
 * and the word esi. A loop over the words merges the record's address into each store's own
 * address after the word's read (the word in ecx, 84/100). */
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
            Record0057cf650 &record = D_57cf650[slot];
            record.words[0] = values[0];
            record.words[1] = values[1];
            record.words[2] = values[2];
            record.words[3] = values[3];
            record.words[4] = values[4];
            record.words[5] = values[5];
            record.words[6] = values[6];
        }
    }
    return 0;
}
