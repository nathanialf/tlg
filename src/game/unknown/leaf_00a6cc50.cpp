/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_curve00517a50.h"
#include "tlg_game_debug_draw.h"
#include "tlg_game_record01344560.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived name: the point put on the second segment of the first record (in
 * the order given) whose level reaches the limit, or of the last one: the
 * point moves to the place nearest to it on that segment and takes the width
 * there in w; the place along the segment goes to *offset and the record's
 * index to *index. The last argument is what a draw of a debug build shows it
 * with: nothing of it is left here, but the one caller sets it (0xa7345f,
 * 0xa7347b), as FUN_0021e410's do. Inferred: where in the body the draw stood */
void FUN_00a6cc50(float *offset, Float4A *point, int *index, const Record01344560 *records,
                  u32 count, const int *order, const int *levels, int limit, const void *shown)
{
    nearestOfOrder(offset, point, index, records, count, order, levels, limit);
    debugDrawShown(shown);
}
