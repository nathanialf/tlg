/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_object016c1520.h"

/* FUN_010f1cb0: the chain's points laid on a sphere of its radius: count
 * columns spread over 300 degrees and count2 rows over 180, each centred on
 * its share of the span (called by Chain016c1520's constructor) */
// NONMATCHING: 88/90, size equal: the inner loop's two entry copies (j = 0 and the point) in the other order; the phi order follows the locals' order through SROA (`int i, j;` at the top, with the point before or after the floats, compiled in 1208S: 408 bytes, the inner point's copies in r12/rax and j in ebx)
void ChainBase016c1520::FUN_010f1cb0()
{
    const float columnStep = 300.0f / count;
    const float rowStep = 180.0f / count2;
    const float firstRow = (rowStep - 180.0f) * 0.5f;
    float column = (columnStep - 300.0f) * 0.5f;
    Point016c1520 *point = points;
    for (int i = 0; i < count; ++i) {
        const float columnSin = sinf(column * 0.017453292f);
        const float columnCos = cosf(column * 0.017453292f);
        float row = firstRow;
        for (int j = 0; j < count2; ++j) {
            const float rowSin = sinf(row * 0.017453292f);
            const float rowCos = cosf(row * 0.017453292f);
            (point++)->position.set(rowCos * columnSin * radius, radius * rowSin,
                                    rowCos * columnCos * radius, 0.0f);
            row += rowStep;
        }
        column += columnStep;
    }
}
