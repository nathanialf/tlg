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
// NONMATCHING: 115/211 in a mini with leaf_00c67c10.cpp (883 bytes against 867; rounds 1767E and
// 1769E, six compiles). Landed in 1769E: the texture's width and height converted to float where
// they are read, before the text's test (the base's 64-bit `vcvtsi2ss xmm0, xmm0, r13` at 0xe7195c
// with no re-extension: the conversion is sunk by the back end, the zero-extending load is not);
// the line feed's branch written before the tab's (the tab is tested first: 0xe719a1, 0xe719c3).
// What remains, in the function's order: (1) the two selects of the size's addresses: the base
// has `cmovne rdx, rsi; cmove rcx, rax` (0xe71929: the image's own width as the default, the
// level's height as the default; FUN_008a9930 has the same pair at 0x8a9a27), here `cmove rsi,
// rdx; cmovne rax, rcx`; the IR is `select (levels == null), own, level` for both, the first is
// left by the two-address pass and the second commuted; the two tests written in drawText's own
// body (compiled once) give the same bytes; (2) the reciprocals: the base converts, divides and
// stores one, then the other (0xe7195c to 0xe7197a), here both conversions first; (3) the base
// keeps the running x in xmm0 (saved at [rbp-0x7c] over the call), here xmm8 with a copy to xmm0;
// in the glyph's block the base converts the four corners one after another into the argument
// registers with xmm0 as the pass-through operand (0xe71a77 to 0xe71a83) and multiplies after,
// here each conversion goes through xmm0 behind a `vxorps` and is multiplied at once.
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
