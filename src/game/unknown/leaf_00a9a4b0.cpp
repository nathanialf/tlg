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
// NONMATCHING: 4/108 in a mini with FUN_01348360's units (round 1249C), 365 bytes against 396. The
// reader made with its words (2, 0) puts their qword store before the index as the base does
// (0xa9a51f, then 0xa9a545), but the 2 is still forwarded (`mov r8d, 2`) where the base passes the
// index and the word at +0x14 from ONE 8-byte load of +0x10, split (`mov rcx, [rbp-0x40]; mov r8,
// rcx; shr r8, 0x20`), 0 in r9d. Measured (1244C): a pair getter from the flat fields is forwarded
// the same; the three words as one 12-byte member ({int[3]}) give the load and the split and put
// the reader under the canary as the base does, but break the matched FUN_00a14bf0 (17/115). Also
// the base holds the array's block and count in r14 and r12 across the sets (needs the array not
// captured), and reads the heap index (TLS) in line where the mini's object does not.
int FUN_00a9a4b0(lua_State *state) /* derived name */
{
    if (D_5829dc8->size() == 0) {
        Array05943280<Name> names;
        ArgumentReader00c8c290 reader(state, 0, 2, 0);
        FUN_01348360(&reader, state, &names, reader.index, reader.unknown14, reader.unknown18);
        for (int i = 0; i < (int)names.size(); ++i)
            D_5829dc8->set(names.at(i), i, 0, 0);
    }
    return 1;
}
