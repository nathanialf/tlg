/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_hks_string.h"

extern Type00503fb0 *D_581b930; /* derived name: the "PathEdge" type (its registration) */

/* the names of the members of an object's set of the kind asked
 * (leaf_0050c660.cpp) */
void FUN_0050c660(Array05943280<Name> *names, Object016b9108 *object, int kind); /* derived name */

/* derived names: a script C function: for an object of the "PathEdge" type
 * (first argument) and a direction (second, a name: "Forward" 0,
 * "Backward" 1, any other -1, each name made once), the names
 * FUN_0050c660 gives for the object and the direction are pushed as an
 * array (from 1) and 1 returned; 0 without the object or with no name. */
// NONMATCHING: 123/228, 968 bytes against 969 (round 1621S; mini with leaf_0050c660.cpp,
// func_00503fb0.cpp, leaf_01344d90.cpp, leaf_01344a20.cpp, leaf_0139e0d0.cpp, leaf_00c91140.cpp).
// Registers and frame slots only: the base keeps the object in r14 from the reader's call to
// FUN_0050c660's (here it is read back from its slot, FUN_00c8c290 unwritten: its pointer is
// captured), and lays the object (-0x78) and the name (-0x80) above the array (-0xa0); here the
// array is above them. objectArgument() (the reader in an inline helper) keeps the object in a
// register but shares the first reader's slot with the second (the base gives each its own).
int FUN_0050c7c0(lua_State *state) /* derived name */
{
    Object016b9108 *argument = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &argument);
    Object016b9108 *object = argument;
    if (!object || !object->isKindOf(D_581b930))
        return 0;
    Name direction;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c91140(&second, &direction);
    static const Name D_57daa88("Forward", false);
    int kind = 0;
    if (direction.index != D_57daa88.index) {
        static const Name D_57daa98("Backward", false);
        kind = direction.index == D_57daa98.index ? 1 : -1;
    }
    Array05943280<Name> names;
    FUN_0050c660(&names, object, kind);
    const unsigned count = names.size();
    if (!count)
        return 0;
    FUN_00d91880(state, count, 0);
    for (unsigned i = 0; i < count; ++i) {
        pushInteger(state, i + 1);
        const Name &name = names.at(i);
        FUN_013aacc0(state, name.string(), name.length());
        setTable(state);
    }
    return 1;
}
