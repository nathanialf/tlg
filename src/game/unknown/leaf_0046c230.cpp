/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a script C function: called with one boolean argument it
 * sets the flag at +0x175 of the mission (the object at +0x900 of the
 * game's member at +0x38) to the argument's negation and returns 1 with
 * nothing pushed; else, when the object its first argument holds is a node
 * of the type D_5939080 points to (or one derived from it) with a
 * component of the type D_57d4a68 points to, sets that component's flag at
 * +0x494 to the second argument's truth and pushes true, else false.
 * Returns 1. */
struct Mission0046c230 { /* derived name */
    u8 unknown0[0x175];
    bool unknown175; /* +0x175 */
};

struct Member0046c230 { /* derived name */
    u8 unknown0[0x900];
    Mission0046c230 *unknown900; /* +0x900 */
};

struct Game0046c230 { /* derived name */
    u8 unknown0[0x38];
    Member0046c230 *unknown38; /* +0x38 */
};

struct Component0046c230 : Component00503fb0 { /* derived name */
    u8 unknown8c[0x408];
    bool unknown494; /* +0x494 */
};

extern Game0046c230 *D_57c9390; /* derived name */
extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */

int FUN_0046c230(lua_State *state) /* derived name */
{
    const HksObject *first = state->base;
    if (argumentCount(state) == 1 && first < state->top && (first->type & 0xf) == 1) {
        D_57c9390->unknown38->unknown900->unknown175 = first->value.boolean == 0;
        return 1;
    }
    bool found = false;
    Object016b9108 *object = nodeArgument(state);
    Component0046c230 *component =
        object ? static_cast<Component0046c230 *>(
                     static_cast<Object016b85e0 *>(object)->component(D_57d4a68))
               : 0;
    if (component) {
        component->unknown494 = toBoolean(state, 2);
        found = true;
    }
    pushBoolean(state, found);
    return 1;
}
