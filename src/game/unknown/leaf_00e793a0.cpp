/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object05945a38.h"
#include "tlg_game_property00e78f90.h"

/* derived name: pushes a table describing a property (leaf_00c8af90.cpp) */
void FUN_00c8af90(lua_State *state, const Property00e78f90 *property);

/* derived names: a script C function: with two arguments or more, the first
 * read as a handle (FUN_00c91760) whose name names a type (the types by
 * name of the object at 0x5945a38) and the second, a string, as the name of
 * one of that type's properties (FUN_00cb7e20); a property found is pushed
 * as a table (FUN_00c8af90) and 1 returned, else 0. The string's HashedString
 * is the block's (with nameArgument stack colouring gives it the property's
 * slot; the base keeps them apart) */
// NONMATCHING: 175/185, 804 bytes as the base (round 606D). Left: the name and the HashedString in each other's
// slots (base: the name at rbp-0x70 above the string at rbp-0x80; the build the reverse), and at the handle's
// end the empty name's `lock inc` placed before the `lea` and `mov edx, -1` the base puts above it (the other
// tree's class, as FUN_00e79280). Round 1774D (no compile): the base's slot order (the name
// above the string) is the order of a name declared first with the string a temporary of its
// initialiser; nameArgument() (tlg_game_name.h) does not give it (an inlined callee's local is
// placed before the caller's); the form that would is FUN_00e81bd0 as the string's constructor
// from (state, argument), a change of its one declaration and its 28 call sites in 24 units: not made here.
// Round 1778D (one compile, a measurement, taken back): the name initialised from a HashedString temporary
// (`Name name = Name(<temporary filled by FUN_00e81bd0(this, state, 2)>)`) gives the base's slot order
// (the name 16 bytes above the string; every slot then 8 below the base's only by the missing `push r13`).
// The score stays 5/185 single-unit: left is the other class: the base keeps the handle's name in r12d
// and the made name's index in a spill (`mov [rbp-0xac], eax` at the store, `mov ebx, [rbp-0xac]` before
// each release), one more callee-saved register and 8 more bytes of frame.
int FUN_00e793a0(lua_State *state) /* derived name */
{
    if (argumentCount(state) < 2)
        return 0;
    PropertyHandle00c91760 handle;
    ArgumentReader00c91760 reader(state);
    FUN_00c91760(&reader, &handle);
    Type00503fb0 *type = D_5945a38->type(handle.name);
    if (type && typeOf(state, 2) == 4) {
        HashedString string;
        FUN_00e81bd0(&string, state, 2);
        Name name(string);
        Property00e78f90 property;
        if (FUN_00cb7e20(type, &name, &property)) {
            FUN_00c8af90(state, &property);
            return 1;
        }
    }
    return 0;
}
