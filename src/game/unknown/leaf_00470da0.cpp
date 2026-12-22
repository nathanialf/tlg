/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_target004ad600.h"
#include "tlg_hks_gettop.h"

struct Property00e78f90;

/* derived names: a reader of the frame's arguments (as leaf_0046f770.cpp's)
 * at a script index: from 1 counted from the first argument, made relative
 * to the top; zero or below taken as it is */
struct ArgumentReader00c8c290 { /* derived name */

    ArgumentReader00c8c290(lua_State *state_, int at)
        : state(state_), property(0), index(at), unknown14(0), unknown18(0)
    {
        index = index > 0 ? index - hksi_lua_gettop(state_) - 1 : index;
    }

    lua_State *state;                 /* +0x0 */
    const Property00e78f90 *property; /* +0x8 */
    int index;                        /* +0x10 */
    int unknown14;                    /* +0x14 */
    int unknown18;                    /* +0x18 */
};

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

/* derived names: the script C function both FUN_0046b3f0 (argument 1) and
 * FUN_0046b440 (argument 2) end in: the object the fire manager holds at
 * +0xa8 (tlg_game_target004ad600.h) is read first and pushed last; between,
 * when the frame holds the argument and it is an object of the type
 * D_57d76f8 points to (or one derived from it), the manager is given it
 * (FUN_004aeee0). Before the type test the object's chain of types is
 * walked to its end, whatever was done with it is not in this build (as
 * leaf_003df5b0.cpp's walk of a list). */
void FUN_00470da0(lua_State *state, int argument) /* derived name */
{
    const int count = hksi_lua_gettop(state);
    Object016b9108 *previous = D_57c9390->unknown38->unknown900->unknown88->unknowna8.get();
    if (count >= argument) {
        Object016b9108 *object = 0;
        ArgumentReader00c8c290 reader(state, argument);
        FUN_00c8c290(&reader, &object);
        if (object) {
            const Type00503fb0 *type = object->type;
            for (const Type00503fb0 *t = type; t; t = t->parent) {}
            if (isKindOf(type, D_57d76f8))
                FUN_004aeee0(D_57c9390->unknown38->unknown900->unknown88,
                             static_cast<Value004aeee0 *>(object));
        }
    }
    FUN_00c89360(state, previous);
}
