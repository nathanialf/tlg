/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_smallfloat.h"

/* the small floats' widths by format (0x1525620 to 0x1525690 are the
 * unit's other tables, not traced) */
static const SmallFloatFormat01329790 D_15256a0[17] = {
#include "gen/D_15256a0.inc"
};

/* derived names: the formats of a value's four components, the bytes at
 * +0x6 to +0x9 of the record FUN_01327890 is handed; the rest not traced */
struct Layout01327890 { /* derived name */
    u8 unknown0[0x6];
    u8 formats[4]; /* +0x6 */
};

/* derived name: four floats packed each into the small float its
 * component's format names */
// NONMATCHING: register assignment only: the base keeps the layout in r15 and the values in
// r12, the build the other way round; the code is otherwise the base's
void FUN_01327890(u32 *packed, const float *values, const Layout01327890 *layout)
{
    for (int i = 0; i < 4; i++) {
        const SmallFloatFormat01329790 &format = D_15256a0[layout->formats[i]];
        packed[i] =
            FUN_01329790(format.signBits, format.exponentBits, format.mantissaBits, values[i]);
    }
}

/* derived name: a packed value to the bits of a float, the exponent rebiased
 * (zero stays zero, the largest is the infinity's) and the mantissa widened */
static inline u32 unpack01328a10(u32 value, const SmallFloatFormat01329790 &layout)
{
    u32 exponentMask = (1 << layout.exponentBits) - 1;
    u32 exponent = (value >> layout.mantissaBits) & exponentMask;
    u32 mantissa =
        ((value & ((1 << layout.mantissaBits) - 1)) << (23 - layout.mantissaBits)) & 0x7fffff;
    u32 sign =
        (value >> (layout.exponentBits + layout.mantissaBits)) & ((1 << layout.signBits) - 1);
    u32 bits;
    if (exponent == 0)
        bits = 0;
    else if (exponent == exponentMask)
        bits = 0x7f800000;
    else
        bits = ((exponent - (exponentMask >> 1) + 127) << 23) & 0x7f800000;
    return mantissa | (sign << 31) | bits;
}

/* derived name: four packed components to four floats' bits, the inverse of
 * FUN_01327890 */
// NONMATCHING: the fields and the branches are the base's; the schedule differs from the start (the base reads the record's three bytes first, the sign's count as `mov r8b`, and keeps 23 in r8d for the next components' shifts)
void FUN_01328a10(u32 *destination, const u32 *source, const Layout01327890 *layout)
{
    destination[0] = unpack01328a10(source[0], D_15256a0[layout->formats[0]]);
    destination[1] = unpack01328a10(source[1], D_15256a0[layout->formats[1]]);
    destination[2] = unpack01328a10(source[2], D_15256a0[layout->formats[2]]);
    destination[3] = unpack01328a10(source[3], D_15256a0[layout->formats[3]]);
}
