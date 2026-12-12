/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_property00e78f90.h"

/* derived names: an element of an array property as FUN_00e6a5a0 is asked
 * for it: its index, and whether the array holds it */
struct Element00e6a5a0 { /* derived name */
    int index;           /* +0x0 */
    int found;           /* +0x4 */
};

/* derived name: whether an object's array property holds the element
 * (FUN_00e6a5a0, its body not written: a switch on the property's kind
 * under its array flag; its callers FUN_00e67b00 and this one hand it the
 * property's kind, flags and offset apart: `mov rdi, [property]; mov rsi,
 * rdi; shr rsi, 0x20; mov edx, [property+0x10]` at 0xe68cca) */
void FUN_00e6a5a0(const Property00e78f90 *property, Object016b9108 *object,
                  Element00e6a5a0 *element);

namespace LuaBindings
{

/* LuaBindings::ArrayNewIndexM (the name FUN_00e6a190 gives the VM for it,
 * lea at 0xe6a50b): with three arguments or more, the first read as an
 * object and a property name (FUN_00c91760); when the object's type has
 * the property (FUN_00cb7e20) and the second argument is a number, the
 * element of that index (counted from 1) that the array holds
 * (FUN_00e6a5a0) is given the third argument's value (FUN_013ca090).
 * Returns 1 when the object was read, else 0. */
// NONMATCHING: 18/140 in a mini with leaf_00c91760.cpp, 581 bytes for 617 (round 1772D, 1
// compile): the blocks and their order are the base's; what differs is FUN_00e6a5a0's call and
// what follows from it. The base hands it the property's kind, flags and offset as three values
// (0xe68cca to 0xe68d00) and keeps the index in r15d across it, where this build passes the
// property's address and reads the index again: both come from the callee's body at the link, and
// FUN_00e6a5a0 (3572 bytes, the lock wait loop: D88) has no unit. The frame (0x98, the element at
// rbp-0xb8) and the registers follow.
int ArrayNewIndexM(lua_State *state)
{
    if (argumentCount(state) >= 3) {
        PropertyHandle00c91760 handle;
        ArgumentReader00c91760 reader(state);
        FUN_00c91760(&reader, &handle);
        Object016b9108 *object = handle.object;
        if (!object)
            return 0;
        Property00e78f90 property;
        if (FUN_00cb7e20(object->type, &handle.name, &property) && typeOf(state, 2) == 3) {
            Element00e6a5a0 element;
            element.index = (int)toNumber(state, 2) - 1;
            element.found = 0;
            FUN_00e6a5a0(&property, object, &element);
            if (element.found) {
                ArgumentReader00c91760 value(state, &property, 3, 0, element.index);
                FUN_013ca090(&property, object, &value, 1);
            }
        }
        return 1;
    }
    return 0;
}

} // namespace LuaBindings
