/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_curve00517a50.h"
#include "tlg_game_record01344560.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived name: the point put on the second segment of the first record (in
 * the order given) whose level reaches the limit, or of the last one: the
 * point moves to the place nearest to it on that segment and takes the width
 * there in w; the place along the segment goes to *offset and the record's
 * index to *index. The last argument is not read. */
void FUN_00a6cc50(float *offset, Float4A *point, int *index, const Record01344560 *records,
                  u32 count, const int *order, const int *levels, int limit, const void *unused)
{
    if (count == 0)
        return;
    int found = -1;
    for (u32 i = 0; i < count; ++i) {
        found = i;
        const int level = levels[order[found]];
        if (level >= 0 && level >= limit)
            break;
    }
    if (found < 0)
        return;
    Float4A nearest;
    float place;
    nearestOnSegment(records[found], *point, nearest, place);
    *offset = place;
    *point = nearest;
    *index = found;
}
