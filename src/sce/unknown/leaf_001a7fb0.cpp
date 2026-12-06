/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <emmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tiling kernels, two bands of four groups: in
 * each group two 32-byte rows `4 * pitch` bytes apart are read at two
 * places `4 * step` bytes apart, joined by halves in pairs of rows and
 * stored as aligned 16-byte blocks at `out`, the first 16 bytes' blocks
 * before the second's sixteen blocks on; the groups by two rows, then by
 * two places, the next band `16 * pitch` bytes further. Its callers are
 * not traced. */
// NONMATCHING: 806 bytes against 819; the loop-invariant offsets (LSR's, the +16 folded into them) are
// formed step first and fewer are kept, where the base forms 4p, 4s, 8p, 8s first and spills five
void FUN_001a7fb0(__m128i *out, const u8 *src, u32 pitch, u32 step) /* derived name */
{
    const u32 rows = 4 * pitch;
    const u32 columns = 4 * step;
    u32 bands = 2;
    do {
        const __m128i x00 = _mm_loadu_si128((const __m128i *)(src));
        const __m128i x10 = _mm_loadu_si128((const __m128i *)(src + rows));
        const __m128i y00 = _mm_loadu_si128((const __m128i *)(src + columns));
        const __m128i y10 = _mm_loadu_si128((const __m128i *)(src + rows + columns));
        const __m128i x0h0 = _mm_loadu_si128((const __m128i *)(src + 16));
        const __m128i x1h0 = _mm_loadu_si128((const __m128i *)(src + rows + 16));
        const __m128i y0h0 = _mm_loadu_si128((const __m128i *)(src + columns + 16));
        const __m128i y1h0 = _mm_loadu_si128((const __m128i *)(src + rows + columns + 16));
        out[0] = _mm_unpacklo_epi64(x00, x10);
        out[1] = _mm_unpackhi_epi64(x00, x10);
        out[2] = _mm_unpacklo_epi64(y00, y10);
        out[3] = _mm_unpackhi_epi64(y00, y10);
        out[16] = _mm_unpacklo_epi64(x0h0, x1h0);
        out[17] = _mm_unpackhi_epi64(x0h0, x1h0);
        out[18] = _mm_unpacklo_epi64(y0h0, y1h0);
        out[19] = _mm_unpackhi_epi64(y0h0, y1h0);
        const __m128i x01 = _mm_loadu_si128((const __m128i *)(src + 2 * rows));
        const __m128i x11 = _mm_loadu_si128((const __m128i *)(src + 3 * rows));
        const __m128i y01 = _mm_loadu_si128((const __m128i *)(src + 2 * rows + columns));
        const __m128i y11 = _mm_loadu_si128((const __m128i *)(src + 3 * rows + columns));
        const __m128i x0h1 = _mm_loadu_si128((const __m128i *)(src + 2 * rows + 16));
        const __m128i x1h1 = _mm_loadu_si128((const __m128i *)(src + 3 * rows + 16));
        const __m128i y0h1 = _mm_loadu_si128((const __m128i *)(src + 2 * rows + columns + 16));
        const __m128i y1h1 = _mm_loadu_si128((const __m128i *)(src + 3 * rows + columns + 16));
        out[4] = _mm_unpacklo_epi64(x01, x11);
        out[5] = _mm_unpackhi_epi64(x01, x11);
        out[6] = _mm_unpacklo_epi64(y01, y11);
        out[7] = _mm_unpackhi_epi64(y01, y11);
        out[20] = _mm_unpacklo_epi64(x0h1, x1h1);
        out[21] = _mm_unpackhi_epi64(x0h1, x1h1);
        out[22] = _mm_unpacklo_epi64(y0h1, y1h1);
        out[23] = _mm_unpackhi_epi64(y0h1, y1h1);
        const __m128i x02 = _mm_loadu_si128((const __m128i *)(src + 2 * columns));
        const __m128i x12 = _mm_loadu_si128((const __m128i *)(src + rows + 2 * columns));
        const __m128i y02 = _mm_loadu_si128((const __m128i *)(src + 3 * columns));
        const __m128i y12 = _mm_loadu_si128((const __m128i *)(src + rows + 3 * columns));
        const __m128i x0h2 = _mm_loadu_si128((const __m128i *)(src + 2 * columns + 16));
        const __m128i x1h2 = _mm_loadu_si128((const __m128i *)(src + rows + 2 * columns + 16));
        const __m128i y0h2 = _mm_loadu_si128((const __m128i *)(src + 3 * columns + 16));
        const __m128i y1h2 = _mm_loadu_si128((const __m128i *)(src + rows + 3 * columns + 16));
        out[8] = _mm_unpacklo_epi64(x02, x12);
        out[9] = _mm_unpackhi_epi64(x02, x12);
        out[10] = _mm_unpacklo_epi64(y02, y12);
        out[11] = _mm_unpackhi_epi64(y02, y12);
        out[24] = _mm_unpacklo_epi64(x0h2, x1h2);
        out[25] = _mm_unpackhi_epi64(x0h2, x1h2);
        out[26] = _mm_unpacklo_epi64(y0h2, y1h2);
        out[27] = _mm_unpackhi_epi64(y0h2, y1h2);
        const __m128i x03 = _mm_loadu_si128((const __m128i *)(src + 2 * rows + 2 * columns));
        const __m128i x13 = _mm_loadu_si128((const __m128i *)(src + 3 * rows + 2 * columns));
        const __m128i y03 = _mm_loadu_si128((const __m128i *)(src + 2 * rows + 3 * columns));
        const __m128i y13 = _mm_loadu_si128((const __m128i *)(src + 3 * rows + 3 * columns));
        const __m128i x0h3 = _mm_loadu_si128((const __m128i *)(src + 2 * rows + 2 * columns + 16));
        const __m128i x1h3 = _mm_loadu_si128((const __m128i *)(src + 3 * rows + 2 * columns + 16));
        const __m128i y0h3 = _mm_loadu_si128((const __m128i *)(src + 2 * rows + 3 * columns + 16));
        const __m128i y1h3 = _mm_loadu_si128((const __m128i *)(src + 3 * rows + 3 * columns + 16));
        out[12] = _mm_unpacklo_epi64(x03, x13);
        out[13] = _mm_unpackhi_epi64(x03, x13);
        out[14] = _mm_unpacklo_epi64(y03, y13);
        out[15] = _mm_unpackhi_epi64(y03, y13);
        out[28] = _mm_unpacklo_epi64(x0h3, x1h3);
        out[29] = _mm_unpackhi_epi64(x0h3, x1h3);
        out[30] = _mm_unpacklo_epi64(y0h3, y1h3);
        out[31] = _mm_unpackhi_epi64(y0h3, y1h3);
        out += 32;
        src += 4 * rows;
    } while (--bands != 0);
}
