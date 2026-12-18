/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_propertypusher013513b0.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"
#include "tlg_math.h"

/* derived names: one element of an array property pushed: a vector
 * (FUN_00c8aa70), a name as its string and length from the name table
 * (FUN_013aacc0, the string read before the length: 0x1352869, 0x135286d) */
static inline void pushElement(lua_State *state, const Float4A &vector) /* derived name */
{
    FUN_00c8aa70(state, &vector);
}

static inline void pushElement(lua_State *state, const Name &name) /* derived name */
{
    FUN_013aacc0(state, name.string(), name.length());
}

/* derived names: an array property pushed by the pusher: its element when
 * the pusher names one inside the array (the index signed, `js` then `jge`
 * against the count), else the whole value (FUN_00c8a590, the count read
 * before the test) */
template <class T>
static inline void pushElements(const Array01343a80<T> &array,
                                const PropertyPusher013513b0 &pusher) /* derived name */
{
    const int element = pusher.element;
    if (element >= 0 && element < (int)array.size())
        pushElement(pusher.state, array.at(element));
    else
        FUN_00c8a590(pusher.state, pusher.object, pusher.property, array.size());
}

/* derived names: the same under the array's lock (its word at +0x14) when
 * the flag is set (bit 0 of the property's word at +0x10,
 * leaf_00e78c30.cpp); the array is the property's field in the object */
template <class T>
static inline void pushArray(int flag, void *field,
                             const PropertyPusher013513b0 &pusher) /* derived name */
{
    Array01343a80<T> &array = *static_cast<Array01343a80<T> *>(field);
    if (flag) {
        array.lock.lock();
        pushElements(array, pusher);
        array.lock.unlock();
    } else {
        pushElements(array, pusher);
    }
}

/* derived name: an array property of kind 7 (vectors) pushed */
void FUN_01352590(int flag, void *array, PropertyPusher013513b0 *pusher) /* derived name */
{
    pushArray<Float4A>(flag, array, *pusher);
}

/* derived name: an array property of names pushed (its caller not traced) */
void FUN_01352750(int flag, void *array, PropertyPusher013513b0 *pusher) /* derived name */
{
    pushArray<Name>(flag, array, *pusher);
}
