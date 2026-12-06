/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: a color of four bytes, blue first (the channels are
 * worked red, green, blue, alpha: bytes 2, 1, 0, 3) */
struct Color00361f10 { /* derived name */
    u8 b;
    u8 g;
    u8 r;
    u8 a;
};

/* derived names: a color and a value beside it, returned in rax */
struct Shade00361f10 { /* derived name */
    Color00361f10 color;
    float value;
};

/* derived name: a style record; the shade at +0x2c */
struct Style00361f10 { /* derived name */
    u8 unknown0[0x2c];
    Shade00361f10 shade; /* +0x2c */
};

/* derived names: the owner: a style for each of nine states from +0xa0,
 * each a member of its own (the last three may be missing), and a blend of
 * the first state's shade toward a target, on while the int at +0x178 is
 * nonzero */
struct Owner00361f10 { /* derived name */
    u8 unknown0[0xa0];
    Style00361f10 *style0; /* +0xa0 */
    Style00361f10 *style1; /* +0xa8 */
    Style00361f10 *style2; /* +0xb0 */
    Style00361f10 *style3; /* +0xb8 */
    Style00361f10 *style4; /* +0xc0 */
    Style00361f10 *style5; /* +0xc8 */
    Style00361f10 *style6; /* +0xd0 */
    Style00361f10 *style7; /* +0xd8 */
    Style00361f10 *style8; /* +0xe0 */
    u8 unknowne8[0x90];
    int blending; /* +0x178 */
    u8 unknown17c[0x10];
    Color00361f10 targetColor; /* +0x18c */
    float targetValue;         /* +0x190 */
    float weight;              /* +0x194 */

    /* the style of a state, the member itself: states 6 to 8 fall back to
     * the first where theirs is missing */
    Style00361f10 *const &style(int state) const /* derived name */
    {
        switch (state) {
        case 0:
            return style0;
        case 1:
            return style1;
        case 2:
            return style2;
        case 3:
            return style3;
        case 4:
            return style4;
        case 5:
            return style5;
        case 6:
            if (style6)
                return style6;
            break;
        case 7:
            if (style7)
                return style7;
            break;
        case 8:
            if (style8)
                return style8;
            break;
        }
        return style0;
    }
};

/* derived name: a channel clamped to a byte: held to 255 first, then 0
 * below zero (or not a number) */
static inline int channel(float value) /* derived name */
{
    const float clamped = value < 255.0f ? value : 255.0f;
    return value >= 0.0f ? int(clamped) : 0;
}

/* derived names: the shade of the owner's style for the state (states 6
 * to 8 fall back to the first style where theirs is missing); for the
 * first state while blending, each channel and the value moved toward the
 * target by the weight (callers FUN_00362130, FUN_00364a10) */
// NONMATCHING: the style's jump table is the base's (first 30 instructions). The channels: with the
// clamp's 255 taken before the zero test the four are straight-line, as in the base (`vcvttss2si`
// of each `vminss`, then `cmovb` to 0), but the SLP vectorizer packs them (`vpinsrd`, `vcvtdq2ps`,
// `vsubps`); with the whole clamp inside the zero test (`value >= 0 ? int(min) : 0`) each channel
// is a branch (32/129, 515 bytes against 529). Next: what keeps the base's four lanes scalar.
Shade00361f10 FUN_00361f10(Owner00361f10 *owner, int state) /* derived name */
{
    Shade00361f10 shade = owner->style(state)->shade;
    if (state == 0 && owner->blending) {
        const float weight = owner->weight;
        const float r = shade.color.r;
        const float g = shade.color.g;
        const float b = shade.color.b;
        const float a = shade.color.a;
        shade.color.r = channel(r + 0.5f + (owner->targetColor.r - r) * weight);
        shade.color.g = channel(g + 0.5f + (owner->targetColor.g - g) * weight);
        shade.color.b = channel(b + 0.5f + (owner->targetColor.b - b) * weight);
        shade.color.a = channel(a + 0.5f + (owner->targetColor.a - a) * weight);
        shade.value = shade.value + (owner->targetValue - shade.value) * weight;
    }
    return shade;
}
