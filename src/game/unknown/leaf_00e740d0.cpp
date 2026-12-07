/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_hks.h"

/* derived names: the object and the property a dotted path names
 * (FUN_00cbc910, as leaf_00e73510.cpp's) */
const void *FUN_00cbc910(const char *path, Property00e78f90 *property, Object016b9108 **found);
void FUN_00e78f90(lua_State *state, const Property00e78f90 *property); /* derived name */

/* derived name: Lua's lua_isstring: an argument holding a string or a
 * number (as leaf_00e778e0.cpp's) */
static inline bool isString(lua_State *state, int argument)
{
    const HksObject *value = state->base + (argument - 1);
    if (!(value < state->top))
        return false;
    const int type = value->type & 0xf;
    return type == 4 || type == 3;
}

/* derived names: the script C function "GetPropertyInfo" (FUN_00e77a00's
 * registration): a first argument that is a string is taken as the path of
 * a property (FUN_00cbc910, no object asked for); found, its description
 * is pushed (FUN_00e78f90). Else, with two arguments or more, the property
 * named by the second argument's string (or the first's when the second
 * holds none) of the first argument's object, looked up in the object's
 * type (FUN_00cb7e20), is pushed. Returns 1 when one was pushed, else 0. */
// NONMATCHING: 78/208 in a mini with leaf_00cb7e20.cpp (its body lets the link keep the key's
// index in a register across the lookup) and func_00503fb0.cpp, 804 bytes for 808 (round 1267B, 3
// compiles); every block is the base's. Left: the result: the base sets 1 in one block both
// lookups reach (`mov r14d, 1` at 0xe743d0) and carries the second's through ebx past the
// property's names; here each path sets its own (the found test inside the property's scope
// with one `return 0` after it gave 892 bytes); registers follow (r12/rbx/r14 roles).
int FUN_00e740d0(lua_State *state) /* derived name */
{
    const int count = argumentCount(state);
    if (count <= 0)
        return 0;
    const char *name = 0;
    if (isString(state, 1)) {
        name = FUN_00db6b20(state, state->base, 0);
        Property00e78f90 property;
        if (FUN_00cbc910(name, &property, 0)) {
            FUN_00e78f90(state, &property);
            return 1;
        }
    }
    if (count < 2)
        return 0;
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (isString(state, 2))
        name = FUN_00db6b20(state, state->base + 1, 0);
    if (!name || !object)
        return 0;
    Property00e78f90 property;
    const Type00503fb0 *type = object->type;
    int found;
    {
        const Name key(Name::intern(name));
        found = FUN_00cb7e20(type, &key, &property);
    }
    if (!found)
        return 0;
    FUN_00e78f90(state, &property);
    return 1;
}
