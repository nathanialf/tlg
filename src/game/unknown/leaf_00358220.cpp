/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a88c8.h"
#include "tlg_game_registry00cb8240.h"

extern Type00503fb0 *D_57ce900; /* derived name: the type registered as "CondorCmnPath" */

/* derived names: reads the argument of a reader as a list of Names into the
 * array (leaf_00a9a4b0.cpp); its body is a draft (leaf_01348360.cpp) */
void FUN_01348360(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<Name> *names,
                  int index, int unknown14, int unknown18);

/* derived name: a script C function: the first "CondorCmnPathTool" there is
 * takes the list of names the first argument holds: when its selected path
 * (+0x3c) names a "CondorCmnPath" and its flag 2 at +0x28 is clear, its two
 * blocks of records are made again (64 and 2 for each name), the names
 * copied to +0x78, the flag set and +0x90 cleared; no results. */
// NONMATCHING: 278/285, 1091 bytes of 1091 in a mini (round 1741E, 4 compiles: this unit with
// argumentreader00c8c290, func_00503fb0, leaf_0139e0d0, leaf_013455b0, leaf_00352640, leaf_00d66e30,
// leaf_01348360 and leaf_00ebf3f0; FUN_01344d90's unit left out: the base calls it at 0x358527 and a
// mini that holds leaf_01344d90 inlines it, 1276 bytes). Left: two registers of the names' copy
// loop (0x358538 to 0x358561): the base counts in ecx and keeps the list's block in rax, here the
// counter is eax and the block rcx; every operation and its order is the base's. Measured (round
// 1743E, one compile, reverted): the part from releaseEntries() to the store at +0x90 as a member
// of the tool defined in leaf_00352640.cpp is NOT inlined by the link (an external function stays
// a call: 815 bytes, 121/285). The names' copy is the array's assignment in line (0x358527: the
// emptying FUN_01344d90 a call, then the loop): the next lead is that assignment's own form (the
// loop's counter and the source block's read order in tlg_game_array.h's operator=), read against
// a matched caller that holds the same loop.
int FUN_00358220(lua_State *state) /* derived name */
{
    Array01343a80<Object016b9108 *> objects(2);
    if (FUN_00cb8240(Registry00cb8240::of(D_57cebe8), &objects)) {
        Array01343a80<Name> names(0x40);
        ArgumentReader00c8c290 reader(state, 0, 2, 0);
        FUN_01348360(&reader, state, &names, reader.index, reader.unknown14, 0);
        Object016b9108 *first = objects.at(0);
        Object016a88c8 *tool = first ? Object016a88c8::cast(first) : 0;
        if (findNamedOf<Object016b9108>(tool->name3c, D_57ce900) && !(tool->unknown28 & 2)) {
            tool->releaseEntries();
            tool->entries68 = new Member013455b0[names.size() * 64];
            tool->entries70 = new Member013455b0[names.size() * 2];
            tool->names78 = names;
            tool->unknown28 |= 2;
            tool->unknown90 = 0;
        }
    }
    return 0;
}
