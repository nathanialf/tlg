/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <emmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tiling kernels, two bands of two groups: four
 * 16-byte rows `2 * pitch` bytes apart are read at two places `2 * step`
 * bytes apart, interleaved by 32-bit elements in pairs of rows and stored
 * as aligned 16-byte blocks at `out`, the low halves of a group before the
 * high halves eight blocks on; the second group `4 * step` bytes on, the
 * next band `8 * pitch` bytes further. Its callers are not traced. */
void FUN_001a7d50(__m128i *out, const u8 *src, u32 pitch, u32 step) /* derived name */
{
    const u32 rows = 2 * pitch;
    const u32 columns = 2 * step;
    u32 bands = 2;
    do {
        const __m128i row00 = _mm_loadu_si128((const __m128i *)(src));
        const __m128i row01 = _mm_loadu_si128((const __m128i *)(src + rows));
        const __m128i row02 = _mm_loadu_si128((const __m128i *)(src + 2 * rows));
        const __m128i row03 = _mm_loadu_si128((const __m128i *)(src + 3 * rows));
        const __m128i row04 = _mm_loadu_si128((const __m128i *)(src + columns));
        const __m128i row05 = _mm_loadu_si128((const __m128i *)(src + columns + rows));
        const __m128i row06 = _mm_loadu_si128((const __m128i *)(src + columns + 2 * rows));
        const __m128i row07 = _mm_loadu_si128((const __m128i *)(src + columns + 3 * rows));
        out[0] = _mm_unpacklo_epi32(row00, row01);
        out[1] = _mm_unpacklo_epi32(row02, row03);
        out[2] = _mm_unpacklo_epi32(row04, row05);
        out[3] = _mm_unpacklo_epi32(row06, row07);
        out[8] = _mm_unpackhi_epi32(row00, row01);
        out[9] = _mm_unpackhi_epi32(row02, row03);
        out[10] = _mm_unpackhi_epi32(row04, row05);
        out[11] = _mm_unpackhi_epi32(row06, row07);
        const __m128i row10 = _mm_loadu_si128((const __m128i *)(src + 2 * columns));
        const __m128i row11 = _mm_loadu_si128((const __m128i *)(src + 2 * columns + rows));
        const __m128i row12 = _mm_loadu_si128((const __m128i *)(src + 2 * columns + 2 * rows));
        const __m128i row13 = _mm_loadu_si128((const __m128i *)(src + 2 * columns + 3 * rows));
        const __m128i row14 = _mm_loadu_si128((const __m128i *)(src + 3 * columns));
        const __m128i row15 = _mm_loadu_si128((const __m128i *)(src + 3 * columns + rows));
        const __m128i row16 = _mm_loadu_si128((const __m128i *)(src + 3 * columns + 2 * rows));
        const __m128i row17 = _mm_loadu_si128((const __m128i *)(src + 3 * columns + 3 * rows));
        out[4] = _mm_unpacklo_epi32(row10, row11);
        out[5] = _mm_unpacklo_epi32(row12, row13);
        out[6] = _mm_unpacklo_epi32(row14, row15);
        out[7] = _mm_unpacklo_epi32(row16, row17);
        out[12] = _mm_unpackhi_epi32(row10, row11);
        out[13] = _mm_unpackhi_epi32(row12, row13);
        out[14] = _mm_unpackhi_epi32(row14, row15);
        out[15] = _mm_unpackhi_epi32(row16, row17);
        out += 16;
        src += 4 * rows;
    } while (--bands != 0);
}
