/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <emmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tiling kernels, two bands: four 64-byte rows
 * read from `src`, `8 * pitch` bytes apart, are stored as sixteen aligned
 * 16-byte blocks at `out`, the first two blocks of rows 0 and 1, then of
 * rows 2 and 3, alternating, before their last two; the next band
 * `32 * pitch` bytes further. Its callers are not traced. */
void FUN_001a7670(__m128i *out, const u8 *src, u32 pitch) /* derived name */
{
    const u32 rows = 8 * pitch;
    u32 bands = 2;
    do {
        const __m128i row0block0 = _mm_loadu_si128((const __m128i *)(src));
        const __m128i row0block1 = _mm_loadu_si128((const __m128i *)(src + 16));
        const __m128i row0block2 = _mm_loadu_si128((const __m128i *)(src + 32));
        const __m128i row0block3 = _mm_loadu_si128((const __m128i *)(src + 48));
        const __m128i row1block0 = _mm_loadu_si128((const __m128i *)(src + rows));
        const __m128i row1block1 = _mm_loadu_si128((const __m128i *)(src + rows + 16));
        const __m128i row1block2 = _mm_loadu_si128((const __m128i *)(src + rows + 32));
        const __m128i row1block3 = _mm_loadu_si128((const __m128i *)(src + rows + 48));
        const __m128i row2block0 = _mm_loadu_si128((const __m128i *)(src + 2 * rows));
        const __m128i row2block1 = _mm_loadu_si128((const __m128i *)(src + 2 * rows + 16));
        const __m128i row2block2 = _mm_loadu_si128((const __m128i *)(src + 2 * rows + 32));
        const __m128i row2block3 = _mm_loadu_si128((const __m128i *)(src + 2 * rows + 48));
        const __m128i row3block0 = _mm_loadu_si128((const __m128i *)(src + 3 * rows));
        const __m128i row3block1 = _mm_loadu_si128((const __m128i *)(src + 3 * rows + 16));
        const __m128i row3block2 = _mm_loadu_si128((const __m128i *)(src + 3 * rows + 32));
        const __m128i row3block3 = _mm_loadu_si128((const __m128i *)(src + 3 * rows + 48));
        out[0] = row0block0;
        out[1] = row1block0;
        out[2] = row0block1;
        out[3] = row1block1;
        out[4] = row2block0;
        out[5] = row3block0;
        out[6] = row2block1;
        out[7] = row3block1;
        out[8] = row0block2;
        out[9] = row1block2;
        out[10] = row0block3;
        out[11] = row1block3;
        out[12] = row2block2;
        out[13] = row3block2;
        out[14] = row2block3;
        out[15] = row3block3;
        out += 16;
        src += 4 * rows;
    } while (--bands != 0);
}
