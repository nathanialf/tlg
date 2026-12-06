/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <emmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tiling kernels, the inverse of FUN_001a7670:
 * two bands of sixteen aligned 16-byte blocks at `src` are stored as four
 * 64-byte rows at `dst`, `8 * pitch` bytes apart, the next band `32 *
 * pitch` bytes further. Its callers are not traced. */
void FUN_001a91d0(u8 *dst, const __m128i *src, u32 pitch) /* derived name */
{
    const u32 rows = 8 * pitch;
    u32 bands = 2;
    do {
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
        _mm_storeu_si128((__m128i *)(dst), block0);
        _mm_storeu_si128((__m128i *)(dst + 16), block2);
        _mm_storeu_si128((__m128i *)(dst + 32), block8);
        _mm_storeu_si128((__m128i *)(dst + 48), block10);
        _mm_storeu_si128((__m128i *)(dst + rows), block1);
        _mm_storeu_si128((__m128i *)(dst + rows + 16), block3);
        _mm_storeu_si128((__m128i *)(dst + rows + 32), block9);
        _mm_storeu_si128((__m128i *)(dst + rows + 48), block11);
        _mm_storeu_si128((__m128i *)(dst + 2 * rows), block4);
        _mm_storeu_si128((__m128i *)(dst + 2 * rows + 16), block6);
        _mm_storeu_si128((__m128i *)(dst + 2 * rows + 32), block12);
        _mm_storeu_si128((__m128i *)(dst + 2 * rows + 48), block14);
        _mm_storeu_si128((__m128i *)(dst + 3 * rows), block5);
        _mm_storeu_si128((__m128i *)(dst + 3 * rows + 16), block7);
        _mm_storeu_si128((__m128i *)(dst + 3 * rows + 32), block13);
        _mm_storeu_si128((__m128i *)(dst + 3 * rows + 48), block15);
        src += 16;
        dst += 4 * rows;
    } while (--bands != 0);
}
