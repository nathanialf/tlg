/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_sce_pad.h"

/* derived names: the script C functions "ResetLightBar" (lea at 0xc8504b)
 * and "ResetOrientation" (lea at 0xc85243): with exactly one argument, its
 * number as an int selects a pad record in the array of pointers at +0x98
 * of the object the pointer at 0x5938c40 holds, whose pad handle at +0x20
 * goes to the pad library's reset; they return 0 (no results). The record's
 * other fields and the array's extent are not traced. */
struct Pad05938c40 { /* derived name */

    /* derived name: the light bar set to a colour */
    void setLightBar(u8 red, u8 green, u8 blue)
    {
        PadLightBar lightBar;
        lightBar.red = red;
        lightBar.green = green;
        lightBar.blue = blue;
        scePadSetLightBar(handle, &lightBar);
    }

    u8 unknown0[0x20];
    int handle; /* +0x20 */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x98];
    Pad05938c40 *pads[1]; /* +0x98 */
};

extern Object05938c40 *D_5938c40;

/* derived name: a colour argument, 0xRRGGBB: a string read as hexadecimal
 * ("%x"), else the number with bit 30 set (bit 30 alone past the frame's
 * top); what bit 30 means is not traced */
static u32 colourOf(lua_State *state, int argument)
{
    u32 colour;
    if (typeOf(state, argument) == 4)
        sscanf_s(stringOf(state, argument), "%x", &colour);
    else
        colour = static_cast<int>(toNumber(state, argument)) | 0x40000000;
    return colour;
}

/* "SetLightBar" (lea at 0xc84fa3): with exactly two arguments, the first's
 * number as an int selects the pad record as below; the second is the
 * colour, which goes to the pad library with the record's handle; it
 * returns 0. */
int FUN_00c87590(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count == 2) {
        int pad = toNumber(state, 1);
        const u32 colour = colourOf(state, 2);
        const u8 red = colour >> 16;
        const u8 green = colour >> 8;
        const u8 blue = colour;
        D_5938c40->pads[pad]->setLightBar(red, green, blue);
    }
    return 0;
}

int FUN_00c87690(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count == 1) {
        int pad = toNumber(state, 1);
        scePadResetLightBar(D_5938c40->pads[pad]->handle);
    }
    return 0;
}

/* "SetTiltCorrectionState" (lea at 0xc850f3) and
 * "SetAngularVelocityDeadbandState" (lea at 0xc8519b): with exactly two
 * arguments, the first's number as an int selects the pad record as above
 * and the second's truth goes to the pad library with the record's handle;
 * they return 0. */
int FUN_00c876e0(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count == 2) {
        int pad = toNumber(state, 1);
        bool enable = toBoolean(state, 2);
        scePadSetTiltCorrectionState(D_5938c40->pads[pad]->handle, enable);
    }
    return 0;
}

int FUN_00c87770(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count == 2) {
        int pad = toNumber(state, 1);
        bool enable = toBoolean(state, 2);
        scePadSetAngularVelocityDeadbandState(D_5938c40->pads[pad]->handle, enable);
    }
    return 0;
}

int FUN_00c87800(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count == 1) {
        int pad = toNumber(state, 1);
        scePadResetOrientation(D_5938c40->pads[pad]->handle);
    }
    return 0;
}

/* derived names: the printer of text on the screen the pointer at
 * 0x59386f8 holds and its print at a place in a colour (variadic: the
 * count of vector registers in al; its body not written) */
struct Object059386f8; /* derived name */
extern Object059386f8 *D_59386f8;
void FUN_00c26b50(Object059386f8 *self, float x, float y, u32 colour, const char *format, ...);

/* derived names: a script C function of exactly four arguments: the two
 * numbers of a place, a colour (colourOf) and a string, printed there
 * through the printer (the string handed as the format); it returns 0 */
int FUN_00c87850(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count == 4) {
        float x = toNumber(state, 1);
        float y = toNumber(state, 2);
        const u32 colour = colourOf(state, 3);
        const char *text = toLString(state, 4, 0);
        FUN_00c26b50(D_59386f8, x, y, colour, text);
    }
    return 0;
}
