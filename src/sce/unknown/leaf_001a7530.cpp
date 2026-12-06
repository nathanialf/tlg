/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <emmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tiling kernels, FUN_001a74a0's sibling for
 * 64-bit elements: eight 32-byte rows read from `src`, `4 * pitch` bytes
 * apart, are joined by halves in pairs (rows 0 and 1, 2 and 3, 4 and 5,
 * 6 and 7), each row's first 16 bytes before its second, and stored as
 * sixteen aligned 16-byte blocks at `out`. Its callers are not traced. */
void FUN_001a7530(__m128i *out, const u8 *src, u32 pitch) /* derived name */
{
    const u32 stride = 4 * pitch;
    const __m128i row0a = _mm_loadu_si128((const __m128i *)(src + 0 * stride));
    const __m128i row0b = _mm_loadu_si128((const __m128i *)(src + 0 * stride + 16));
    const __m128i row1a = _mm_loadu_si128((const __m128i *)(src + 1 * stride));
    const __m128i row1b = _mm_loadu_si128((const __m128i *)(src + 1 * stride + 16));
    const __m128i row2a = _mm_loadu_si128((const __m128i *)(src + 2 * stride));
    const __m128i row2b = _mm_loadu_si128((const __m128i *)(src + 2 * stride + 16));
    const __m128i row3a = _mm_loadu_si128((const __m128i *)(src + 3 * stride));
    const __m128i row3b = _mm_loadu_si128((const __m128i *)(src + 3 * stride + 16));
    const __m128i row4a = _mm_loadu_si128((const __m128i *)(src + 4 * stride));
    const __m128i row4b = _mm_loadu_si128((const __m128i *)(src + 4 * stride + 16));
    const __m128i row5a = _mm_loadu_si128((const __m128i *)(src + 5 * stride));
    const __m128i row5b = _mm_loadu_si128((const __m128i *)(src + 5 * stride + 16));
    const __m128i row6a = _mm_loadu_si128((const __m128i *)(src + 6 * stride));
    const __m128i row6b = _mm_loadu_si128((const __m128i *)(src + 6 * stride + 16));
    const __m128i row7a = _mm_loadu_si128((const __m128i *)(src + 7 * stride));
    const __m128i row7b = _mm_loadu_si128((const __m128i *)(src + 7 * stride + 16));
    out[0] = _mm_unpacklo_epi64(row0a, row1a);
    out[1] = _mm_unpackhi_epi64(row0a, row1a);
    out[2] = _mm_unpacklo_epi64(row2a, row3a);
    out[3] = _mm_unpackhi_epi64(row2a, row3a);
    out[4] = _mm_unpacklo_epi64(row0b, row1b);
    out[5] = _mm_unpackhi_epi64(row0b, row1b);
    out[6] = _mm_unpacklo_epi64(row2b, row3b);
    out[7] = _mm_unpackhi_epi64(row2b, row3b);
    out[8] = _mm_unpacklo_epi64(row4a, row5a);
    out[9] = _mm_unpackhi_epi64(row4a, row5a);
    out[10] = _mm_unpacklo_epi64(row6a, row7a);
    out[11] = _mm_unpackhi_epi64(row6a, row7a);
    out[12] = _mm_unpacklo_epi64(row4b, row5b);
    out[13] = _mm_unpackhi_epi64(row4b, row5b);
    out[14] = _mm_unpacklo_epi64(row6b, row7b);
    out[15] = _mm_unpackhi_epi64(row6b, row7b);
}
