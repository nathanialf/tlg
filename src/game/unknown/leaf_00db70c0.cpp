/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: a string's number, nonzero when the characters read as
 * one (FUN_00d9f310, its body not written) */
int FUN_00d9f310(const char *data, u64 length, float *number);

/* derived name: whether a value is a number or a string that reads as
 * one; the call timed */
int FUN_00db70c0(lua_State *state, const HksObject *value)
{
    HksApiTimer timer(state);
    int result = 0;
    const int type = value->type & 0xf;
    if (type == 4) {
        const HksString *string = static_cast<const HksString *>(value->value.pointer);
        float number;
        result =
            FUN_00d9f310(string->data, string->lengthAndFlags & 0x3fffffffffffffff, &number) != 0;
    } else if (type == 3) {
        result = 1;
    }
    return result;
}
