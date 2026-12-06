/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a script C function: when the object its first argument
 * holds is a node of the type D_5939080 points to (or one derived from it)
 * with a component of the type D_57d4a68 points to, pushes for each further
 * argument, read as a name, whether the component's part at +0x340 lists it
 * in either of its two arrays of names (+0x70, +0x88), and returns the count
 * pushed; else returns 0. The name is released before the answer is pushed
 * (0x46ace8), a temporary of the answer's own statement. */
struct Part0046ab20 { /* derived name */

    /* whether either array lists the name */
    bool lists(const Name &name) const /* derived name */
    {
        return names70.indexOf(name) >= 0 || names88.indexOf(name) >= 0;
    }

    u8 unknown0[0x70];
    Array05943280<Name> names70; /* +0x70 */
    Array05943280<Name> names88; /* +0x88 */
};

struct Component0046ab20 : Component00503fb0 { /* derived name */
    u8 unknown8c[0x2b4];
    Part0046ab20 *part340; /* +0x340 */
};

extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */

int FUN_0046ab20(lua_State *state) /* derived name */
{
    Object016b9108 *object = nodeArgument(state);
    if (!object)
        return 0;
    Component0046ab20 *component = static_cast<Component0046ab20 *>(
        static_cast<Object016b85e0 *>(object)->component(D_57d4a68));
    if (!component)
        return 0;
    int count = argumentCount(state);
    if (count < 2)
        return 0;
    for (int i = 2; i <= count; ++i) {
        const bool listed = component->part340->lists(nameArgument(state, i));
        pushBoolean(state, listed);
    }
    return count - 1;
}
