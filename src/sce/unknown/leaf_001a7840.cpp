/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <xmmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tiling kernels, the inverse of FUN_001a93a0
 * (leaf_001a93a0.cpp): in two halves, four rows of 128 bytes at `src`,
 * `16 * pitch` bytes apart, read into thirty-two aligned 16-byte blocks at
 * `dst`, the block index's bits 0, 2 and 4 the column (16, 32 and 64 bytes)
 * and bits 1 and 3 the row; the second half four rows further. Its callers
 * are not traced. */
void FUN_001a7840(__m128 *dst, const u8 *src, u32 pitch) /* derived name */
{
    const u32 stride = 16 * pitch;
    for (int half = 0; half < 2; ++half) {
        const u8 *const row0 = src;
        const u8 *const row1 = src + stride;
        const u8 *const row2 = src + 2 * stride;
        const u8 *const row3 = src + 3 * stride;
        dst[0] = _mm_loadu_ps((const float *)(row0));
        dst[1] = _mm_loadu_ps((const float *)(row0 + 16));
        dst[2] = _mm_loadu_ps((const float *)(row1));
        dst[3] = _mm_loadu_ps((const float *)(row1 + 16));
        dst[4] = _mm_loadu_ps((const float *)(row0 + 32));
        dst[5] = _mm_loadu_ps((const float *)(row0 + 48));
        dst[6] = _mm_loadu_ps((const float *)(row1 + 32));
        dst[7] = _mm_loadu_ps((const float *)(row1 + 48));
        dst[16] = _mm_loadu_ps((const float *)(row0 + 64));
        dst[17] = _mm_loadu_ps((const float *)(row0 + 80));
        dst[18] = _mm_loadu_ps((const float *)(row1 + 64));
        dst[19] = _mm_loadu_ps((const float *)(row1 + 80));
        dst[20] = _mm_loadu_ps((const float *)(row0 + 96));
        dst[21] = _mm_loadu_ps((const float *)(row0 + 112));
        dst[22] = _mm_loadu_ps((const float *)(row1 + 96));
        dst[23] = _mm_loadu_ps((const float *)(row1 + 112));
        dst[8] = _mm_loadu_ps((const float *)(row2));
        dst[9] = _mm_loadu_ps((const float *)(row2 + 16));
        dst[10] = _mm_loadu_ps((const float *)(row3));
        dst[11] = _mm_loadu_ps((const float *)(row3 + 16));
        dst[12] = _mm_loadu_ps((const float *)(row2 + 32));
        dst[13] = _mm_loadu_ps((const float *)(row2 + 48));
        dst[14] = _mm_loadu_ps((const float *)(row3 + 32));
        dst[15] = _mm_loadu_ps((const float *)(row3 + 48));
        dst[24] = _mm_loadu_ps((const float *)(row2 + 64));
        dst[25] = _mm_loadu_ps((const float *)(row2 + 80));
        dst[26] = _mm_loadu_ps((const float *)(row3 + 64));
        dst[27] = _mm_loadu_ps((const float *)(row3 + 80));
        dst[28] = _mm_loadu_ps((const float *)(row2 + 96));
        dst[29] = _mm_loadu_ps((const float *)(row2 + 112));
        dst[30] = _mm_loadu_ps((const float *)(row3 + 96));
        dst[31] = _mm_loadu_ps((const float *)(row3 + 112));
        dst += 32;
        src += 4 * stride;
    }
}
