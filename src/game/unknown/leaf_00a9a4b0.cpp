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
// NONMATCHING: 4/111 in a mini with argumentreader00c8c290.cpp, func_00503fb0.cpp, leaf_0139e0d0.cpp
// and leaf_00ebf3f0.cpp (round 1743E), 397 bytes against 396. The names are the array with the lock
// word at +0x14 (tlg_game_array01343a80.h; `mov dword [rbp-0x5c], 0` at 0xa9a50c). The reader's index
// and mode reach the call as one 8-byte load split in two, as the base's (the four-argument
// constructor a call in this unit, inlined by the link). Left, in the base's order: (1) the base reads
// the count once (`mov r12d, [rbp-0x68]; test; je` at 0xa9a558) and the block once (r14, 0xa9a561),
// counts ebx with `inc; cmp r12d, ebx; jne`, and uses the SAME r12d and r14 for the names' release
// after the sets (0xa9a5a0 to 0xa9a5d5), so no set is a clobber of the array for it; this reads the
// block and the count again in each pass and again for the release. (2) the base's release has no
// test of a name for zero before the `lock xadd` (0xa9a5a0: `mov eax, [r14+rbx*4]; shl rax, 5`);
// this has `test rcx, rcx; je`. (3) the frame 8 bytes larger with r13 saved follows from (1).
// Measured (round 1743E, four minis): the same 4/111 with the list reader's bodies in the mini
// (leaf_01348360.cpp, leaf_00c91140.cpp, leaf_013bcf40.cpp, leaf_01344a20.cpp, leaf_013493e0.cpp,
// leaf_01344d90.cpp: FUN_01348360 equal there), so the reads are not kept by a body the link sees
// in those units.
int FUN_00a9a4b0(lua_State *state) /* derived name */
{
    if (D_5829dc8->size() == 0) {
        Array01343a80<Name> names;
        ArgumentReader00c8c290 reader(state, 0, 2, 0);
        FUN_01348360(&reader, state, &names, reader.index, reader.unknown14, reader.unknown18);
        for (int i = 0; i < (int)names.size(); ++i)
            D_5829dc8->set(names.at(i), i, 0, 0);
    }
    return 1;
}
