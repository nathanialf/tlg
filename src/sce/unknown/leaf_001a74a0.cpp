/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <emmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tiling kernels: eight 16-byte rows read from
 * `src`, `2 * pitch` bytes apart, are interleaved by 32-bit elements in
 * pairs (rows 0 and 1, 2 and 3, 4 and 5, 6 and 7) and stored as eight
 * aligned 16-byte blocks at `out`, the low halves of a group of four rows
 * before the high halves. Its callers are not traced. */
void FUN_001a74a0(__m128i *out, const u8 *src, u32 pitch) /* derived name */
{
    const __m128i row0 = _mm_loadu_si128((const __m128i *)(src + 0 * pitch));
    const __m128i row1 = _mm_loadu_si128((const __m128i *)(src + 2 * pitch));
    const __m128i row2 = _mm_loadu_si128((const __m128i *)(src + 4 * pitch));
    const __m128i row3 = _mm_loadu_si128((const __m128i *)(src + 6 * pitch));
    const __m128i row4 = _mm_loadu_si128((const __m128i *)(src + 8 * pitch));
    const __m128i row5 = _mm_loadu_si128((const __m128i *)(src + 10 * pitch));
    const __m128i row6 = _mm_loadu_si128((const __m128i *)(src + 12 * pitch));
    const __m128i row7 = _mm_loadu_si128((const __m128i *)(src + 14 * pitch));
    out[0] = _mm_unpacklo_epi32(row0, row1);
    out[1] = _mm_unpacklo_epi32(row2, row3);
    out[2] = _mm_unpackhi_epi32(row0, row1);
    out[3] = _mm_unpackhi_epi32(row2, row3);
    out[4] = _mm_unpacklo_epi32(row4, row5);
    out[5] = _mm_unpacklo_epi32(row6, row7);
    out[6] = _mm_unpackhi_epi32(row4, row5);
    out[7] = _mm_unpackhi_epi32(row6, row7);
}
