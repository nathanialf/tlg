/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"

/* derived names: a bounding box tree built over a range of items: each item
 * and each node is 16 bytes, a box of 16-bit coordinates (the low corner,
 * the high corner) and an int (an item's face index; a leaf node's item, an
 * inner node's negated extent in nodes, the count to skip). The next node is
 * taken from the counter; one item makes a leaf, more a node whose box
 * holds them all, the items sorted along the box's longest side
 * (FUN_00b76670, FUN_00b76690 and FUN_00b766b0 compare x, y and z) and
 * split at the middle, each half built after it. Called from FUN_00b27350
 * and itself; the module dropped the item count (unused). */
struct BoxItem00b76360 { /* derived name */
    u16 low[3];          /* +0x0 */
    u16 high[3];         /* +0x6 */
    int index;           /* +0xc */
};

int FUN_00b76670(const void *a, const void *b); /* derived name: by low x */
int FUN_00b76690(const void *a, const void *b); /* derived name: by low y */
int FUN_00b766b0(const void *a, const void *b); /* derived name: by low z */

/* derived name: the box holding the items first to last - 1 */
static void enclose(const BoxItem00b76360 *items, const int first, const int last, u16 *low,
                    u16 *high) /* derived name */
{
    low[0] = items[first].low[0];
    low[1] = items[first].low[1];
    low[2] = items[first].low[2];
    high[0] = items[first].high[0];
    high[1] = items[first].high[1];
    high[2] = items[first].high[2];
    for (int i = first + 1; i < last; ++i) {
        const BoxItem00b76360 &item = items[i];
        if (item.low[0] < low[0])
            low[0] = item.low[0];
        if (item.low[1] < low[1])
            low[1] = item.low[1];
        if (item.low[2] < low[2])
            low[2] = item.low[2];
        if (item.high[0] > high[0])
            high[0] = item.high[0];
        if (item.high[1] > high[1])
            high[1] = item.high[1];
        if (item.high[2] > high[2])
            high[2] = item.high[2];
    }
}

/* derived name: 0, 1 or 2 for the longest of three sizes, the first on a tie */
static inline int longestSide(u16 x, u16 y, u16 z) /* derived name */
{
    int side = 0;
    u16 longest = x;
    if (y > longest) {
        side = 1;
        longest = y;
    }
    if (z > longest) {
        side = 2;
        longest = z;
    }
    return side;
}

void FUN_00b76360(BoxItem00b76360 *items, int first, int last, int &next,
                  BoxItem00b76360 *nodes) /* derived name */
{
    const int count = last - first;
    const int start = next;
    BoxItem00b76360 &node = nodes[next++];
    if (count == 1) {
        node.low[0] = items[first].low[0];
        node.low[1] = items[first].low[1];
        node.low[2] = items[first].low[2];
        node.high[0] = items[first].high[0];
        node.high[1] = items[first].high[1];
        node.high[2] = items[first].high[2];
        node.index = items[first].index;
    } else {
        enclose(items, first, last, node.low, node.high);
        const int side = longestSide(node.high[0] - node.low[0], node.high[1] - node.low[1],
                                     node.high[2] - node.low[2]);
        if (side == 0)
            qsort(items + first, count, sizeof(BoxItem00b76360), FUN_00b76670);
        else if (side == 1)
            qsort(items + first, count, sizeof(BoxItem00b76360), FUN_00b76690);
        else
            qsort(items + first, count, sizeof(BoxItem00b76360), FUN_00b766b0);
        const int middle = first + count / 2;
        FUN_00b76360(items, first, middle, next, nodes);
        FUN_00b76360(items, middle, last, next, nodes);
        node.index = -(next - start);
    }
}
