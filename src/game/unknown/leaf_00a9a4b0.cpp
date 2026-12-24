/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016c7020.h"
#include "tlg_hks.h"

/* derived names: reads the argument of a reader as a list of Names into the
 * array (25 call sites, none written; its callers never read rax): the
 * reader, the state, the array, the reader's index (compared with the
 * pseudo-indexes -10002 to -10005, then a stack slot), its word at +0x14
 * (`cmp r8d, 2`) and an index into the array; its body is a draft
 * (leaf_01348360.cpp). As FUN_013cb600 for elements (leaf_00e7c8e0.cpp) */
void FUN_01348360(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<Name> *names,
                  int index, int unknown14, int unknown18);

extern Object016c7020 *D_5829dc8; /* derived name: the slots the script names */

/* derived names: a script function: unless the slots at D_5829dc8 are set
 * already, the list of Names its first argument holds (read with 2 in the
 * reader's word at +0x14) set slot by slot, each at its own index, flags 0
 * and value 0; returns 1 */
// NONMATCHING: 95/108, 391 bytes against 396, in a mini with the units of the reader and of the list
// (round 2400S). Left: the names' release alone (0xa9a5a0 to 0xa9a5d5). The base counts it with a
// 64-bit counter compared in 32 bits (`inc rbx; cmp ebx, r12d; jb`) and reads each name at
// [r14 + rbx*4]; here the link knows the number of names and steps a pointer (`add rbx, 4; dec r12d;
// jne`). The last loop of FUN_003cb570 (0x3cba40 to 0x3cba75) differs in the same way.
int FUN_00a9a4b0(lua_State *state) /* derived name */
{
    if (D_5829dc8->size() == 0) {
        Array01343a80<Name> names;
        ArgumentReader00c8c290 reader(state, 0, 2, 0);
        FUN_01348360(&reader, state, &names, reader.index, reader.unknown14, reader.unknown18);
        for (unsigned i = 0; i < names.size(); ++i)
            D_5829dc8->set(names.at(i), i, 0, 0);
    }
    return 1;
}
