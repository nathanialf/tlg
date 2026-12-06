/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <emmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tiling kernels, two bands: sixteen aligned
 * 16-byte blocks at `src` have their middle two 32-bit elements exchanged,
 * are joined by halves in pairs (blocks k and k + 8) and stored as 16-byte
 * rows at four places `2 * step` bytes apart, four rows `2 * pitch` bytes
 * apart at each; the next band `8 * pitch` bytes further. Its callers are
 * not traced. */
// NONMATCHING: 487 bytes = 487; the loop-invariant offsets are formed step first (2s, 2p, 8p) where the
// base forms 8p, 2p, 4p, then the step's, and the spills differ; the same with the offsets written out
void FUN_001a98e0(u8 *dst, const __m128i *src, u32 pitch, u32 step) /* derived name */
{
    const u32 rows = 2 * pitch;
    const u32 columns = 2 * step;
    u32 bands = 2;
    do {
        const __m128i a0 = _mm_shuffle_epi32(src[0], 0xd8);
        const __m128i a1 = _mm_shuffle_epi32(src[1], 0xd8);
        const __m128i a2 = _mm_shuffle_epi32(src[2], 0xd8);
        const __m128i a3 = _mm_shuffle_epi32(src[3], 0xd8);
        const __m128i b0 = _mm_shuffle_epi32(src[8], 0xd8);
        const __m128i b1 = _mm_shuffle_epi32(src[9], 0xd8);
        const __m128i b2 = _mm_shuffle_epi32(src[10], 0xd8);
        const __m128i b3 = _mm_shuffle_epi32(src[11], 0xd8);
        _mm_storeu_si128((__m128i *)(dst), _mm_unpacklo_epi64(a0, b0));
        _mm_storeu_si128((__m128i *)(dst + rows), _mm_unpackhi_epi64(a0, b0));
        _mm_storeu_si128((__m128i *)(dst + 2 * rows), _mm_unpacklo_epi64(a1, b1));
        _mm_storeu_si128((__m128i *)(dst + 3 * rows), _mm_unpackhi_epi64(a1, b1));
        _mm_storeu_si128((__m128i *)(dst + columns), _mm_unpacklo_epi64(a2, b2));
        _mm_storeu_si128((__m128i *)(dst + columns + rows), _mm_unpackhi_epi64(a2, b2));
        _mm_storeu_si128((__m128i *)(dst + columns + 2 * rows), _mm_unpacklo_epi64(a3, b3));
        _mm_storeu_si128((__m128i *)(dst + columns + 3 * rows), _mm_unpackhi_epi64(a3, b3));
        const __m128i a4 = _mm_shuffle_epi32(src[4], 0xd8);
        const __m128i a5 = _mm_shuffle_epi32(src[5], 0xd8);
        const __m128i a6 = _mm_shuffle_epi32(src[6], 0xd8);
        const __m128i a7 = _mm_shuffle_epi32(src[7], 0xd8);
        const __m128i b4 = _mm_shuffle_epi32(src[12], 0xd8);
        const __m128i b5 = _mm_shuffle_epi32(src[13], 0xd8);
        const __m128i b6 = _mm_shuffle_epi32(src[14], 0xd8);
        const __m128i b7 = _mm_shuffle_epi32(src[15], 0xd8);
        _mm_storeu_si128((__m128i *)(dst + 2 * columns), _mm_unpacklo_epi64(a4, b4));
        _mm_storeu_si128((__m128i *)(dst + 2 * columns + rows), _mm_unpackhi_epi64(a4, b4));
        _mm_storeu_si128((__m128i *)(dst + 2 * columns + 2 * rows), _mm_unpacklo_epi64(a5, b5));
        _mm_storeu_si128((__m128i *)(dst + 2 * columns + 3 * rows), _mm_unpackhi_epi64(a5, b5));
        _mm_storeu_si128((__m128i *)(dst + 3 * columns), _mm_unpacklo_epi64(a6, b6));
        _mm_storeu_si128((__m128i *)(dst + 3 * columns + rows), _mm_unpackhi_epi64(a6, b6));
        _mm_storeu_si128((__m128i *)(dst + 3 * columns + 2 * rows), _mm_unpacklo_epi64(a7, b7));
        _mm_storeu_si128((__m128i *)(dst + 3 * columns + 3 * rows), _mm_unpackhi_epi64(a7, b7));
        src += 16;
        dst += 4 * rows;
    } while (--bands != 0);
}
