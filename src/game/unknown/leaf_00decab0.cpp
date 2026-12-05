/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived name: Lua's lua_pushfstring by its arguments (leaf_00d96630.cpp) */
const char *FUN_00d96630(lua_State *s, const char *format, ...);

/* derived name: a constant's text pushed for a listing (its one caller,
 * FUN_00debe70, passes each constant of a function by value and the count
 * of the pieces it then joins): nil, a boolean, a light userdata, a number
 * as a string, a string quoted (its first eight characters and "..." when
 * longer); the count raised by each piece pushed, not by the light
 * userdata's */
void FUN_00decab0(lua_State *s, HksObject constant, size_t *count)
{
    switch (constant.type & 0xf) {
    case 0:
        pushString(s, "nil");
        break;
    case 1:
        if (constant.value.boolean)
            pushString(s, "true");
        else
            pushString(s, "false");
        break;
    case 2:
        FUN_00d96630(s, "LightUserData: %x", constant.value.pointer);
        return;
    case 3:
        pushNumber(s, constant.value.number);
        toLString(s, -1, 0);
        break;
    case 4: {
        const HksString *string = static_cast<const HksString *>(constant.value.pointer);
        if (string->length() <= 8) {
            FUN_00d96630(s, "'%s'", string->data);
        } else {
            pushString(s, "'");
            ++*count;
            FUN_013aacc0(s, string->data, 8);
            ++*count;
            pushString(s, "...'");
        }
        break;
    }
    default:
        return;
    }
    ++*count;
}
