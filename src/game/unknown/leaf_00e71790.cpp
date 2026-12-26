/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_hks.h"
#include "tlg_game_gui00c67ff0.h"

/* derived names: the object the pointer at 0x5938c40 holds, as
 * leaf_00e71080.cpp has it: its GUIs from +0x78, one chosen by the index
 * at +0x90 */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x78];
    Gui00c67ff0 *guis[3]; /* +0x78; its extent not traced */
    unsigned currentGui;  /* +0x90 */
};

extern Object05938c40 *D_5938c40;

extern const char D_15c03d8[3]; /* derived name: the format of a hexadecimal number */

/* derived name: an argument's string, null past the frame's top */
static inline const char *toString(lua_State *state, int argument)
{
    HksObject *value = state->base + (argument - 1);
    return value < state->top ? FUN_00db6b20(state, value, 0) : 0;
}

static inline Gui00c67ff0 *currentGui()
{
    return D_5938c40->guis[D_5938c40->currentGui];
}

/* derived name: the script C function "GUI_DrawText" (the name
 * FUN_00e71b00's registration gives it, lea at 0xe71f14): the first two
 * arguments' numbers are the position, the third and fourth the scale
 * across and down, the fifth's string the colour in hexadecimal and the
 * sixth's the text, drawn by the current GUI (the colour is read after
 * the text's string is taken: `mov eax, [rbp-0x64]` at 0xe718dd). Returns
 * 0 (no results). */
// NONMATCHING: 883 bytes for 867, 173 of 201 instructions aligned (round 2724E): up to the loop every instruction is
// the base's (both reciprocals worked out ahead of the text's test: 0xe7195c to 0xe7197a). Left: the base keeps the
// running x in xmm0 (0xe71982), saves it over the call at [rbp-0x7c] and converts the glyph's four corners one after
// another into the argument registers (0xe71a77 to 0xe71a83); here x stands in xmm8 and each conversion goes through
// xmm0. The running x as the parameter itself gives the same bytes.
int FUN_00e71790(lua_State *state) /* derived name */
{
    float x = toNumber(state, 1);
    float y = toNumber(state, 2);
    float scaleX = toNumber(state, 3);
    float scaleY = toNumber(state, 4);
    const char *colourText = toString(state, 5);
    unsigned colour = ~0u;
    if (colourText)
        sscanf_s(colourText, D_15c03d8, &colour);
    const char *text = toString(state, 6);
    currentGui()->drawText(x, y, scaleX, scaleY, colour, text);
    return 0;
}
