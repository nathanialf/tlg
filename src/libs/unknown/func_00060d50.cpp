/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The cells' sums of every block added up (0x60d50): each used cell's mean is a
 * point, its count the point's flag. Then one point is given up when more are
 * used than an eighth of the bodies asks for, or the most used one is shared
 * with an empty one when fewer are; the empty points are set out of reach.
 * derived name. */
void FlaggedPoints00060c70::FUN_00060d50(const CellSumsBlock00060d50 *blocks, int numBlocks,
                                         const hkIntSpaceUtil &intSpace)
{
    CellSums00060d50 sums[16];
    for (int i = 0; i < numCells; i++) {
        memset(&sums[i], 0, sizeof(sums[i]));
    }
    for (int b = 0; b < numBlocks; b++) {
        for (int i = 0; i < numCells; i++) {
            const CellSums00060d50 cell = blocks[b].cells[i];
            sums[i].x += cell.x;
            sums[i].y += cell.y;
            sums[i].z += cell.z;
            sums[i].count += cell.count;
        }
    }

    unknown24 = 0;
    const CellSums00060d50 *cell = sums;
    for (int i = 0; i < numCells; i++, cell++) {
        const s64 count = cell->count;
        flags[i] = int(count);
        if (int(count) == 0) {
            points[i] = _mm_setzero_ps();
        } else {
            unknown24 += int(count);
            const Vec4 sum =
                _mm_setr_ps(float(cell->x), float(cell->y), float(cell->z), float(count));
            const Vec4 n = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(3, 3, 3, 3));
            const Vec4 r = _mm_rcp_ps(n);
            const Vec4 invCount =
                _mm_mul_ps(r, _mm_sub_ps(_mm_load_ps(D_14b4380), _mm_mul_ps(r, n)));
            points[i] = _mm_sub_ps(_mm_mul_ps(_mm_mul_ps(sum, invCount), intSpace.bitScaleInv),
                                   intSpace.bitOffsetLow);
        }
    }

    const int numPoints = numCells;
    int mostUsed = -1;
    int numUsed = 0;
    int emptyPoint = -1;
    int i = numPoints - 1; /* set up here in the base (0x60f00) */
    int mostCount = 0;
    int leastUsed = -1;
    int leastCount = 0x7fffffff;
    int numBodies = 0;
    for (; i >= 0; i--) {
        const int count = flags[i];
        if (count <= 0) {
            emptyPoint = i;
            continue;
        }
        if (count > mostCount) {
            mostCount = count;
            mostUsed = i;
        }
        if (count <= leastCount) {
            leastCount = count;
            leastUsed = i;
        }
        numBodies += count;
        numUsed++;
    }
    const int wanted = hkMath::max2(hkMath::min2(numBodies >> 3, numPoints), 1);
    if (numUsed > wanted) {
        const int moved = flags[leastUsed];
        flags[leastUsed] = 0;
        flags[mostUsed] += moved;
    } else if (numUsed < wanted && mostCount >= 15) {
        points[emptyPoint] = _mm_add_ps(_mm_mul_ps(D_14b2060[14], D_14b2060[35]), points[mostUsed]);
        const int half = mostCount >> 1;
        flags[mostUsed] = half;
        flags[emptyPoint] = half;
    }
    for (int i = 0; i < numPoints; i++) {
        if (flags[i] == 0) {
            points[i] = D_14b2060[15];
        }
    }
}
