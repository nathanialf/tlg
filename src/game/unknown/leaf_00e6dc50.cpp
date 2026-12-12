/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived name: reads the reader's argument as an object (leaf_00e6d420.cpp) */
void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object);

/* derived name: the names of a node's children of a type appended to an
 * array, with `deep` their own children's first (leaf_00e6f120.cpp) */
void FUN_00e6f120(Array05943280<Name> *names, Object016b85e0 *node, const Type00503fb0 *type,
                  int deep);

namespace LuaBindings
{

/* LuaBindings::EntityGetChildrenName (the name FUN_00e6e060 gives the VM
 * for it): the first argument is read as a node (FUN_00c8c290), the second,
 * when it is a string, names a type of the types' table D_5945a38 ("Entity"
 * otherwise), the third, when it is true, asks for the children's children
 * too. With the type found, the names of the node's children of that type
 * (FUN_00e6f120, under the world's reader lock; room made for 64 names, 256
 * with the third argument) are pushed as a table under 1 to their count.
 * Returns 1 with the table, 0 when the type is not registered. */
// NONMATCHING: 92/273 in a mini with leaf_00e6f120.cpp, leaf_01344a20.cpp and leaf_0139e0d0.cpp,
// 969 bytes for 1033 (rounds 1772D and 1774D, 4 compiles): the first 89 instructions are the base's (the
// reader, the type's name and lookup, the name's release). Left: (1) the room's making: the base
// compares the fresh array's capacity in memory (`cmp [rbp-0x64], eax; jae` at 0xe6de0e) and
// keeps both arms of the growth (the block's null test, slot 5 through the block's header at
// 0xe6de2c, slot 4 at 0xe6de49), where here capacity and block fold to 0 and only slot 4 is
// called: FUN_00e6d530's class (1), not explained; (2) the loop is the base's
// in shape since round 1774D (a walk from begin() to end() with the table's index counted beside
// it: the bytes counted down in r12, the index in r13, the frame's two spills), but the base
// converts the index (`lea ecx, [r13 + 1]; vcvtsi2ss` at 0xe6df0e) BEFORE the name's count is
// raised (`lock inc` at 0xe6df1e) and holds the names' table in rdi, where here the conversion
// follows the `lock inc` and the table is in rdx: lead: the number is evaluated before the
// name's copy is made (an argument order: the key and the name handed to one call); (3) the
// third argument's answer is made in r13d on each path (`mov r13d, 0` three times) where here it
// is made in ecx and widened after the array's clearing. Excluded by bytes: Array05943280<Name>
// (no `mov dword [rbp-0x5c], 0`, the frame 0x58), a bool for the third argument (`test r15b`),
// the mini without leaf_01344a20.cpp (the block read again in each pass).
int EntityGetChildrenName(lua_State *state)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    const char *typeName = "Entity";
    if (typeOf(state, 2) == 4)
        typeName = FUN_00db6b20(state, state->base + 1, 0);
    const Type00503fb0 *type = D_5945a38->type(Name(Name::intern(typeName)));
    if (!type)
        return 0;
    Object016b85e0 *const node = static_cast<Object016b85e0 *>(object);
    const int deep = typeOf(state, 3) == 1 && toBoolean(state, 3);
    Array002e2940<Name> names;
    names.reserve(deep ? 256 : 64);
    D_5938c40->world->lockRead();
    FUN_00e6f120(&names, node, type, deep);
    D_5938c40->world->unlockRead();
    const unsigned count = names.size();
    FUN_00d91880(state, count, 0);
    int index = 1;
    for (const Name *it = names.begin(), *const last = names.end(); it != last; ++it) {
        const Name name(*it);
        pushNumber(state, index);
        FUN_013aacc0(state, name.string(), name.length());
        setTable(state);
        ++index;
    }
    return 1;
}

} // namespace LuaBindings
