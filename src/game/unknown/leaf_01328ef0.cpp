/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"

/* derived names: a format of four components whose widths in bits are the
 * bytes at +0x6 to +0x9 */
/* derived name: four unsigned values made signed by removing the half of
 * each component's range */
// NONMATCHING: instruction order only (9/33, same size): the base loads the
// next width before the store of the previous component (the byte load not
// ordered after the int store), the build after it. Round 1566D (2 compiles):
// the four values made first and stored after put every store last (110 bytes);
// `__restrict` on the values changes nothing (the DAG chains each load after
// the stores before it: SelectionDAGBuilder::visitLoad roots a load at the
// DAG's root, the store before it; the game builds with -fno-strict-aliasing,
// so there is no TBAA to separate them either).
void FUN_01328ef0(float *values, const u32 *packed, const Format01327490 *format) /* derived name */
{
    int *out = reinterpret_cast<int *>(values); /* the signed values written as they are */
    const int *in = reinterpret_cast<const int *>(packed);
    for (int i = 0; i < 4; ++i)
        out[i] = in[i] + ~int((1ull << (format->bits[i] - 1)) - 1);
}
