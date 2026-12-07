/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <xmmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tile copy loops, the inverse of FUN_001a87d0
 * (leaf_001a87d0.cpp; FUN_001a93a0, leaf_001a93a0.cpp, is the one-slice one):
 * in two halves, 128 aligned 16-byte blocks at `src` written to the tiled
 * surface at `dst`, each block's place as FUN_001a87d0 reads it. */
void FUN_001aa350(u8 *dst, const __m128 *src, u32 pitch, u32 step) /* derived name */
{
    const u32 rows = 16 * pitch;
    const u32 columns = 16 * step;
    u32 halves = 2;
    do {
        u8 *const left = dst;
        u8 *const right = dst + columns;
        _mm_storeu_ps((float *)(left), src[0]);
        _mm_storeu_ps((float *)(left + 16), src[1]);
        _mm_storeu_ps((float *)(left + rows), src[2]);
        _mm_storeu_ps((float *)(left + rows + 16), src[3]);
        _mm_storeu_ps((float *)(left + 32), src[8]);
        _mm_storeu_ps((float *)(left + 48), src[9]);
        _mm_storeu_ps((float *)(left + rows + 32), src[10]);
        _mm_storeu_ps((float *)(left + rows + 48), src[11]);
        _mm_storeu_ps((float *)(right), src[4]);
        _mm_storeu_ps((float *)(right + 16), src[5]);
        _mm_storeu_ps((float *)(right + rows), src[6]);
        _mm_storeu_ps((float *)(right + rows + 16), src[7]);
        _mm_storeu_ps((float *)(right + 32), src[12]);
        _mm_storeu_ps((float *)(right + 48), src[13]);
        _mm_storeu_ps((float *)(right + rows + 32), src[14]);
        _mm_storeu_ps((float *)(right + rows + 48), src[15]);
        _mm_storeu_ps((float *)(left + 2 * rows), src[16]);
        _mm_storeu_ps((float *)(left + 2 * rows + 16), src[17]);
        _mm_storeu_ps((float *)(left + 3 * rows), src[18]);
        _mm_storeu_ps((float *)(left + 3 * rows + 16), src[19]);
        _mm_storeu_ps((float *)(left + 2 * rows + 32), src[24]);
        _mm_storeu_ps((float *)(left + 2 * rows + 48), src[25]);
        _mm_storeu_ps((float *)(left + 3 * rows + 32), src[26]);
        _mm_storeu_ps((float *)(left + 3 * rows + 48), src[27]);
        _mm_storeu_ps((float *)(right + 2 * rows), src[20]);
        _mm_storeu_ps((float *)(right + 2 * rows + 16), src[21]);
        _mm_storeu_ps((float *)(right + 3 * rows), src[22]);
        _mm_storeu_ps((float *)(right + 3 * rows + 16), src[23]);
        _mm_storeu_ps((float *)(right + 2 * rows + 32), src[28]);
        _mm_storeu_ps((float *)(right + 2 * rows + 48), src[29]);
        _mm_storeu_ps((float *)(right + 3 * rows + 32), src[30]);
        _mm_storeu_ps((float *)(right + 3 * rows + 48), src[31]);
        _mm_storeu_ps((float *)(left + 64), src[64]);
        _mm_storeu_ps((float *)(left + 80), src[65]);
        _mm_storeu_ps((float *)(left + rows + 64), src[66]);
        _mm_storeu_ps((float *)(left + rows + 80), src[67]);
        _mm_storeu_ps((float *)(left + 96), src[72]);
        _mm_storeu_ps((float *)(left + 112), src[73]);
        _mm_storeu_ps((float *)(left + rows + 96), src[74]);
        _mm_storeu_ps((float *)(left + rows + 112), src[75]);
        _mm_storeu_ps((float *)(right + 64), src[68]);
        _mm_storeu_ps((float *)(right + 80), src[69]);
        _mm_storeu_ps((float *)(right + rows + 64), src[70]);
        _mm_storeu_ps((float *)(right + rows + 80), src[71]);
        _mm_storeu_ps((float *)(right + 96), src[76]);
        _mm_storeu_ps((float *)(right + 112), src[77]);
        _mm_storeu_ps((float *)(right + rows + 96), src[78]);
        _mm_storeu_ps((float *)(right + rows + 112), src[79]);
        _mm_storeu_ps((float *)(left + 2 * rows + 64), src[80]);
        _mm_storeu_ps((float *)(left + 2 * rows + 80), src[81]);
        _mm_storeu_ps((float *)(left + 3 * rows + 64), src[82]);
        _mm_storeu_ps((float *)(left + 3 * rows + 80), src[83]);
        _mm_storeu_ps((float *)(left + 2 * rows + 96), src[88]);
        _mm_storeu_ps((float *)(left + 2 * rows + 112), src[89]);
        _mm_storeu_ps((float *)(left + 3 * rows + 96), src[90]);
        _mm_storeu_ps((float *)(left + 3 * rows + 112), src[91]);
        _mm_storeu_ps((float *)(right + 2 * rows + 64), src[84]);
        _mm_storeu_ps((float *)(right + 2 * rows + 80), src[85]);
        _mm_storeu_ps((float *)(right + 3 * rows + 64), src[86]);
        _mm_storeu_ps((float *)(right + 3 * rows + 80), src[87]);
        _mm_storeu_ps((float *)(right + 2 * rows + 96), src[92]);
        _mm_storeu_ps((float *)(right + 2 * rows + 112), src[93]);
        _mm_storeu_ps((float *)(right + 3 * rows + 96), src[94]);
        _mm_storeu_ps((float *)(right + 3 * rows + 112), src[95]);
        _mm_storeu_ps((float *)(left + 4 * rows), src[128]);
        _mm_storeu_ps((float *)(left + 4 * rows + 16), src[129]);
        _mm_storeu_ps((float *)(left + 5 * rows), src[130]);
        _mm_storeu_ps((float *)(left + 5 * rows + 16), src[131]);
        _mm_storeu_ps((float *)(left + 4 * rows + 32), src[136]);
        _mm_storeu_ps((float *)(left + 4 * rows + 48), src[137]);
        _mm_storeu_ps((float *)(left + 5 * rows + 32), src[138]);
        _mm_storeu_ps((float *)(left + 5 * rows + 48), src[139]);
        _mm_storeu_ps((float *)(right + 4 * rows), src[132]);
        _mm_storeu_ps((float *)(right + 4 * rows + 16), src[133]);
        _mm_storeu_ps((float *)(right + 5 * rows), src[134]);
        _mm_storeu_ps((float *)(right + 5 * rows + 16), src[135]);
        _mm_storeu_ps((float *)(right + 4 * rows + 32), src[140]);
        _mm_storeu_ps((float *)(right + 4 * rows + 48), src[141]);
        _mm_storeu_ps((float *)(right + 5 * rows + 32), src[142]);
        _mm_storeu_ps((float *)(right + 5 * rows + 48), src[143]);
        _mm_storeu_ps((float *)(left + 6 * rows), src[144]);
        _mm_storeu_ps((float *)(left + 6 * rows + 16), src[145]);
        _mm_storeu_ps((float *)(left + 7 * rows), src[146]);
        _mm_storeu_ps((float *)(left + 7 * rows + 16), src[147]);
        _mm_storeu_ps((float *)(left + 6 * rows + 32), src[152]);
        _mm_storeu_ps((float *)(left + 6 * rows + 48), src[153]);
        _mm_storeu_ps((float *)(left + 7 * rows + 32), src[154]);
        _mm_storeu_ps((float *)(left + 7 * rows + 48), src[155]);
        _mm_storeu_ps((float *)(right + 6 * rows), src[148]);
        _mm_storeu_ps((float *)(right + 6 * rows + 16), src[149]);
        _mm_storeu_ps((float *)(right + 7 * rows), src[150]);
        _mm_storeu_ps((float *)(right + 7 * rows + 16), src[151]);
        _mm_storeu_ps((float *)(right + 6 * rows + 32), src[156]);
        _mm_storeu_ps((float *)(right + 6 * rows + 48), src[157]);
        _mm_storeu_ps((float *)(right + 7 * rows + 32), src[158]);
        _mm_storeu_ps((float *)(right + 7 * rows + 48), src[159]);
        _mm_storeu_ps((float *)(left + 4 * rows + 64), src[192]);
        _mm_storeu_ps((float *)(left + 4 * rows + 80), src[193]);
        _mm_storeu_ps((float *)(left + 5 * rows + 64), src[194]);
        _mm_storeu_ps((float *)(left + 5 * rows + 80), src[195]);
        _mm_storeu_ps((float *)(left + 4 * rows + 96), src[200]);
        _mm_storeu_ps((float *)(left + 4 * rows + 112), src[201]);
        _mm_storeu_ps((float *)(left + 5 * rows + 96), src[202]);
        _mm_storeu_ps((float *)(left + 5 * rows + 112), src[203]);
        _mm_storeu_ps((float *)(right + 4 * rows + 64), src[196]);
        _mm_storeu_ps((float *)(right + 4 * rows + 80), src[197]);
        _mm_storeu_ps((float *)(right + 5 * rows + 64), src[198]);
        _mm_storeu_ps((float *)(right + 5 * rows + 80), src[199]);
        _mm_storeu_ps((float *)(right + 4 * rows + 96), src[204]);
        _mm_storeu_ps((float *)(right + 4 * rows + 112), src[205]);
        _mm_storeu_ps((float *)(right + 5 * rows + 96), src[206]);
        _mm_storeu_ps((float *)(right + 5 * rows + 112), src[207]);
        _mm_storeu_ps((float *)(left + 6 * rows + 64), src[208]);
        _mm_storeu_ps((float *)(left + 6 * rows + 80), src[209]);
        _mm_storeu_ps((float *)(left + 7 * rows + 64), src[210]);
        _mm_storeu_ps((float *)(left + 7 * rows + 80), src[211]);
        _mm_storeu_ps((float *)(left + 6 * rows + 96), src[216]);
        _mm_storeu_ps((float *)(left + 6 * rows + 112), src[217]);
        _mm_storeu_ps((float *)(left + 7 * rows + 96), src[218]);
        _mm_storeu_ps((float *)(left + 7 * rows + 112), src[219]);
        _mm_storeu_ps((float *)(right + 6 * rows + 64), src[212]);
        _mm_storeu_ps((float *)(right + 6 * rows + 80), src[213]);
        /* block 230 here where FUN_001a87d0 reads 214 into this place (the base
         * loads +0xe60): a slip in the original, kept */
        _mm_storeu_ps((float *)(right + 7 * rows + 64), src[230]);
        _mm_storeu_ps((float *)(right + 7 * rows + 80), src[215]);
        _mm_storeu_ps((float *)(right + 6 * rows + 96), src[220]);
        _mm_storeu_ps((float *)(right + 6 * rows + 112), src[221]);
        _mm_storeu_ps((float *)(right + 7 * rows + 96), src[222]);
        _mm_storeu_ps((float *)(right + 7 * rows + 112), src[223]);
        src += 32;
        dst += 2 * columns;
    } while (--halves != 0);
}
