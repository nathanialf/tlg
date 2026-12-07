/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <xmmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tiling kernels (as leaf_001a9730.cpp's), a
 * plain copy in two halves: each half's thirty-two aligned 16-byte blocks
 * at `src` stored as four rows of 128 bytes, `16 * pitch` bytes apart. The
 * blocks go two by two, a pair to the first row of a pair of rows and the
 * next to the second, the block index's bits 0, 2 and 4 the column (16,
 * 32 and 64 bytes) and bits 1 and 3 the row; the second half four rows
 * further. Its callers are not traced. */
void FUN_001a93a0(u8 *dst, const __m128 *src, u32 pitch) /* derived name */
{
    const u32 stride = 16 * pitch;
    for (int half = 0; half < 2; ++half) {
        u8 *const row0 = dst;
        u8 *const row1 = dst + stride;
        u8 *const row2 = dst + 2 * stride;
        u8 *const row3 = dst + 3 * stride;
        _mm_storeu_ps((float *)(row0), src[0]);
        _mm_storeu_ps((float *)(row0 + 16), src[1]);
        _mm_storeu_ps((float *)(row1), src[2]);
        _mm_storeu_ps((float *)(row1 + 16), src[3]);
        _mm_storeu_ps((float *)(row0 + 32), src[4]);
        _mm_storeu_ps((float *)(row0 + 48), src[5]);
        _mm_storeu_ps((float *)(row1 + 32), src[6]);
        _mm_storeu_ps((float *)(row1 + 48), src[7]);
        _mm_storeu_ps((float *)(row0 + 64), src[16]);
        _mm_storeu_ps((float *)(row0 + 80), src[17]);
        _mm_storeu_ps((float *)(row1 + 64), src[18]);
        _mm_storeu_ps((float *)(row1 + 80), src[19]);
        _mm_storeu_ps((float *)(row0 + 96), src[20]);
        _mm_storeu_ps((float *)(row0 + 112), src[21]);
        _mm_storeu_ps((float *)(row1 + 96), src[22]);
        _mm_storeu_ps((float *)(row1 + 112), src[23]);
        _mm_storeu_ps((float *)(row2), src[8]);
        _mm_storeu_ps((float *)(row2 + 16), src[9]);
        _mm_storeu_ps((float *)(row3), src[10]);
        _mm_storeu_ps((float *)(row3 + 16), src[11]);
        _mm_storeu_ps((float *)(row2 + 32), src[12]);
        _mm_storeu_ps((float *)(row2 + 48), src[13]);
        _mm_storeu_ps((float *)(row3 + 32), src[14]);
        _mm_storeu_ps((float *)(row3 + 48), src[15]);
        _mm_storeu_ps((float *)(row2 + 64), src[24]);
        _mm_storeu_ps((float *)(row2 + 80), src[25]);
        _mm_storeu_ps((float *)(row3 + 64), src[26]);
        _mm_storeu_ps((float *)(row3 + 80), src[27]);
        _mm_storeu_ps((float *)(row2 + 96), src[28]);
        _mm_storeu_ps((float *)(row2 + 112), src[29]);
        _mm_storeu_ps((float *)(row3 + 96), src[30]);
        _mm_storeu_ps((float *)(row3 + 112), src[31]);
        src += 32;
        dst += 4 * stride;
    }
}
