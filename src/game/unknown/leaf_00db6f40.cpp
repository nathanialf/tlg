/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_arith.h"

/* derived name: a value's number written to `number`, a string's converted
 * when it reads as one; false for any other value, `number` left as it is */
static inline bool toNumber(const HksObject &value, float *number)
{
    const int type = value.type & 0xf;
    if (type == 3) {
        *number = value.value.number;
        return true;
    }
    if (type == 4) {
        const HksString *string = static_cast<const HksString *>(value.value.pointer);
        float converted;
        if (FUN_00d9f310(string->data, string->length(), &converted)) {
            *number = converted;
            return true;
        }
    }
    return false;
}

/* derived name: the number a value holds, a string's read as a number, 0
 * for any other value; the call timed */
float FUN_00db6f40(lua_State *state, const HksObject *value)
{
    HksApiTimer timer(state);
    float number = 0;
    toNumber(*value, &number);
    return number;
}
