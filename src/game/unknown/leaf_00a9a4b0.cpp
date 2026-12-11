/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_slots00d0c810.h"
#include "tlg_hks.h"

/* derived names: reads the argument of a reader as a list of Names into the
 * array (25 call sites, none written; its callers never read rax): the
 * reader, the state, the array, the reader's index (compared with the
 * pseudo-indexes -10002 to -10005, then a stack slot), its word at +0x14
 * (`cmp r8d, 2`) and an index into the array; its body is a draft
 * (leaf_01348360.cpp). As FUN_013cb600 for elements (leaf_00e7c8e0.cpp) */
void FUN_01348360(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<Name> *names,
                  int index, int unknown14, int unknown18);

extern Slots00d0c810 *D_5829dc8; /* derived name: the slots the script names */

/* derived names: a script function: unless the slots at D_5829dc8 are set
 * already, the list of Names its first argument holds (read with 2 in the
 * reader's word at +0x14) set slot by slot, each at its own index, flags 0
 * and value 0; returns 1 */
// NONMATCHING: 5/110 in a mini with func_00503fb0.cpp, leaf_0139e0d0.cpp and leaf_00ebf3f0.cpp (round
// 1737E), 397 bytes against 396. The names are the array with the int at +0x14 (`mov dword [rbp-0x5c],
// 0` at 0xa9a50c). Left: the reader's index and mode as one 8-byte load split in two (`mov rcx,
// [rbp-0x40]; mov r8, rcx; shr r8, 0x20`; func_00368780.cpp's note: a nested struct returned by value
// gives the load but moves four rows; lead: GVN's load widening over a constructor inlined at the
// link); the base holds the array's block and count in r14 and r12 across the sets (the array not
// captured) and counts ebx up to the count with `inc; cmp; jne`.
int FUN_00a9a4b0(lua_State *state) /* derived name */
{
    if (D_5829dc8->size() == 0) {
        Array002e2940<Name> names;
        ArgumentReader00c8c290 reader(state, 0, 2, 0);
        FUN_01348360(&reader, state, &names, reader.index, reader.unknown14, reader.unknown18);
        for (int i = 0; i < (int)names.size(); ++i)
            D_5829dc8->set(names.at(i), i, 0, 0);
    }
    return 1;
}
