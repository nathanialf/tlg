/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <xmmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tiling kernels (as leaf_001a7840.cpp's): 128
 * aligned 16-byte blocks at `dst` read from a tiled surface at `src`, the
 * block index's bits giving the place: bit 0 eight rows (`8 * pitch`), bit
 * 1 eight columns (`8 * step`), bit 2 16 bytes, bit 3 sixteen rows, bit 4
 * sixteen columns (the two halves of the loop), bit 5 32 bytes and bit 6
 * thirty-two rows. Its callers are not traced. */
// NONMATCHING: 83/186, 1260 bytes for 1247: each half's eight rows as pointers (the flat sums
// gave 7/188); the loop body is the base's from the first load, the set-up of the row and
// column offsets before the loop takes other registers and order (the base forms 56 * pitch
// first, `imul eax, edx, 0x38`, and keeps 8 * step in r10, which then counts the blocks).
void FUN_001a82f0(__m128 *dst, const u8 *src, u32 pitch, u32 step) /* derived name */
{
    for (int half = 0; half < 2; ++half) {
        const u8 *const row0 = src;
        const u8 *const row1 = src + 8 * pitch;
        const u8 *const row2 = src + 16 * pitch;
        const u8 *const row3 = src + 24 * pitch;
        const u8 *const row4 = src + 32 * pitch;
        const u8 *const row5 = src + 40 * pitch;
        const u8 *const row6 = src + 48 * pitch;
        const u8 *const row7 = src + 56 * pitch;
        dst[0] = _mm_loadu_ps((const float *)(row0));
        dst[1] = _mm_loadu_ps((const float *)(row1));
        dst[2] = _mm_loadu_ps((const float *)(row0 + 8 * step));
        dst[3] = _mm_loadu_ps((const float *)(row1 + 8 * step));
        dst[4] = _mm_loadu_ps((const float *)(row0 + 16));
        dst[5] = _mm_loadu_ps((const float *)(row1 + 16));
        dst[6] = _mm_loadu_ps((const float *)(row0 + 8 * step + 16));
        dst[7] = _mm_loadu_ps((const float *)(row1 + 8 * step + 16));
        dst[8] = _mm_loadu_ps((const float *)(row2));
        dst[9] = _mm_loadu_ps((const float *)(row3));
        dst[10] = _mm_loadu_ps((const float *)(row2 + 8 * step));
        dst[11] = _mm_loadu_ps((const float *)(row3 + 8 * step));
        dst[12] = _mm_loadu_ps((const float *)(row2 + 16));
        dst[13] = _mm_loadu_ps((const float *)(row3 + 16));
        dst[14] = _mm_loadu_ps((const float *)(row2 + 8 * step + 16));
        dst[15] = _mm_loadu_ps((const float *)(row3 + 8 * step + 16));
        dst[32] = _mm_loadu_ps((const float *)(row0 + 32));
        dst[33] = _mm_loadu_ps((const float *)(row1 + 32));
        dst[34] = _mm_loadu_ps((const float *)(row0 + 8 * step + 32));
        dst[35] = _mm_loadu_ps((const float *)(row1 + 8 * step + 32));
        dst[36] = _mm_loadu_ps((const float *)(row0 + 48));
        dst[37] = _mm_loadu_ps((const float *)(row1 + 48));
        dst[38] = _mm_loadu_ps((const float *)(row0 + 8 * step + 48));
        dst[39] = _mm_loadu_ps((const float *)(row1 + 8 * step + 48));
        dst[40] = _mm_loadu_ps((const float *)(row2 + 32));
        dst[41] = _mm_loadu_ps((const float *)(row3 + 32));
        dst[42] = _mm_loadu_ps((const float *)(row2 + 8 * step + 32));
        dst[43] = _mm_loadu_ps((const float *)(row3 + 8 * step + 32));
        dst[44] = _mm_loadu_ps((const float *)(row2 + 48));
        dst[45] = _mm_loadu_ps((const float *)(row3 + 48));
        dst[46] = _mm_loadu_ps((const float *)(row2 + 8 * step + 48));
        dst[47] = _mm_loadu_ps((const float *)(row3 + 8 * step + 48));
        dst[64] = _mm_loadu_ps((const float *)(row4));
        dst[65] = _mm_loadu_ps((const float *)(row5));
        dst[66] = _mm_loadu_ps((const float *)(row4 + 8 * step));
        dst[67] = _mm_loadu_ps((const float *)(row5 + 8 * step));
        dst[68] = _mm_loadu_ps((const float *)(row4 + 16));
        dst[69] = _mm_loadu_ps((const float *)(row5 + 16));
        dst[70] = _mm_loadu_ps((const float *)(row4 + 8 * step + 16));
        dst[71] = _mm_loadu_ps((const float *)(row5 + 8 * step + 16));
        dst[72] = _mm_loadu_ps((const float *)(row6));
        dst[73] = _mm_loadu_ps((const float *)(row7));
        dst[74] = _mm_loadu_ps((const float *)(row6 + 8 * step));
        dst[75] = _mm_loadu_ps((const float *)(row7 + 8 * step));
        dst[76] = _mm_loadu_ps((const float *)(row6 + 16));
        dst[77] = _mm_loadu_ps((const float *)(row7 + 16));
        dst[78] = _mm_loadu_ps((const float *)(row6 + 8 * step + 16));
        dst[79] = _mm_loadu_ps((const float *)(row7 + 8 * step + 16));
        dst[96] = _mm_loadu_ps((const float *)(row4 + 32));
        dst[97] = _mm_loadu_ps((const float *)(row5 + 32));
        dst[98] = _mm_loadu_ps((const float *)(row4 + 8 * step + 32));
        dst[99] = _mm_loadu_ps((const float *)(row5 + 8 * step + 32));
        dst[100] = _mm_loadu_ps((const float *)(row4 + 48));
        dst[101] = _mm_loadu_ps((const float *)(row5 + 48));
        dst[102] = _mm_loadu_ps((const float *)(row4 + 8 * step + 48));
        dst[103] = _mm_loadu_ps((const float *)(row5 + 8 * step + 48));
        dst[104] = _mm_loadu_ps((const float *)(row6 + 32));
        dst[105] = _mm_loadu_ps((const float *)(row7 + 32));
        dst[106] = _mm_loadu_ps((const float *)(row6 + 8 * step + 32));
        dst[107] = _mm_loadu_ps((const float *)(row7 + 8 * step + 32));
        dst[108] = _mm_loadu_ps((const float *)(row6 + 48));
        dst[109] = _mm_loadu_ps((const float *)(row7 + 48));
        dst[110] = _mm_loadu_ps((const float *)(row6 + 8 * step + 48));
        dst[111] = _mm_loadu_ps((const float *)(row7 + 8 * step + 48));
        dst += 16;
        src += 16 * step;
    }
}
