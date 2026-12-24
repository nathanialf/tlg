/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_game_propertypusher013513b0.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

extern const char D_15c054e[7]; /* derived name: the root class's name */

/* derived names: an array property of kind 7 pushed by the pusher, under
 * the array's lock (its word at +0x14); the flag bit 10 of the property's */
void FUN_01352590(int flag, void *array, PropertyPusher013513b0 *pusher);

/* derived names: the properties of a type and of its parents
 * (leaf_00cba3b0.cpp) */
void FUN_00cba3b0(const Type00503fb0 *type, Array002e2940<const Property00e78f90 *> *properties);

/* derived name: a script C function: with an argument, an object
 * (FUN_00c8c290): its name, a table of its properties' values under their
 * names (FUN_00cba3b0's, a property with no name's string under nil) and its
 * class's name ("Object" for none). Returns 3, else 0. */
/* The property is the array's element taken by reference: the pusher's
 * constructor reads it before its four stores (0xe78da3), and it is read
 * again after them and after each call (0xe78dba, 0xe78e09). Each array kind
 * is its own case: the base's table of 14 entries (0x155aeb8) sends all
 * twelve to one block (0xe78dfb), BranchFolding's tail merge of equal blocks
 * after the table was made; one shared case gives a bit test (`bt` on
 * 0x377f, round 1286B). The name is set with setField (tlg_hks_string.h):
 * its swapped value is an inlined call's alloca, first in the frame's
 * address-taken group; the reader and the pusher (both with their tail
 * padding as an array, having constructors) are the stack protector's
 * small-array group, in declaration order: the reader at [rbp-0x50], the
 * pusher at [rbp-0x70] (round 1790B: a pusher made in a helper came first). */
// NONMATCHING: 195/211, 860 bytes = base, in a mini with leaf_00c8c290.cpp, func_00cbb000.cpp,
// leaf_00ebf3f0.cpp, leaf_0139e0d0.cpp, leaf_00cba3b0.cpp and func_00503fb0.cpp (round 1790B).
// Left: the property's offset is read before the array test in the base (`mov esi, [rdi+0x10]` at
// 0xe78dc1), in the switch's block here; the field computed before the test reads it there but
// takes other registers and spills the block (877 bytes, round 1790B as in 1788B).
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
        const Property00e78f90 *const &property = properties.at(i);
        PropertyPusher013513b0 pusher(state, read, property);
        if (!property->bits.isArray) {
            FUN_013513b0(property, read, &pusher);
        } else {
            u8 *field = reinterpret_cast<u8 *>(read) + property->offset;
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
                if (property->bits.unknown4 & 0x20)
                    pusher.pushWhole(field);
                else
                    FUN_01352590(property->bits.unknown10 & 1, field, &pusher);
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
        setField(state, property->name14.string());
    }
    if (const Type00503fb0 *type = read->type)
        pushString(state, type->name.string());
    else
        pushString(state, D_15c054e);
    return 3;
}
