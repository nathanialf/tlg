/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_links002e1b30.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived name: a script C function: the length of the chain of links from
 * the link its first argument names (FUN_002e1b30; the second argument
 * whether the names are collected, the third whether the lengths count
 * negative, the fourth, when given, the value the first name is chosen by),
 * pushed; with the names collected also a list of their strings, a table
 * from 1: 2 results, else 1 */
// NONMATCHING: round 1797E: the names are a locked array (the lock's store of 0 at 0x2e16d7 after the
// heap index's), 93/246 in quick_diff's module, 1098 bytes against 1104 (93/246, 1082 bytes before).
// Round 1799E, no source change, three compiles: the first divergence is the frame (0xd8 in the base,
// 0xc8 here) and the registers it comes from: the base reads the names' block once before the list
// loop (spilled to -0xf8 at 0x2e1792) and gives the destructor the loop's count (`mov r12d, [rbp -
// 0xf0]` at 0x2e180f), so in the base nothing the module sees captures the names. In a mini with
// leaf_002e1b30.cpp, leaf_01344d90.cpp, leaf_00ebf3f0.cpp, leaf_0139e0d0.cpp and leaf_00d4a7a0.cpp (a
// second caller of clear(), which a mini with one caller inlines: 1324 bytes) the block is read
// once as the base's (83/248, 1118 bytes), but the release loop still reads the count at every
// name: FUN_002e1b30 appends through names->push, an out-of-line instance not in that mini. Lead: the
// same mini with the push instance's unit (leaf_01344a20.cpp if that is the one 0x2e1b30 calls),
// then the registers (the result 1 or 2 held in r14d across the release, 0x2e181f and 0x2e188a).
// Round 755E: clear(16) over Names is a call now (tlg_game_array.h's end). Round 622D (76 of 256): the names' clear(16) was inlined here (the array a frame object, so its loads
// and stores are free to the inliner) where the base calls FUN_01344d90; its own unit (the names' release loop
// indexed, `inc ebx; cmp; jb`, as when FUN_002e1b30 is not seen at the unit stage) and the walk after the four
// values in the frame are the base's; then the registers
int FUN_002e14e0(lua_State *state)
{
    const int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    Name name;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &name);
    long collect = 0;
    long negate = 0;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8d080(&second, &collect);
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8d080(&third, &negate);
    s64 value = 0;
    if (count >= 4) {
        ArgumentReader00c8c290 fourth(state, 3);
        FUN_00c8c990(&fourth, &value);
    }
    Object016c72b8 *link = 0;
    if (Object016a79b0 *object = D_57c9390->world38->object8b8) {
        if (LinkEntry002e1b30 *entry = object->links.find(name.index))
            link = entry->value;
    }
    Array01343a80<Name> names;
    if (collect)
        names.clear(16);
    Walk002e1b30 walk;
    walk.collect = collect;
    walk.negate = negate;
    walk.value = value;
    walk.link = link;
    pushNumber(state, FUN_002e1b30(&walk, &names));
    if (!collect)
        return 1;
    FUN_00d91880(state, 0, 0);
    const unsigned size = names.size();
    for (unsigned i = 0; i < size; ++i) {
        pushInteger(state, i + 1);
        const NameTableEntry017ac870 &entry = D_17ac870[names.at(i).index];
        FUN_013aacc0(state, entry.string0, entry.length14);
        setTable(state);
    }
    return 2;
}
