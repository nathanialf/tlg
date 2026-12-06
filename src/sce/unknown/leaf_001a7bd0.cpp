/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <emmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tiling kernels: two bands of four 8-byte rows
 * each, the rows `pitch` bytes apart and the bands `4 * pitch`, are read
 * at four places `step` bytes apart, interleaved by 16-bit elements in
 * pairs of rows and joined by halves, and stored as eight aligned 16-byte
 * blocks a band at `out`. Its callers are not traced. */
void FUN_001a7bd0(__m128i *out, const u8 *src, u32 pitch, u32 step) /* derived name */
{
    const u32 stride = 4 * pitch;
    u32 bands = 2;
    do {
        const __m128i a0 = _mm_loadl_epi64((const __m128i *)(src + 0 * step + 0 * pitch));
        const __m128i a1 = _mm_loadl_epi64((const __m128i *)(src + 0 * step + 1 * pitch));
        const __m128i a2 = _mm_loadl_epi64((const __m128i *)(src + 0 * step + 2 * pitch));
        const __m128i a3 = _mm_loadl_epi64((const __m128i *)(src + 0 * step + 3 * pitch));
        const __m128i b0 = _mm_loadl_epi64((const __m128i *)(src + 1 * step + 0 * pitch));
        const __m128i b1 = _mm_loadl_epi64((const __m128i *)(src + 1 * step + 1 * pitch));
        const __m128i b2 = _mm_loadl_epi64((const __m128i *)(src + 1 * step + 2 * pitch));
        const __m128i b3 = _mm_loadl_epi64((const __m128i *)(src + 1 * step + 3 * pitch));
        const __m128i c0 = _mm_loadl_epi64((const __m128i *)(src + 2 * step + 0 * pitch));
        const __m128i c1 = _mm_loadl_epi64((const __m128i *)(src + 2 * step + 1 * pitch));
        const __m128i c2 = _mm_loadl_epi64((const __m128i *)(src + 2 * step + 2 * pitch));
        const __m128i c3 = _mm_loadl_epi64((const __m128i *)(src + 2 * step + 3 * pitch));
        const __m128i d0 = _mm_loadl_epi64((const __m128i *)(src + 3 * step + 0 * pitch));
        const __m128i d1 = _mm_loadl_epi64((const __m128i *)(src + 3 * step + 1 * pitch));
        const __m128i d2 = _mm_loadl_epi64((const __m128i *)(src + 3 * step + 2 * pitch));
        const __m128i d3 = _mm_loadl_epi64((const __m128i *)(src + 3 * step + 3 * pitch));
        const __m128i a01 = _mm_unpacklo_epi16(a0, a1);
        const __m128i a23 = _mm_unpacklo_epi16(a2, a3);
        const __m128i b01 = _mm_unpacklo_epi16(b0, b1);
        const __m128i b23 = _mm_unpacklo_epi16(b2, b3);
        const __m128i c01 = _mm_unpacklo_epi16(c0, c1);
        const __m128i c23 = _mm_unpacklo_epi16(c2, c3);
        const __m128i d01 = _mm_unpacklo_epi16(d0, d1);
        const __m128i d23 = _mm_unpacklo_epi16(d2, d3);
        out[0] = _mm_unpacklo_epi64(a01, a23);
        out[1] = _mm_unpacklo_epi64(b01, b23);
        out[2] = _mm_unpacklo_epi64(c01, c23);
        out[3] = _mm_unpacklo_epi64(d01, d23);
        out[4] = _mm_unpackhi_epi64(a01, a23);
        out[5] = _mm_unpackhi_epi64(b01, b23);
        out[6] = _mm_unpackhi_epi64(c01, c23);
        out[7] = _mm_unpackhi_epi64(d01, d23);
        out += 8;
        src += stride;
    } while (--bands != 0);
}
