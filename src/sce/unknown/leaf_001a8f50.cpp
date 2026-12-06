/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <tmmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tiling kernels, the inverse of FUN_001a7410:
 * four aligned 16-byte blocks at `src` are interleaved by 16-bit elements
 * in pairs, each result's 16-bit elements regrouped (even pairs, then odd)
 * and stored as two 8-byte rows at `dst`, eight rows `pitch` bytes apart.
 * Its callers are not traced. */
void FUN_001a8f50(u8 *dst, const __m128i *src, u32 pitch) /* derived name */
{
    const __m128i order = _mm_setr_epi8(0, 1, 8, 9, 2, 3, 10, 11, 4, 5, 12, 13, 6, 7, 14, 15);
    const __m128i rows01 = _mm_shuffle_epi8(_mm_unpacklo_epi16(src[0], src[1]), order);
    const __m128i rows23 = _mm_shuffle_epi8(_mm_unpackhi_epi16(src[0], src[1]), order);
    const __m128i rows45 = _mm_shuffle_epi8(_mm_unpacklo_epi16(src[2], src[3]), order);
    const __m128i rows67 = _mm_shuffle_epi8(_mm_unpackhi_epi16(src[2], src[3]), order);
    _mm_storel_epi64((__m128i *)(dst + 0 * pitch), rows01);
    _mm_storel_epi64((__m128i *)(dst + 1 * pitch), _mm_shuffle_epi32(rows01, 0x4e));
    _mm_storel_epi64((__m128i *)(dst + 2 * pitch), rows23);
    _mm_storel_epi64((__m128i *)(dst + 3 * pitch), _mm_shuffle_epi32(rows23, 0x4e));
    _mm_storel_epi64((__m128i *)(dst + 4 * pitch), rows45);
    _mm_storel_epi64((__m128i *)(dst + 5 * pitch), _mm_shuffle_epi32(rows45, 0x4e));
    _mm_storel_epi64((__m128i *)(dst + 6 * pitch), rows67);
    _mm_storel_epi64((__m128i *)(dst + 7 * pitch), _mm_shuffle_epi32(rows67, 0x4e));
}
