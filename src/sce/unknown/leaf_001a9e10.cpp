/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <xmmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tiling kernels, the inverse of FUN_001a82f0
 * (leaf_001a82f0.cpp): 128 aligned 16-byte blocks at `src` written to a
 * tiled surface at `dst`, the block index's bits giving the place: bit 0
 * eight rows (`8 * pitch`), bit 1 eight columns (`8 * step`), bit 2 16
 * bytes, bit 3 sixteen rows, bit 4 sixteen columns (the two halves of the
 * loop), bit 5 32 bytes and bit 6 thirty-two rows; each place's 64 bytes
 * written in one go. Its callers are not traced. */
// NONMATCHING: 6/198, 1282 bytes for 1334 (the flat sums without row pointers: 1160): the
// stores in the base's order; the set-up before the loop differs from its first instruction
// (the base forms 56 * pitch first and keeps more of the row and column sums as pointers on
// the stack, `mov [rsp-0x10], rax` with rax = dst + 56 * pitch).
void FUN_001a9e10(u8 *dst, const __m128 *src, u32 pitch, u32 step) /* derived name */
{
    for (int half = 0; half < 2; ++half) {
        u8 *const row0 = dst;
        u8 *const row1 = dst + 8 * pitch;
        u8 *const row2 = dst + 16 * pitch;
        u8 *const row3 = dst + 24 * pitch;
        u8 *const row4 = dst + 32 * pitch;
        u8 *const row5 = dst + 40 * pitch;
        u8 *const row6 = dst + 48 * pitch;
        u8 *const row7 = dst + 56 * pitch;
        _mm_storeu_ps((float *)(row0), src[0]);
        _mm_storeu_ps((float *)(row0 + 16), src[4]);
        _mm_storeu_ps((float *)(row0 + 32), src[32]);
        _mm_storeu_ps((float *)(row0 + 48), src[36]);
        _mm_storeu_ps((float *)(row1), src[1]);
        _mm_storeu_ps((float *)(row1 + 16), src[5]);
        _mm_storeu_ps((float *)(row1 + 32), src[33]);
        _mm_storeu_ps((float *)(row1 + 48), src[37]);
        _mm_storeu_ps((float *)(row0 + 8 * step), src[2]);
        _mm_storeu_ps((float *)(row0 + 8 * step + 16), src[6]);
        _mm_storeu_ps((float *)(row0 + 8 * step + 32), src[34]);
        _mm_storeu_ps((float *)(row0 + 8 * step + 48), src[38]);
        _mm_storeu_ps((float *)(row1 + 8 * step), src[3]);
        _mm_storeu_ps((float *)(row1 + 8 * step + 16), src[7]);
        _mm_storeu_ps((float *)(row1 + 8 * step + 32), src[35]);
        _mm_storeu_ps((float *)(row1 + 8 * step + 48), src[39]);
        _mm_storeu_ps((float *)(row2), src[8]);
        _mm_storeu_ps((float *)(row2 + 16), src[12]);
        _mm_storeu_ps((float *)(row2 + 32), src[40]);
        _mm_storeu_ps((float *)(row2 + 48), src[44]);
        _mm_storeu_ps((float *)(row3), src[9]);
        _mm_storeu_ps((float *)(row3 + 16), src[13]);
        _mm_storeu_ps((float *)(row3 + 32), src[41]);
        _mm_storeu_ps((float *)(row3 + 48), src[45]);
        _mm_storeu_ps((float *)(row2 + 8 * step), src[10]);
        _mm_storeu_ps((float *)(row2 + 8 * step + 16), src[14]);
        _mm_storeu_ps((float *)(row2 + 8 * step + 32), src[42]);
        _mm_storeu_ps((float *)(row2 + 8 * step + 48), src[46]);
        _mm_storeu_ps((float *)(row3 + 8 * step), src[11]);
        _mm_storeu_ps((float *)(row3 + 8 * step + 16), src[15]);
        _mm_storeu_ps((float *)(row3 + 8 * step + 32), src[43]);
        _mm_storeu_ps((float *)(row3 + 8 * step + 48), src[47]);
        _mm_storeu_ps((float *)(row4), src[64]);
        _mm_storeu_ps((float *)(row4 + 16), src[68]);
        _mm_storeu_ps((float *)(row4 + 32), src[96]);
        _mm_storeu_ps((float *)(row4 + 48), src[100]);
        _mm_storeu_ps((float *)(row5), src[65]);
        _mm_storeu_ps((float *)(row5 + 16), src[69]);
        _mm_storeu_ps((float *)(row5 + 32), src[97]);
        _mm_storeu_ps((float *)(row5 + 48), src[101]);
        _mm_storeu_ps((float *)(row4 + 8 * step), src[66]);
        _mm_storeu_ps((float *)(row4 + 8 * step + 16), src[70]);
        _mm_storeu_ps((float *)(row4 + 8 * step + 32), src[98]);
        _mm_storeu_ps((float *)(row4 + 8 * step + 48), src[102]);
        _mm_storeu_ps((float *)(row5 + 8 * step), src[67]);
        _mm_storeu_ps((float *)(row5 + 8 * step + 16), src[71]);
        _mm_storeu_ps((float *)(row5 + 8 * step + 32), src[99]);
        _mm_storeu_ps((float *)(row5 + 8 * step + 48), src[103]);
        _mm_storeu_ps((float *)(row6), src[72]);
        _mm_storeu_ps((float *)(row6 + 16), src[76]);
        _mm_storeu_ps((float *)(row6 + 32), src[104]);
        _mm_storeu_ps((float *)(row6 + 48), src[108]);
        _mm_storeu_ps((float *)(row7), src[73]);
        _mm_storeu_ps((float *)(row7 + 16), src[77]);
        _mm_storeu_ps((float *)(row7 + 32), src[105]);
        _mm_storeu_ps((float *)(row7 + 48), src[109]);
        _mm_storeu_ps((float *)(row6 + 8 * step), src[74]);
        _mm_storeu_ps((float *)(row6 + 8 * step + 16), src[78]);
        _mm_storeu_ps((float *)(row6 + 8 * step + 32), src[106]);
        _mm_storeu_ps((float *)(row6 + 8 * step + 48), src[110]);
        _mm_storeu_ps((float *)(row7 + 8 * step), src[75]);
        _mm_storeu_ps((float *)(row7 + 8 * step + 16), src[79]);
        _mm_storeu_ps((float *)(row7 + 8 * step + 32), src[107]);
        _mm_storeu_ps((float *)(row7 + 8 * step + 48), src[111]);
        src += 16;
        dst += 16 * step;
    }
}
