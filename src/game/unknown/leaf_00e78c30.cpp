/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_hks.h"

extern const char D_15c054e[7]; /* derived name: the root class's name */

/* derived names: what FUN_013513b0 pushes a property's value with (as
 * leaf_00e73510.cpp's). 0x20 bytes. */
/* derived names: an array property's value pushed whole: the elements'
 * count read from the array in the object (its word at +0x8) */
void FUN_00c8a590(lua_State *state, Object016b9108 *object, const Property00e78f90 *property,
                  unsigned count);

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

/* derived names: an array property of kind 7 pushed by the pusher, under
 * the array's lock (its word at +0x14); the flag bit 10 of the property's */
void FUN_01352590(int flag, void *array, PropertyPusher013513b0 *pusher);

/* derived names: the properties of a type and of its parents
 * (leaf_00cba3b0.cpp) */
void FUN_00cba3b0(const Type00503fb0 *type, Array002e2940<const Property00e78f90 *> *properties);

/* derived name: one property of an object pushed into the table on the
 * stack's top under its name: the value through a pusher (a single value by
 * FUN_013513b0; an array by its kind: kind 7 without flag 5 through
 * FUN_01352590, kind 11 not at all, every other kind to 13 whole by
 * FUN_00c8a590), then the name, swapped below the value, and the pair set.
 * The pusher and the swapped value are this function's own (the base's frame
 * puts both above the caller's object and array: the allocas of an inlined
 * call come first). The property is read from the array at each use: it
 * is read again after the pusher's stores and after each call (0xe78dba,
 * 0xe78e09).
 * Each array kind is its own case: the base's table of 14 entries (0x155aeb8)
 * sends all twelve to one block (0xe78dfb), which is BranchFolding's tail
 * merge of equal blocks after the table was made; one shared case gives the
 * instruction selector two or three destinations, which it lowers as a bit
 * test (`bt` on 0x377f, measured round 1286B; SelectionDAGBuilder.cpp
 * buildJumpTable/isSuitableForBitTests in 3.7.1). So the source had distinct
 * statements per kind: most likely each kind's count read through its own
 * array type (Sint32 to Module, the kind names at 0x16b9f00), not written
 * yet: the element types of Vec2, Vec3, Mat4x4, Color and Module are not
 * in a header. */
static inline void pushProperty(lua_State *state, Object016b9108 *object,
                                const Array002e2940<const Property00e78f90 *> &properties,
                                unsigned i)
{
    const Property00e78f90 *const &property = properties.at(i);
    PropertyPusher013513b0 pusher(state, object, property);
    if (!property->isArray) {
        FUN_013513b0(property, object, &pusher);
    } else {
        u8 *field = reinterpret_cast<u8 *>(object) + property->offset;
        switch (property->kind) {
        case 0:
            pusher.pushWhole(field);
            break;
        case 1:
            pusher.pushWhole(field);
            break;
        case 2:
            pusher.pushWhole(field);
            break;
        case 3:
            pusher.pushWhole(field);
            break;
        case 4:
            pusher.pushWhole(field);
            break;
        case 5:
            pusher.pushWhole(field);
            break;
        case 6:
            pusher.pushWhole(field);
            break;
        case 7:
            if (property->unknown4 & 0x20)
                pusher.pushWhole(field);
            else
                FUN_01352590(property->unknown10 & 1, field, &pusher);
            break;
        case 8:
            pusher.pushWhole(field);
            break;
        case 9:
            pusher.pushWhole(field);
            break;
        case 10:
            pusher.pushWhole(field);
            break;
        case 12:
            pusher.pushWhole(field);
            break;
        case 13:
            pusher.pushWhole(field);
            break;
        }
    }
    const char *name = property->name14.string();
    if (state->top + 2 > state->last)
        FUN_00dbb2e0(&state->callInfos, state, 2);
    pushString(state, name);
    HksObject *top = state->top;
    const HksObject value = top[-1];
    top[-1] = top[-2];
    top[-2] = value;
    state->top = top;
    setTable(state);
}

/* derived name: a script C function: with an argument, an object
 * (FUN_00c8c290): its name, a table of its properties' values under their
 * names (FUN_00cba3b0's, a property with no name's string under nil) and its
 * class's name ("Object" for none). Returns 3, else 0. */
// NONMATCHING: 184/211, 860 bytes = base, in a mini with leaf_00c8c290.cpp, func_00cbb000.cpp,
// leaf_00ebf3f0.cpp, leaf_0139e0d0.cpp, leaf_00cba3b0.cpp and func_00503fb0.cpp (round 1788B).
// The helper takes the array and the index: inside it the element's address is a load of the
// block (not an argument), so the pusher's stores may write it and the element is read again
// after them (0xe78dba), while the whole-array calls take the pusher's own copy (rdx, the first
// read: pushWhole); the pusher's constructor reads the element before its four stores, as at
// 0xe78da3. Left: (1) the frame: the base has the pusher at [rbp-0x70] and the reader at
// [rbp-0x50]; with the constructor they are exchanged (without it, 191/211, the frame is the
// base's and the element is read after the first two stores); (2) the property's offset is read
// before the array test in the base (`mov esi, [rdi+0x10]` at 0xe78dc1), in the switch's block
// here; the field computed before the test reads it there but spills the block (877 bytes,
// log/e78c30_full4.txt).
int FUN_00e78c30(lua_State *state) /* derived name */
{
    if (argumentCount(state) <= 0)
        return 0;
    Object016b9108 *read = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &read);
    if (!read)
        return 0;
    pushString(state, read->name.string());
    FUN_00d91880(state, 0, 0);
    Array002e2940<const Property00e78f90 *> properties;
    FUN_00cba3b0(read->type, &properties);
    for (unsigned i = 0; i < properties.size(); ++i) {
        pushProperty(state, read, properties, i);
    }
    if (const Type00503fb0 *type = read->type)
        pushString(state, type->name.string());
    else
        pushString(state, D_15c054e);
    return 3;
}
