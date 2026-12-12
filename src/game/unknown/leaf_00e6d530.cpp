/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type (leaf_00e75d30.cpp) */

/* derived names: the components of a node whose type is `type` or derives
 * from it appended to an array, and with `recursive` its children's too
 * (FUN_00e6ee00, its body not written: the node's reader count taken, the
 * components at +0x58 and their count at +0x60 walked) */
void FUN_00e6ee00(Array002e2940<Object016b9108 *> *found, Object016b9108 *node,
                  const Type00503fb0 *type, bool recursive);

/* derived name: a script C function: with two arguments or more, a node
 * (D_5939080's type, read by FUN_00c8c290) and the name of a type (the
 * types' table D_5945a38), and a third that is true: a table of the node's
 * components of that type (and with the third, its children's), under 1 to
 * their count, room made for 8 of them (64 with the third). Returns 1 with
 * the table pushed, else 0. */
// NONMATCHING: 24/231 in a mini with leaf_00ebf3f0.cpp, leaf_0139e0d0.cpp and func_00503fb0.cpp,
// 849 bytes for 853 (round 1786B: the array's lock a store of its own; the aligned diff,
// scratch-archive/b1786/log/e6d530_full1.txt, now differs in registers (r12/r13 swapped from the
// entry, ebx/r15 for the zero) and five instructions: (1) below looks resolved, to be re-read).
// Before (round 1280B, 801 bytes): the blocks up to the array are the base's. Left,
// two classes over the local array: (1) the base does not know it fresh at the room's making
// (`cmp [rbp-0x64], eax; jae`, the block's null test and both reallocation arms, 0xe6d735 to
// 0xe6d788), where here capacity and block fold to 0 and only slot 4 is called; (2) the loop
// reads the block and the count once (r14, r15 as a byte count), the calls in it known not to
// reach the array, where here the block is read again in each pass. (2) is FUN_00e73d90's class
// (a callee given the array, FUN_00e6ee00 here, not written, 800 bytes, whose body would mark it
// nocapture at the link); (1) is not explained by it and is the lead: what in the base's unit
// keeps the constructor's stores from reaching the reserve's loads. Registers follow. Round 1286B
// (looked, no compile): the base's growth is the plain reserve, not the owned one: it tests the
// block for null and takes the allocator from the block's header (`movzx edx, word [rsi-0xe]`,
// slot 5 to reallocate, slot 4 to allocate), with no `cmp byte [rsi-0x10], 0xa`.
int FUN_00e6d530(lua_State *state) /* derived name */
{
    if (argumentCount(state) >= 2) {
        Object016b9108 *read = 0;
        ArgumentReader00c8c290 reader(state);
        FUN_00c8c290(&reader, &read);
        Object016b9108 *node = read;
        if (node && typeOf(state, 2) == 4) {
            const char *name = FUN_00db6b20(state, state->base + 1, 0);
            if (name && node->isKindOf(D_5939080)) {
                if (const Type00503fb0 *type = D_5945a38->type(Name(Name::intern(name)))) {
                    const bool recursive = typeOf(state, 3) == 1 && toBoolean(state, 3);
                    Array002e2940<Object016b9108 *> found;
                    found.reserve(recursive ? 64 : 8);
                    FUN_00e6ee00(&found, node, type, recursive);
                    const unsigned count = found.size();
                    FUN_00d91880(state, count, 0);
                    for (int i = 0; i < count; ++i) {
                        pushNumber(state, i + 1);
                        FUN_00c89360(state, found.begin()[i]);
                        setTable(state);
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}
