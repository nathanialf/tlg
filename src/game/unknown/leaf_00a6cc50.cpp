/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_curve00517a50.h"
#include "tlg_game_record01344560.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived name: the point of a record's second segment nearest to `point`:
 * its foot on the segment, or the nearer end when the foot falls outside,
 * with the width there in w; the place along the segment goes to `place`
 * (-0.5 at the start to 0.5 at the end). The segment is the record's members
 * at +0x50 (its start, w the width there), +0x60 (its end, w the width
 * there) and +0x80 (its unit direction: x, y and z are read), with the
 * length at +0xb0; the record is 0xc0 bytes (0xa6cc98 `lea r8, [rax+rax*2]`,
 * 0xa6ccaa `shl r8, 6`) and is the element FUN_00208ba0 holds an array of:
 * the same body stands in line there on the same offsets (0x209d68 to
 * 0x20a02f), behind a search by the record's +0xb4 (0x209d4b). Inferred to
 * be a function of its own: where the branches join, the base holds the
 * place as a 32-bit integer (0xa6cdaf and 0xa6cdc9 `mov r9d, imm`, 0xa6ce00
 * `vmovd r9d, xmm0`, 0xa6ce07 an integer store), as a float handed out by
 * reference and then copied is held. */
static void nearestOnSegment(const Record01344560 &record, const Float4A &point, Float4A &nearest,
                             float &place) /* derived name */
{
    /* the segment's lanes are named ahead of the point's (inferred from the
     * registers of the limit and the index, 0xa6cc5b r10d and 0xa6cc70
     * r11d), the direction ahead of the start: each product takes its
     * difference first (0xa6ccf0, 0xa6ccf5, 0xa6ccfe), as the value made
     * later is taken; inferred from the products' operand order. The start's
     * w is not read here: its address is made in the foot and again in the
     * start's arm (0xa6cde4, 0xa6cdc4). The point's lanes are read inside
     * their differences: the x difference is made ahead of the point's y
     * and z (0xa6cce1 xmm0; 0xa6cca0 xmm2, 0xa6cca5 xmm3); inferred from
     * the registers */
    const float dirX = record.unknown80.x;
    const float dirY = record.unknown80.y;
    const float dirZ = record.unknown80.z;
    const float sx = record.unknown50.x;
    const float sy = record.unknown50.y;
    const float sz = record.unknown50.z;
    const float dx = point.x - sx;
    const float dy = point.y - sy;
    const float dz = point.z - sz;
    const float along = dx * dirX + dy * dirY + dz * dirZ;
    float x, y, z, w;
    if (along >= 0.0f && along <= record.unknownb0) {
        place = along / record.unknownb0 - 0.5f;
        /* the foot by the class's operators: the three products together
         * (0xa6cdd5 to 0xa6cddf), then the three sums (0xa6cde9 to 0xa6cdf3);
         * the sum's w is the start's (0xa6cde4) */
        const Float4A foot = record.unknown50 + record.unknown80 * along;
        x = foot.x;
        y = foot.y;
        z = foot.z;
        w = foot.w;
    } else {
        /* the point from the end by the class's difference, which takes its
         * right side by value: the end's three lanes are read together
         * (0xa6cd25 to 0xa6cd33) ahead of the three differences (0xa6cd3a to
         * 0xa6cd43) */
        const Float4A fromEnd = point - record.unknown60;
        const float toStart = sqrtf(dx * dx + dy * dy + dz * dz);
        const float toEnd =
            sqrtf(fromEnd.x * fromEnd.x + fromEnd.y * fromEnd.y + fromEnd.z * fromEnd.z);
        /* the start's arm first: the result is held in the start's lanes
         * and the end's are moved into them (0xa6cdb5 to 0xa6cdbd; no move
         * in the start's arm, 0xa6cdc4 to 0xa6cdcf) */
        if (toStart <= toEnd) {
            place = -0.5f;
            x = sx;
            y = sy;
            z = sz;
            w = record.unknown50.w;
        } else {
            place = 0.5f;
            x = record.unknown60.x;
            y = record.unknown60.y;
            z = record.unknown60.z;
            w = record.unknown60.w;
        }
    }
    nearest.x = x;
    nearest.y = y;
    nearest.z = z;
    nearest.w = w;
}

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
