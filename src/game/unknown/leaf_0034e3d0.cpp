/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

/* derived names: a reader of a frame's argument for FUN_00c91140 (as
 * leaf_003e7260.cpp's): the argument's index from the top is its number
 * less one less the count of arguments (`neg eax` for the first, `mov ecx,
 * 1; sub ecx, eax` for the second at 0x34e50e) */
struct ArgumentReader00c8c290 { /* derived name */

    ArgumentReader00c8c290(lua_State *state_, int argument)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index =
            argument - 1 -
            (int)((unsigned long)((char *)state_->top - (char *)state_->base) / sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived names: a named point of an object: its name at +0xc, its
 * position at +0x120 (pushed as a vector, FUN_00c8aa70) */
struct Point0034e3d0 : Object016b9108 /* derived name */
{
    u8 unknown28[0xf8];
    Float4A position; /* +0x120 */
};

/* derived names: an object of the type D_57ce900 points to, with its
 * array of points at +0x258 */
struct Object0034e3d0 : Object016b9108 /* derived name */
{
    u8 unknown28[0x230];
    Array05943280<Point0034e3d0 *> points; /* +0x258 */
};

extern const Type00503fb0 *D_57ce900; /* derived name */

/* derived names: a script C function: the object its first argument names
 * (of the type D_57ce900 points to, with two points or more) and the point
 * its second argument names (the first when none does); pushes a table
 * { index = the point's index, pos = its position } and returns 1, else
 * returns 0 */
int FUN_0034e3d0(lua_State *state) /* derived name */
{
    Name name;
    ArgumentReader00c8c290 reader(state, 1);
    FUN_00c91140(&reader, &name);
    Object0034e3d0 *object = findNamed<Object0034e3d0>(name, D_57ce900);
    if (!object || object->points.size() < 2)
        return 0;
    Name pointName;
    ArgumentReader00c8c290 pointReader(state, 2);
    FUN_00c91140(&pointReader, &pointName);
    int index = 0;
    for (unsigned i = 0; i < object->points.size(); ++i)
        if (object->points.at(i)->name == pointName) {
            index = i;
            break;
        }
    Point0034e3d0 *point = object->points.at(index);
    FUN_00d91880(state, 0, 0);
    FUN_013aacc0(state, "index", 5);
    pushNumber(state, index);
    setTable(state);
    FUN_013aacc0(state, "pos", 3);
    FUN_00c8aa70(state, &point->position);
    setTable(state);
    return 1;
}
