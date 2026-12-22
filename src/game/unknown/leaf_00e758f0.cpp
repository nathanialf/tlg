/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type (leaf_00e6d420.cpp) */

void FUN_00c55dd0(Object016b85e0 *node, Object016b85e0 *parent, int flags); /* derived name */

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

/* derived names: the script C function "NewObject" (FUN_00e77a00 registers
 * it, as leaf_00e778e0.cpp's siblings): with a first argument holding a
 * string, the object of the type that string names is made (FUN_00cbc5a0,
 * mode 0) under the second argument's name (the empty name when it holds no
 * string); a node is put in the world (FUN_00c55dd0) unless the third
 * argument is false; the object is pushed (FUN_00c89360) and its flag 2 at
 * +0x16 set. Returns 1 with the object, else 0 (no results). */
int FUN_00e758f0(lua_State *state) /* derived name */
{
    int result = 0;
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count > 0 && isString(state, 1)) {
        Name className = Name(HashedString(state, 1));
        Name name(Name::intern(typeOf(state, 2) == 4 ? HashedString(state, 2) : HashedString()));
        int placed = 1;
        if (typeOf(state, 3) == 1)
            placed = toBoolean(state, 3);
        if (Object016b9108 *object = D_5945a38->object(className, name)) {
            if (placed && object->isKindOf(D_5939080))
                FUN_00c55dd0(static_cast<Object016b85e0 *>(object), D_5938c40->world.get(), 0);
            FUN_00c89360(state, object);
            object->flags16 |= 2;
            result = 1;
        }
    }
    return result;
}
