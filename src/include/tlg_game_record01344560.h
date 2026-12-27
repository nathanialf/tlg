/* src/include/tlg_game_record01344560.h: a record of a contact, 0xc0 bytes (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD01344560_H
#define TLG_GAME_RECORD01344560_H

#include "tlg_game_color0134a530.h"
#include "tlg_game_curve00517a50.h"
#include "tlg_game_result013685a0.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: a box, empty at (1e9, 1e9, 1e9) to (-1e9, -1e9, -1e9) as Cell003ea9b0's; used by
 * the areas of leaf_00a67e40.cpp and for the box of a record's second segment (0x20b2f1) */
struct Box00a67e40 { /* derived name */
    Float4A minimum;
    Float4A maximum;

    void add(float x, float y, float z)
    {
        minimum.x = minimum.x < x ? minimum.x : x;
        minimum.y = minimum.y < y ? minimum.y : y;
        minimum.z = minimum.z < z ? minimum.z : z;
        maximum.x = maximum.x > x ? maximum.x : x;
        maximum.y = maximum.y > y ? maximum.y : y;
        maximum.z = maximum.z > z ? maximum.z : z;
    }

    /* grown to hold another box, minimum by minimum and maximum by maximum
     * (0xa681ab to 0xa681fb) */
    void add(const Box00a67e40 &box)
    {
        minimum.x = minimum.x < box.minimum.x ? minimum.x : box.minimum.x;
        minimum.y = minimum.y < box.minimum.y ? minimum.y : box.minimum.y;
        minimum.z = minimum.z < box.minimum.z ? minimum.z : box.minimum.z;
        maximum.x = maximum.x > box.maximum.x ? maximum.x : box.maximum.x;
        maximum.y = maximum.y > box.maximum.y ? maximum.y : box.maximum.y;
        maximum.z = maximum.z > box.maximum.z ? maximum.z : box.maximum.z;
    }
};

/* derived names: the element of an array appended to by FUN_00208ba0, FUN_00a67170 and six more:
 * four 16-byte aligned points copied lane by lane, an 8-byte word, six more points, then three ints
 * copied as one 4-byte and one 8-byte move; the fields are not traced. Assigned, each point moves
 * whole by an assignment of its own and the last twelve bytes as one block (FUN_00a72830: 0xa7307d
 * to 0xa73138), as Result013685a0's vectors and its last twelve bytes do */
struct Record01344560 { /* derived name */

    /* a record of nothing yet. Defined in func_00a682a0.cpp, whose own copy of VECTOR_W it reads
     * at both of its sites (FUN_00a734c0; 0x20ac81 and 0x20acc5 in FUN_00208ba0) */
    Record01344560();

    /* +0x0: the segment's two ends in the world, taken by their number (0xa676ee to 0xa67709,
     * 0xa6f976) */
    Vector013685a0 ends[2];
    Vector013685a0 unknown20; /* +0x20 */
    /* +0x30: the direction from the first point to the second (0x20cb12) */
    Vector013685a0 unknown30;
    /* +0x40: a colour's word and its scale, copied as one word of 8 (FUN_01344560); its two numbers
     * are two stores where the record is made (0xa735a7, 0xa735af). That it is the registered kind's
     * class is inferred from the two values and the copy */
    Value0134a530 color;
    /* +0x50: the two in the contact's own frame, taken by their number with the others
     * (FUN_00a710f0's next record) */
    Vector013685a0 ownEnds[2];
    Vector013685a0 unknown70; /* +0x70 */
    Vector013685a0 unknown80; /* +0x80 */
    Vector013685a0 unknown90; /* +0x90 */
    Vector013685a0 unknowna0; /* +0xa0 */
    float unknownb0;          /* +0xb0: how far apart the two are: a float's compare (0x20cb5f) */
    int unknownb4; /* +0xb4: its triangle among the grid's, negative for none (0x20cacb) */
    int unknownb8; /* +0xb8 */
};

/* derived name: the point of a record's second segment nearest to `point`:
 * its foot on the segment, or the nearer end when the foot falls outside,
 * with the width there in w; the place along the segment goes to `place`
 * (-0.5 at the start to 0.5 at the end). The segment is the record's members
 * at +0x50 (its start, w the width there), +0x60 (its end, w the width
 * there) and +0x80 (its unit direction: x, y and z are read), with the
 * length at +0xb0; the record is 0xc0 bytes (0xa6cc98 `lea r8, [rax+rax*2]`,
 * 0xa6ccaa `shl r8, 6`) and is the element FUN_00208ba0 holds an array of:
 * the same body stands in line there on the same offsets (0x209d68 to
 * 0x20a02f), behind a search by the record's +0xb4 (0x209d4b). Its two
 * sites stand in two units (FUN_00a6cc50, leaf_00a6cc50.cpp; nearestToContact(),
 * func_00a682a0.cpp), so it is the record's header's: as one unit's `static`
 * with both users, the foot's products and sums came out with their operands
 * the other way round at 0xa6cdd5 to 0xa6cdf3 (round 2628D, measured). Inferred
 * to be a function of its own: where the branches join, the base holds the
 * place as a 32-bit integer (0xa6cdaf and 0xa6cdc9 `mov r9d, imm`, 0xa6ce00
 * `vmovd r9d, xmm0`, 0xa6ce07 an integer store), as a float handed out by
 * reference and then copied is held. */
static inline void nearestOnSegment(const Record01344560 &record, const Float4A &point,
                                    Float4A &nearest, float &place) /* derived name */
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
    const float sx = record.ownEnds[0].x;
    const float sy = record.ownEnds[0].y;
    const float sz = record.ownEnds[0].z;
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
        const Float4A foot = record.ownEnds[0] + record.unknown80 * along;
        x = foot.x;
        y = foot.y;
        z = foot.z;
        w = foot.w;
    } else {
        /* the point from the end by the class's difference, which takes its
         * right side by value: the end's three lanes are read together
         * (0xa6cd25 to 0xa6cd33) ahead of the three differences (0xa6cd3a to
         * 0xa6cd43) */
        const Float4A fromEnd = point - record.ownEnds[1];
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
            w = record.ownEnds[0].w;
        } else {
            place = 0.5f;
            x = record.ownEnds[1].x;
            y = record.ownEnds[1].y;
            z = record.ownEnds[1].z;
            w = record.ownEnds[1].w;
        }
    }
    nearest.x = x;
    nearest.y = y;
    nearest.z = z;
    nearest.w = w;
}

/* derived name: the point put on the second segment of the first record (in
 * the order given) whose level is not negative and not under the limit, or of
 * the last one: the point moves to the place nearest to it on that segment
 * and takes the width there in w; the place along the segment goes to
 * *offset and the record's index to *index. Nothing is set where there is no
 * record. The base holds this body at two sites: FUN_00a6cc50 whole
 * (0xa6cc50, leaf_00a6cc50.cpp) and in line in nearestToContact() (0x20a5c4
 * to 0x20a7ea, func_00a682a0.cpp), where the four blocks and the limit are
 * read ahead of the loop (0x20a5d3 to 0x20a5ef). Inferred: that the two
 * sites share it as a function of the header and that FUN_00a6cc50 is not
 * itself what stands in line */
static inline void nearestOfOrder(float *offset, Float4A *point, int *index,
                                  const Record01344560 *records, u32 count, const int *order,
                                  const int *levels, int limit) /* derived name */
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

#endif
