/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_words00c90d90.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

/* derived names: a script C function: the node the first argument holds
 * moved to the point its second, a text of three numbers parted by spaces,
 * gives (FUN_00c57c10, w 1). Returns 0 (no results). */
int FUN_00e6cea0(lua_State *state) /* derived name */
{
    if (argumentCount(state) < 2)
        return 0;
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5939080))
        return 0;
    HksObject *value = state->base + 1;
    Words00c90d90 words(value < state->top ? FUN_00db6b20(state, value, 0) : 0);
    if (words.count < 3)
        return 0;
    const float x = atof(words.items[0]);
    const float y = atof(words.items[1]);
    const float z = atof(words.items[2]);
    const Float4A point(x, y, z, 1.0f);
    FUN_00c57c10(static_cast<Object016b85e0 *>(object), &point);
    return 0;
}

/* derived names: a script C function: the node the first argument holds
 * turned to the rotation its second, a text of four numbers parted by
 * spaces, gives (FUN_00c57f00). Returns 0 (no results). */
int FUN_00e6d160(lua_State *state) /* derived name */
{
    if (argumentCount(state) < 2)
        return 0;
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5939080))
        return 0;
    HksObject *value = state->base + 1;
    Words00c90d90 words(value < state->top ? FUN_00db6b20(state, value, 0) : 0);
    if (words.count < 4)
        return 0;
    const float x = atof(words.items[0]);
    const float y = atof(words.items[1]);
    const float z = atof(words.items[2]);
    const float w = atof(words.items[3]);
    const Float4A rotation(x, y, z, w);
    FUN_00c57f00(static_cast<Object016b85e0 *>(object), &rotation);
    return 0;
}
