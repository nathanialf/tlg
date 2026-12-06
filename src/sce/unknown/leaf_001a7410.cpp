/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <emmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tiling kernels, FUN_001a74a0's sibling: eight
 * 8-byte rows read from `src`, `pitch` bytes apart, joined two to a
 * register, interleaved by 32-bit and then by 16-bit elements, and stored
 * as four aligned 16-byte blocks at `out`. Its callers are not traced. */
void FUN_001a7410(__m128i *out, const u8 *src, u32 pitch) /* derived name */
{
    const __m128i row0 = _mm_loadl_epi64((const __m128i *)(src + 0 * pitch));
    const __m128i row1 = _mm_loadl_epi64((const __m128i *)(src + 1 * pitch));
    const __m128i row2 = _mm_loadl_epi64((const __m128i *)(src + 2 * pitch));
    const __m128i row3 = _mm_loadl_epi64((const __m128i *)(src + 3 * pitch));
    const __m128i row4 = _mm_loadl_epi64((const __m128i *)(src + 4 * pitch));
    const __m128i row5 = _mm_loadl_epi64((const __m128i *)(src + 5 * pitch));
    const __m128i row6 = _mm_loadl_epi64((const __m128i *)(src + 6 * pitch));
    const __m128i row7 = _mm_loadl_epi64((const __m128i *)(src + 7 * pitch));
    const __m128i rows01 = _mm_unpacklo_epi64(row0, row1);
    const __m128i rows23 = _mm_unpacklo_epi64(row2, row3);
    const __m128i rows45 = _mm_unpacklo_epi64(row4, row5);
    const __m128i rows67 = _mm_unpacklo_epi64(row6, row7);
    const __m128i low0 = _mm_unpacklo_epi32(rows01, rows23);
    const __m128i high0 = _mm_unpackhi_epi32(rows01, rows23);
    const __m128i low1 = _mm_unpacklo_epi32(rows45, rows67);
    const __m128i high1 = _mm_unpackhi_epi32(rows45, rows67);
    out[0] = _mm_unpacklo_epi16(low0, high0);
    out[1] = _mm_unpackhi_epi16(low0, high0);
    out[2] = _mm_unpacklo_epi16(low1, high1);
    out[3] = _mm_unpackhi_epi16(low1, high1);
}
