/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

void lua_pushinteger(lua_State *L, int n); /* hks_lua_pushinteger.cpp */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name);              /* derived name */

/* derived names: an object of the type D_57cb390 points to: its names at
 * +0x250, searched unless the int at +0x29c is set and bit 5 of the flags
 * at +0x288 is not */
struct Object002b0d10 : Object016b9108 /* derived name */
{
    u8 unknown24[0x22c];
    Array05943280<Name> names; /* +0x250 */
    u8 unknown268[0x20];
    u32 flags288; /* +0x288 */
    u8 unknown28c[0x10];
    int unknown29c; /* +0x29c */

    /* derived name: whether the name is one of the object's names */
    bool isIn(const Name &name) const
    {
        if (unknown29c && !(flags288 & 0x20))
            return false;
        for (unsigned i = 0; i < names.size(); i++)
            if (name == names.at(i))
                return true;
        return false;
    }
};

extern Type00503fb0 *D_57cb390; /* derived name */

/* derived names: a script C function: the object its first argument names
 * (of the type D_57cb390 points to) and a name its second argument holds;
 * pushes a table { isIn = whether the name is one of the object's } and
 * returns 1, else returns 0 */
// NONMATCHING: 458 bytes for 468, 114 of 116 instructions in order (round 2818S, in a mini; 467 bytes and 105 with
// the push in line in the unit). Left: the base makes the answer 0 once, in r15d ahead of the null test (0x2b0d72),
// and every way out returns it (0x2b0ecc), where this build makes it again for the empty name, in eax; registers
// follow. One count of results from the first test to the return gives the same code
int FUN_002b0d10(lua_State *state) /* derived name */
{
    Object016b9108 *read = 0;
    ArgumentReader00c8c290 reader(state, 0);
    FUN_00c8c290(&reader, &read);
    if (!read || !read->isKindOf(D_57cb390))
        return 0;
    Object002b0d10 *object = static_cast<Object002b0d10 *>(read);
    Name name;
    ArgumentReader00c8c290 nameReader(state, 1);
    FUN_00c91140(&nameReader, &name);
    if (!name.index)
        return 0;
    FUN_00d91880(state, 0, 0);
    FUN_013aacc0(state, "isIn", 4);
    lua_pushinteger(state, object->isIn(name));
    setTable(state);
    return 1;
}
