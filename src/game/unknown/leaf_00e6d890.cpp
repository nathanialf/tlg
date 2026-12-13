/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the script C function the VM knows as
 * "EntityFindExtByName" (the name FUN_00e6e060 registers, lea at 0xe6e9f3):
 * with two arguments or more, a node (D_5939080's type) and a string, the
 * node's first component whose name is the string's is pushed (FUN_00c89360)
 * and 1 returned; else 0. The name is interned as a copy for the search and
 * dropped after it; the search runs under the node's reader lock. */
extern Type00503fb0 *D_5939080; /* derived name: the node's type */

int FUN_00e6d890(lua_State *state) /* derived name */
{
    if (argumentCount(state) < 2)
        return 0;
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || typeOf(state, 2) != 4)
        return 0;
    const char *string = FUN_00db6b20(state, state->base + 1, 0);
    if (!string || !object->isKindOf(D_5939080))
        return 0;
    Object016b85e0 *node = static_cast<Object016b85e0 *>(object);
    Name name(Name::intern(string));
    FUN_01331c10(&node->readers);
    Object016b9108 *found = 0;
    Ref00503fb0<Object016b9108> *end = node->components.begin() + node->components.size();
    for (Ref00503fb0<Object016b9108> *component = node->components.begin(); component != end;
         ++component) {
        if (component->get()->name == name) {
            found = component->get();
            break;
        }
    }
    __sync_fetch_and_sub(&node->readers.count, 1);
    name.release();
    if (!found)
        return 0;
    FUN_00c89360(state, found);
    return 1;
}
