/* src/include/tlg_game_propertypusher013513b0.h: what the script functions
 * push an object's property with (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_PROPERTYPUSHER013513B0_H
#define TLG_GAME_PROPERTYPUSHER013513B0_H

#include "tlg_game_property00e78f90.h"
#include "tlg_hks.h"
#include "tlg_types.h"

/* derived names: an array property's value pushed whole: the elements'
 * count read from the array in the object (its word at +0x8) */
void FUN_00c8a590(lua_State *state, Object016b9108 *object, const Property00e78f90 *property,
                  unsigned count);

/* derived names: what FUN_013513b0 pushes a property's value with: the
 * state, the object, the property and an element (-1 for the whole value).
 * 0x20 bytes (leaf_00e73510.cpp, leaf_00e771a0.cpp, leaf_00e78c30.cpp). */
struct PropertyPusher013513b0 { /* derived name */

    PropertyPusher013513b0(lua_State *state_, Object016b9108 *object_,
                           const Property00e78f90 *property_)
        : state(state_), object(object_), property(property_), element(-1)
    {
    }

    lua_State *state;                 /* +0x0 */
    Object016b9108 *object;           /* +0x8 */
    const Property00e78f90 *property; /* +0x10 */
    int element;                      /* +0x18 */

    /* derived name: the value of an array property pushed whole by
     * FUN_00c8a590, the count the array's word at +0x8 */
    void pushWhole(const u8 *field) const
    {
        FUN_00c8a590(state, object, property, *reinterpret_cast<const unsigned *>(field + 8));
    }
};

void FUN_013513b0(const Property00e78f90 *property, Object016b9108 *object,
                  PropertyPusher013513b0 *pusher); /* derived name */

#endif
