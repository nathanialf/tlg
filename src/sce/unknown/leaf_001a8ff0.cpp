/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <emmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tiling kernels, the inverse of FUN_001a74a0:
 * eight aligned 16-byte blocks at `src`, each with its middle 32-bit
 * elements swapped, are joined by halves in pairs (blocks 0 and 2, 1 and 3,
 * 4 and 6, 5 and 7) and stored as eight 16-byte rows at `dst`, `2 * pitch`
 * bytes apart. Its callers are not traced. */
// NONMATCHING: FUN_001a8ff0 (148 of 148 bytes, every instruction the base's): the base computes both rows of the
// first pair before its two stores and then each later pair's high row after its low row's store; this form
// computes both rows before the stores in every pair (the scheduler's order, not traced)
void FUN_001a8ff0(u8 *dst, const __m128i *src, u32 pitch) /* derived name */
{
    const __m128i block0 = _mm_shuffle_epi32(src[0], 0xd8);
    const __m128i block1 = _mm_shuffle_epi32(src[1], 0xd8);
    const __m128i block2 = _mm_shuffle_epi32(src[2], 0xd8);
    const __m128i block3 = _mm_shuffle_epi32(src[3], 0xd8);
    const __m128i block4 = _mm_shuffle_epi32(src[4], 0xd8);
    const __m128i block5 = _mm_shuffle_epi32(src[5], 0xd8);
    const __m128i block6 = _mm_shuffle_epi32(src[6], 0xd8);
    const __m128i block7 = _mm_shuffle_epi32(src[7], 0xd8);
    const __m128i row0 = _mm_unpacklo_epi64(block0, block2);
    const __m128i row1 = _mm_unpackhi_epi64(block0, block2);
    _mm_storeu_si128((__m128i *)(dst + 0 * pitch), row0);
    _mm_storeu_si128((__m128i *)(dst + 2 * pitch), row1);
    const __m128i row2 = _mm_unpacklo_epi64(block1, block3);
    const __m128i row3 = _mm_unpackhi_epi64(block1, block3);
    _mm_storeu_si128((__m128i *)(dst + 4 * pitch), row2);
    _mm_storeu_si128((__m128i *)(dst + 6 * pitch), row3);
    const __m128i row4 = _mm_unpacklo_epi64(block4, block6);
    const __m128i row5 = _mm_unpackhi_epi64(block4, block6);
    _mm_storeu_si128((__m128i *)(dst + 8 * pitch), row4);
    _mm_storeu_si128((__m128i *)(dst + 10 * pitch), row5);
    const __m128i row6 = _mm_unpacklo_epi64(block5, block7);
    const __m128i row7 = _mm_unpackhi_epi64(block5, block7);
    _mm_storeu_si128((__m128i *)(dst + 12 * pitch), row6);
    _mm_storeu_si128((__m128i *)(dst + 14 * pitch), row7);
}
