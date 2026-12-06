/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <emmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tiling kernels, the inverse of FUN_001a7530:
 * sixteen aligned 16-byte blocks at `src` are joined by halves in pairs
 * and stored as eight 32-byte rows at `dst`, `4 * pitch` bytes apart. Its
 * callers are not traced. */
void FUN_001a9090(u8 *dst, const __m128i *src, u32 pitch) /* derived name */
{
    const u32 stride = 4 * pitch;
    const __m128i block0 = src[0];
    const __m128i block1 = src[1];
    const __m128i block2 = src[2];
    const __m128i block3 = src[3];
    const __m128i block4 = src[4];
    const __m128i block5 = src[5];
    const __m128i block6 = src[6];
    const __m128i block7 = src[7];
    const __m128i block8 = src[8];
    const __m128i block9 = src[9];
    const __m128i block10 = src[10];
    const __m128i block11 = src[11];
    const __m128i block12 = src[12];
    const __m128i block13 = src[13];
    const __m128i block14 = src[14];
    const __m128i block15 = src[15];
    _mm_storeu_si128((__m128i *)(dst + 0 * stride), _mm_unpacklo_epi64(block0, block1));
    _mm_storeu_si128((__m128i *)(dst + 0 * stride + 16), _mm_unpacklo_epi64(block4, block5));
    _mm_storeu_si128((__m128i *)(dst + 1 * stride), _mm_unpackhi_epi64(block0, block1));
    _mm_storeu_si128((__m128i *)(dst + 1 * stride + 16), _mm_unpackhi_epi64(block4, block5));
    _mm_storeu_si128((__m128i *)(dst + 2 * stride), _mm_unpacklo_epi64(block2, block3));
    _mm_storeu_si128((__m128i *)(dst + 2 * stride + 16), _mm_unpacklo_epi64(block6, block7));
    _mm_storeu_si128((__m128i *)(dst + 3 * stride), _mm_unpackhi_epi64(block2, block3));
    _mm_storeu_si128((__m128i *)(dst + 3 * stride + 16), _mm_unpackhi_epi64(block6, block7));
    _mm_storeu_si128((__m128i *)(dst + 4 * stride), _mm_unpacklo_epi64(block8, block9));
    _mm_storeu_si128((__m128i *)(dst + 4 * stride + 16), _mm_unpacklo_epi64(block12, block13));
    _mm_storeu_si128((__m128i *)(dst + 5 * stride), _mm_unpackhi_epi64(block8, block9));
    _mm_storeu_si128((__m128i *)(dst + 5 * stride + 16), _mm_unpackhi_epi64(block12, block13));
    _mm_storeu_si128((__m128i *)(dst + 6 * stride), _mm_unpacklo_epi64(block10, block11));
    _mm_storeu_si128((__m128i *)(dst + 6 * stride + 16), _mm_unpacklo_epi64(block14, block15));
    _mm_storeu_si128((__m128i *)(dst + 7 * stride), _mm_unpackhi_epi64(block10, block11));
    _mm_storeu_si128((__m128i *)(dst + 7 * stride + 16), _mm_unpackhi_epi64(block14, block15));
}
