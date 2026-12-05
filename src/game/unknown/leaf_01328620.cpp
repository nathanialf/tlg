/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"

/* derived names: converts four unsigned ints to four floats (the 16-bit halves
 * blended with the magic exponents and added, the back end's unsigned
 * conversion of a vector) and stores them through its first argument; slot 7
 * of the vtable at 0x16c54e8 by the walk back from its pointer at 0x16c5530
 * (no constructor stores it). The types beyond the widths are not traced. */
/* The four are converted before the first is stored (the base converts them
 * as one vector). */
void FUN_01328620(float *out, const u32 *in, const Format01327490 *) /* derived name */
{
    float x = in[0];
    float y = in[1];
    float z = in[2];
    float w = in[3];
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}
