/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_game_string01331840.h"
#include "tlg_hks.h"

/* derived names: a reader of one argument of the frame (as
 * leaf_003e7260.cpp's): the state, a null pointer, the argument as an index
 * from the top and two ints cleared. 0x20 bytes. */
struct ArgumentReader00c8c290 { /* derived name */

    explicit ArgumentReader00c8c290(lua_State *state_)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index =
            -(int)((unsigned long)((char *)state_->top - (char *)state_->base) / sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

/* derived names: reads the reader's argument as a Name into `name`: nil
 * empties it, a number is named by its "%g" text, a string is interned, and
 * a user value (full or light) holding an object handle gives the object's
 * own name. Any other type leaves the name as it is. 86 calls in 65
 * functions, each with a reader of its frame and a Name of its own (0x641e40).
 * The text is the function's (the frame keeps it apart from the string's
 * HashedString: 0x1020 bytes); the user value's cases tested light first */
void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name)
{
    String01331840 text;
    HksObject *value;
    if (indexToHksObjectUnchecked(reader->state, reader->index, &value))
        return;
    int type = value->type & 0xf;
    if (type == 9 || type == 10)
        type = 6;
    switch (type) {
    case 0:
        name->release();
        break;
    case 3: {
        lua_State *state = reader->state;
        float number = indexToHksObjectUnchecked(state, reader->index, &value)
                           ? 0
                           : FUN_00db6f40(state, value);
        FUN_01331840(&text, "%g", number);
        *name = Name(text);
        break;
    }
    case 4:
        *name = nameArgument(reader->state, reader->index);
        break;
    case 7: {
        if (indexToHksObjectUnchecked(reader->state, reader->index, &value))
            return;
        const PropertyHandle00c91760 *pair;
        switch (value->type & 0xf) {
        case 7:
            pair = reinterpret_cast<const PropertyHandle00c91760 *>(
                static_cast<HksUserdata *>(value->value.pointer) + 1);
            break;
        case 2:
            pair = static_cast<const PropertyHandle00c91760 *>(value->value.pointer);
            if (!pair)
                return;
            break;
        default:
            return;
        }
        *name = pair->object->name;
        break;
    }
    }
}

/* hks_obj_next (the name from its assertion messages; leaf_00db9700.cpp) */
void FUN_00db9700(lua_State *state, const HksObject *tbl, HksObject *key, HksObject *value);

/* derived name: the game's kind of a script value by its type (as
 * func_008ed750.cpp's: nil 0, boolean 1, light userdata 6, number 2, string
 * 3, table 4, function 5, userdata 7, thread 8); -1 for anything else. Read
 * out of line: the link inlines it at its calls and the executable keeps no
 * copy of it (FUN_01348360: the lookup compared with 4 folded to
 * `cmp eax, 8; ja` then `cmp eax, 5` at 0x1348466) */
int scriptKind(int type)
{
    switch (type) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 6;
    case 3:
        return 2;
    case 4:
        return 3;
    case 5:
        return 4;
    case 6:
        return 5;
    case 7:
        return 7;
    case 8:
        return 8;
    default:
        return -1;
    }
}

/* derived name: Lua's lua_next without its assertions (hksi_lua_next,
 * FUN_013bcf40, holds the state's assertion and is priced 340 at the link,
 * over its threshold of 175), read out of line as scriptKind: the key on the stack's top replaced by the next key of the
 * table at an index and its value pushed (1), or popped past the last entry
 * (0). Stage 1 sees a call, so a loop over it is rotated there (FUN_01348360:
 * the first call before the loop, 0x13485d2, the next one at its end,
 * 0x1348771) */
int nextEntryAt(lua_State *s, int index)
{
    HksObject *table;
    if (index > LUA_REGISTRYINDEX)
        table = index > 0 ? s->base + index - 1 : s->top + index;
    else if (index == LUA_REGISTRYINDEX)
        table = &s->global->registry;
    else if (index == LUA_GLOBALSINDEX)
        table = &s->globalTable;
    else {
        HksObject *base = s->base;
        if (index == LUA_ENVIRONINDEX) {
            s->environment.value.pointer =
                static_cast<HksCClosure *>(base[-1].value.pointer)->environment;
            s->environment.type = 5;
            table = &s->environment;
        } else {
            table = static_cast<HksCClosure *>(base[-1].value.pointer)->upvalues +
                    (LUA_GLOBALSINDEX - index - 1);
        }
    }
    HksObject *key = s->top - 1;
    FUN_00db9700(s, table, key, s->top);
    s->top = key + 2;
    if ((key->type & 0xf) == 0) {
        s->top = key;
        return 0;
    }
    return 1;
}
