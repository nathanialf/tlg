/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <emmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tiling kernels, two bands: eight aligned
 * 16-byte blocks at `src` have the middle two of each four 16-bit elements
 * exchanged, are interleaved by 32-bit elements in pairs (blocks 0 and 4,
 * 1 and 5, 2 and 6, 3 and 7) and stored as 8-byte rows at four places
 * `step` bytes apart, four rows `pitch` bytes apart at each; the next band
 * `4 * pitch` bytes further. Its callers are not traced. */
void FUN_001a9730(u8 *dst, const __m128i *src, u32 pitch, u32 step) /* derived name */
{
    const u32 stride = 4 * pitch;
    u32 bands = 2;
    do {
        const __m128i block0 = _mm_shufflehi_epi16(_mm_shufflelo_epi16(src[0], 0xd8), 0xd8);
        const __m128i block1 = _mm_shufflehi_epi16(_mm_shufflelo_epi16(src[1], 0xd8), 0xd8);
        const __m128i block2 = _mm_shufflehi_epi16(_mm_shufflelo_epi16(src[2], 0xd8), 0xd8);
        const __m128i block3 = _mm_shufflehi_epi16(_mm_shufflelo_epi16(src[3], 0xd8), 0xd8);
        const __m128i block4 = _mm_shufflehi_epi16(_mm_shufflelo_epi16(src[4], 0xd8), 0xd8);
        const __m128i block5 = _mm_shufflehi_epi16(_mm_shufflelo_epi16(src[5], 0xd8), 0xd8);
        const __m128i block6 = _mm_shufflehi_epi16(_mm_shufflelo_epi16(src[6], 0xd8), 0xd8);
        const __m128i block7 = _mm_shufflehi_epi16(_mm_shufflelo_epi16(src[7], 0xd8), 0xd8);
        const __m128i low0 = _mm_unpacklo_epi32(block0, block4);
        const __m128i high0 = _mm_unpackhi_epi32(block0, block4);
        const __m128i low1 = _mm_unpacklo_epi32(block1, block5);
        const __m128i high1 = _mm_unpackhi_epi32(block1, block5);
        const __m128i low2 = _mm_unpacklo_epi32(block2, block6);
        const __m128i high2 = _mm_unpackhi_epi32(block2, block6);
        const __m128i low3 = _mm_unpacklo_epi32(block3, block7);
        const __m128i high3 = _mm_unpackhi_epi32(block3, block7);
        _mm_storel_epi64((__m128i *)(dst + 0 * step + 0 * pitch), low0);
        _mm_storel_epi64((__m128i *)(dst + 0 * step + 1 * pitch), _mm_shuffle_epi32(low0, 0x4e));
        _mm_storel_epi64((__m128i *)(dst + 0 * step + 2 * pitch), high0);
        _mm_storel_epi64((__m128i *)(dst + 0 * step + 3 * pitch), _mm_shuffle_epi32(high0, 0x4e));
        _mm_storel_epi64((__m128i *)(dst + 1 * step + 0 * pitch), low1);
        _mm_storel_epi64((__m128i *)(dst + 1 * step + 1 * pitch), _mm_shuffle_epi32(low1, 0x4e));
        _mm_storel_epi64((__m128i *)(dst + 1 * step + 2 * pitch), high1);
        _mm_storel_epi64((__m128i *)(dst + 1 * step + 3 * pitch), _mm_shuffle_epi32(high1, 0x4e));
        _mm_storel_epi64((__m128i *)(dst + 2 * step + 0 * pitch), low2);
        _mm_storel_epi64((__m128i *)(dst + 2 * step + 1 * pitch), _mm_shuffle_epi32(low2, 0x4e));
        _mm_storel_epi64((__m128i *)(dst + 2 * step + 2 * pitch), high2);
        _mm_storel_epi64((__m128i *)(dst + 2 * step + 3 * pitch), _mm_shuffle_epi32(high2, 0x4e));
        _mm_storel_epi64((__m128i *)(dst + 3 * step + 0 * pitch), low3);
        _mm_storel_epi64((__m128i *)(dst + 3 * step + 1 * pitch), _mm_shuffle_epi32(low3, 0x4e));
        _mm_storel_epi64((__m128i *)(dst + 3 * step + 2 * pitch), high3);
        _mm_storel_epi64((__m128i *)(dst + 3 * step + 3 * pitch), _mm_shuffle_epi32(high3, 0x4e));
        src += 8;
        dst += stride;
    } while (--bands != 0);
}
