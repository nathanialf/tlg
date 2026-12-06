/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"

/* derived names: a flat tree of rectangles built over a range of triangles:
 * an item is 20 bytes (a triangle's rectangle in two of its axes and its
 * index), a node 24 (a rectangle, then a leaf's first triangle and its count,
 * or an inner node's negated extent in nodes). The next node is taken from
 * the counter while the capacity holds; 256 items or fewer make a leaf, their
 * triangles' three indices copied in order to the output; more make a node
 * over all of them, the items sorted along the rectangle's longer side
 * (FUN_00b76320 compares the first axis, FUN_00b76340 the second) and split
 * at the middle, each half built after it. Calls itself; the module dropped
 * the leaf size (256 at every call). The base tests the count as "more than
 * the leaf size" with the leaf's block first (`cmp r9d, 0x100; jle` to the
 * leaf, placed after the division's start), the form a compare against a
 * variable leaf size is left in; with the constant here the test is written
 * that way round. */
struct RectItem00b76090 { /* derived name */
    float low[2];         /* +0x0 */
    float high[2];        /* +0x8 */
    int index;            /* +0x10 */
};

struct RectNode00b76090 { /* derived name */
    float low[2];         /* +0x0 */
    float high[2];        /* +0x8 */
    int first;            /* +0x10 */
    int count;            /* +0x14 */
};

static const int kLeafSize = 256; /* derived name */

int FUN_00b76320(const void *a, const void *b); /* derived name: by the first axis */
int FUN_00b76340(const void *a, const void *b); /* derived name: by the second */

/* derived name: the rectangle holding the items first to last - 1 */
static void enclose(const RectItem00b76090 *items, const int first, const int last, float *low,
                    float *high) /* derived name */
{
    low[0] = items[first].low[0];
    low[1] = items[first].low[1];
    high[0] = items[first].high[0];
    high[1] = items[first].high[1];
    for (int i = first + 1; i < last; ++i) {
        const RectItem00b76090 &item = items[i];
        if (item.low[0] < low[0])
            low[0] = item.low[0];
        if (item.low[1] < low[1])
            low[1] = item.low[1];
        if (item.high[0] > high[0])
            high[0] = item.high[0];
        if (item.high[1] > high[1])
            high[1] = item.high[1];
    }
}

/* derived name: 1 when the second size is the longer, else 0 */
static inline int longerSide(float x, float y) /* derived name */
{
    return y > x ? 1 : 0;
}

void FUN_00b76090(RectItem00b76090 *items, int first, int last, int &next, RectNode00b76090 *nodes,
                  int capacity, int &nextTriangle, int *outTriangles,
                  const int *triangles) /* derived name */
{
    const int count = last - first;
    const int start = next;
    if (next > capacity)
        return;
    RectNode00b76090 &node = nodes[next++];
    if (!(count > kLeafSize)) {
        enclose(items, first, last, node.low, node.high);
        node.first = nextTriangle;
        node.count = count;
        for (int i = first; i < last; ++i) {
            const int *source = &triangles[items[i].index * 3];
            int *destination = &outTriangles[nextTriangle * 3];
            nextTriangle++;
            destination[0] = source[0];
            destination[1] = source[1];
            destination[2] = source[2];
        }
    } else {
        enclose(items, first, last, node.low, node.high);
        const int side = longerSide(node.high[0] - node.low[0], node.high[1] - node.low[1]);
        if (side == 0)
            qsort(items + first, count, sizeof(RectItem00b76090), FUN_00b76320);
        else if (side == 1)
            qsort(items + first, count, sizeof(RectItem00b76090), FUN_00b76340);
        const int middle = first + count / 2;
        FUN_00b76090(items, first, middle, next, nodes, capacity, nextTriangle, outTriangles,
                     triangles);
        FUN_00b76090(items, middle, last, next, nodes, capacity, nextTriangle, outTriangles,
                     triangles);
        node.first = -(next - start);
    }
}
