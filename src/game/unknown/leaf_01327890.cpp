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
