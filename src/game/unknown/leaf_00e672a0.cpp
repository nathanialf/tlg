/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_math.h"

extern Object05945a38 *D_5945a38;

/* derived name: a script C function setting an object's property back
 * (the first argument an object and a property name, FUN_00c91760): an
 * array is emptied, its block given back; a reference is kept only while
 * its object is still of the class the property names (a counted one
 * exchanged, a plain one stored); unless the property is an enumeration
 * of kind 3, its bits at +0x8 are then set in the object's flags. A
 * property with flag 0 is left alone. Returns 0 (no results). */
// NONMATCHING: 36 of 373 instructions as the base, 1482 bytes against 1551 (round 622D): the kinds of a single value are tested 0 first
// here (the two compares of the kind folded into one switch), 12 first in the base; then the registers (the guard's
// pointer in r12 here, r15 in the base) and frame 0x78 against 0x68
// Tried (672C): the kind 0 arm written before the 12 arm: 12 is tested first as in the base, but 1607 bytes (single file), the property's flags tested in another order and the rest apart: reverted.
int FUN_00e672a0(lua_State *state) /* derived name */
{
    if (argumentCount(state) > 0) {
        PropertyHandle00c91760 handle;
        ArgumentReader00c91760 reader(state);
        FUN_00c91760(&reader, &handle);
        Object016b9108 *object = handle.object;
        if (!object)
            return 0;
        Property00e78f90 property;
        if (FUN_00cb7e20(object->type, handle.name, &property) && !(property.bits.unknown4 & 1)) {
            void *field = reinterpret_cast<char *>(object) + property.offset;
            if (property.bits.isArray) {
                switch (property.kind) {
                case 0:
                case 1:
                case 4:
                case 5:
                case 6:
                case 9:
                    static_cast<Array05943280<int> *>(field)->clear();
                    break;
                case 2:
                case 3:
                    static_cast<Array05943280<s64> *>(field)->clear();
                    break;
                case 7:
                case 8:
                    static_cast<Array05943280<Float4A> *>(field)->clear();
                    break;
                case 10:
                    static_cast<Array05943280<Name> *>(field)->clear(0);
                    break;
                case 12:
                    static_cast<Array05943280<AtomicRef0045c470<Object016b9108>> *>(field)->clear();
                    break;
                }
            } else if (property.kind == 12) {
                if (property.bits.unknown17 & 1) {
                    Object016b9108 *&pointer = *static_cast<Object016b9108 **>(field);
                    Object016b9108 *value = pointer;
                    if (!value)
                        pointer = 0;
                    else if (value->isKindOf(D_5945a38->type(property.className)))
                        pointer = value;
                } else {
                    AtomicRef0045c470<Object016b9108> &reference =
                        *static_cast<AtomicRef0045c470<Object016b9108> *>(field);
                    Object016b9108 *value = reference.get();
                    if (!value)
                        reference.clear();
                    else if (value->isKindOf(D_5945a38->type(property.className)))
                        reference.set(value);
                }
            } else if (property.kind == 0 && property.enumeration &&
                       property.enumeration->kind == 3) {
                return 0;
            }
            object->flags |= (int)property.unknown8;
        }
    }
    return 0;
}
