/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a script C function: the component of the type D_57d4a68
 * points to of the node its first argument holds (the node taken as it is,
 * not tested: the component looked up under its read lock) takes the name of
 * the object its second argument holds when that is of the type D_581b510
 * points to (or one derived from it). Returns 0. */
struct Component00467a20 : Component00503fb0 { /* derived name */
    u8 unknown34[0xa44];
    Name unknowna78; /* +0xa78 */
};

extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */
extern Type00503fb0 *D_581b510; /* derived name: the named object's type */

int FUN_00467a20(lua_State *state) /* derived name */
{
    Object016b9108 *object = nodeArgument(state);
    Component00467a20 *component = static_cast<Component00467a20 *>(
        static_cast<Object016b85e0 *>(object)->component(D_57d4a68));
    if (!component)
        return 0;
    Object016b9108 *named = 0;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c290(&second, &named);
    if (named && named->isKindOf(D_581b510))
        component->unknowna78 = named->name;
    return 0;
}
