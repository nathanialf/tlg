/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"

/* derived names: the second entry of the function table at 0x16c5570:
 * converts four ints to floats as twice the int times the matching double of
 * the four at +0x28 of its third argument, less one. The types are not
 * traced. */
void FUN_01328ed0(float *out, const u32 *values, const Format01327490 *format) /* derived name */
{
    const int *in = reinterpret_cast<const int *>(values); /* signed values */
    double x = format->scale28[0] * in[0] * 2.0 - 1.0;
    double y = format->scale28[1] * in[1] * 2.0 - 1.0;
    double z = format->scale28[2] * in[2] * 2.0 - 1.0;
    double w = format->scale28[3] * in[3] * 2.0 - 1.0;
    out[0] = static_cast<float>(x);
    out[1] = static_cast<float>(y);
    out[2] = static_cast<float>(z);
    out[3] = static_cast<float>(w);
}
