/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <xmmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tile copy loops, a four-slice tile of 16-byte
 * elements (FUN_001abaf0 chooses it for 128 bits and the tile kind 4 at its
 * object's +0xc; FUN_001a7840, leaf_001a7840.cpp, is the one-slice one): in two halves,
 * 128 aligned 16-byte blocks at `dst` read from the tiled surface at `src`,
 * the block index's bits giving the place: bit 0 16 bytes, bit 1 sixteen
 * rows (`16 * pitch`), bit 2 sixteen columns (`16 * step`), bit 3 32 bytes,
 * bit 4 thirty-two rows, bit 6 64 bytes and bit 7 sixty-four rows; the
 * second half 32 blocks and thirty-two columns further. */
void FUN_001a87d0(__m128 *dst, const u8 *src, u32 pitch, u32 step) /* derived name */
{
    const u32 rows = 16 * pitch;
    const u32 columns = 16 * step;
    u32 halves = 2;
    do {
        const u8 *const left = src;
        const u8 *const right = src + columns;
        dst[0] = _mm_loadu_ps((const float *)(left));
        dst[1] = _mm_loadu_ps((const float *)(left + 16));
        dst[2] = _mm_loadu_ps((const float *)(left + rows));
        dst[3] = _mm_loadu_ps((const float *)(left + rows + 16));
        dst[8] = _mm_loadu_ps((const float *)(left + 32));
        dst[9] = _mm_loadu_ps((const float *)(left + 48));
        dst[10] = _mm_loadu_ps((const float *)(left + rows + 32));
        dst[11] = _mm_loadu_ps((const float *)(left + rows + 48));
        dst[4] = _mm_loadu_ps((const float *)(right));
        dst[5] = _mm_loadu_ps((const float *)(right + 16));
        dst[6] = _mm_loadu_ps((const float *)(right + rows));
        dst[7] = _mm_loadu_ps((const float *)(right + rows + 16));
        dst[12] = _mm_loadu_ps((const float *)(right + 32));
        dst[13] = _mm_loadu_ps((const float *)(right + 48));
        dst[14] = _mm_loadu_ps((const float *)(right + rows + 32));
        dst[15] = _mm_loadu_ps((const float *)(right + rows + 48));
        dst[16] = _mm_loadu_ps((const float *)(left + 2 * rows));
        dst[17] = _mm_loadu_ps((const float *)(left + 2 * rows + 16));
        dst[18] = _mm_loadu_ps((const float *)(left + 3 * rows));
        dst[19] = _mm_loadu_ps((const float *)(left + 3 * rows + 16));
        dst[24] = _mm_loadu_ps((const float *)(left + 2 * rows + 32));
        dst[25] = _mm_loadu_ps((const float *)(left + 2 * rows + 48));
        dst[26] = _mm_loadu_ps((const float *)(left + 3 * rows + 32));
        dst[27] = _mm_loadu_ps((const float *)(left + 3 * rows + 48));
        dst[20] = _mm_loadu_ps((const float *)(right + 2 * rows));
        dst[21] = _mm_loadu_ps((const float *)(right + 2 * rows + 16));
        dst[22] = _mm_loadu_ps((const float *)(right + 3 * rows));
        dst[23] = _mm_loadu_ps((const float *)(right + 3 * rows + 16));
        dst[28] = _mm_loadu_ps((const float *)(right + 2 * rows + 32));
        dst[29] = _mm_loadu_ps((const float *)(right + 2 * rows + 48));
        dst[30] = _mm_loadu_ps((const float *)(right + 3 * rows + 32));
        dst[31] = _mm_loadu_ps((const float *)(right + 3 * rows + 48));
        dst[64] = _mm_loadu_ps((const float *)(left + 64));
        dst[65] = _mm_loadu_ps((const float *)(left + 80));
        dst[66] = _mm_loadu_ps((const float *)(left + rows + 64));
        dst[67] = _mm_loadu_ps((const float *)(left + rows + 80));
        dst[72] = _mm_loadu_ps((const float *)(left + 96));
        dst[73] = _mm_loadu_ps((const float *)(left + 112));
        dst[74] = _mm_loadu_ps((const float *)(left + rows + 96));
        dst[75] = _mm_loadu_ps((const float *)(left + rows + 112));
        dst[68] = _mm_loadu_ps((const float *)(right + 64));
        dst[69] = _mm_loadu_ps((const float *)(right + 80));
        dst[70] = _mm_loadu_ps((const float *)(right + rows + 64));
        dst[71] = _mm_loadu_ps((const float *)(right + rows + 80));
        dst[76] = _mm_loadu_ps((const float *)(right + 96));
        dst[77] = _mm_loadu_ps((const float *)(right + 112));
        dst[78] = _mm_loadu_ps((const float *)(right + rows + 96));
        dst[79] = _mm_loadu_ps((const float *)(right + rows + 112));
        dst[80] = _mm_loadu_ps((const float *)(left + 2 * rows + 64));
        dst[81] = _mm_loadu_ps((const float *)(left + 2 * rows + 80));
        dst[82] = _mm_loadu_ps((const float *)(left + 3 * rows + 64));
        dst[83] = _mm_loadu_ps((const float *)(left + 3 * rows + 80));
        dst[88] = _mm_loadu_ps((const float *)(left + 2 * rows + 96));
        dst[89] = _mm_loadu_ps((const float *)(left + 2 * rows + 112));
        dst[90] = _mm_loadu_ps((const float *)(left + 3 * rows + 96));
        dst[91] = _mm_loadu_ps((const float *)(left + 3 * rows + 112));
        dst[84] = _mm_loadu_ps((const float *)(right + 2 * rows + 64));
        dst[85] = _mm_loadu_ps((const float *)(right + 2 * rows + 80));
        dst[86] = _mm_loadu_ps((const float *)(right + 3 * rows + 64));
        dst[87] = _mm_loadu_ps((const float *)(right + 3 * rows + 80));
        dst[92] = _mm_loadu_ps((const float *)(right + 2 * rows + 96));
        dst[93] = _mm_loadu_ps((const float *)(right + 2 * rows + 112));
        dst[94] = _mm_loadu_ps((const float *)(right + 3 * rows + 96));
        dst[95] = _mm_loadu_ps((const float *)(right + 3 * rows + 112));
        dst[128] = _mm_loadu_ps((const float *)(left + 4 * rows));
        dst[129] = _mm_loadu_ps((const float *)(left + 4 * rows + 16));
        dst[130] = _mm_loadu_ps((const float *)(left + 5 * rows));
        dst[131] = _mm_loadu_ps((const float *)(left + 5 * rows + 16));
        dst[136] = _mm_loadu_ps((const float *)(left + 4 * rows + 32));
        dst[137] = _mm_loadu_ps((const float *)(left + 4 * rows + 48));
        dst[138] = _mm_loadu_ps((const float *)(left + 5 * rows + 32));
        dst[139] = _mm_loadu_ps((const float *)(left + 5 * rows + 48));
        dst[132] = _mm_loadu_ps((const float *)(right + 4 * rows));
        dst[133] = _mm_loadu_ps((const float *)(right + 4 * rows + 16));
        dst[134] = _mm_loadu_ps((const float *)(right + 5 * rows));
        dst[135] = _mm_loadu_ps((const float *)(right + 5 * rows + 16));
        dst[140] = _mm_loadu_ps((const float *)(right + 4 * rows + 32));
        dst[141] = _mm_loadu_ps((const float *)(right + 4 * rows + 48));
        dst[142] = _mm_loadu_ps((const float *)(right + 5 * rows + 32));
        dst[143] = _mm_loadu_ps((const float *)(right + 5 * rows + 48));
        dst[144] = _mm_loadu_ps((const float *)(left + 6 * rows));
        dst[145] = _mm_loadu_ps((const float *)(left + 6 * rows + 16));
        dst[146] = _mm_loadu_ps((const float *)(left + 7 * rows));
        dst[147] = _mm_loadu_ps((const float *)(left + 7 * rows + 16));
        dst[152] = _mm_loadu_ps((const float *)(left + 6 * rows + 32));
        dst[153] = _mm_loadu_ps((const float *)(left + 6 * rows + 48));
        dst[154] = _mm_loadu_ps((const float *)(left + 7 * rows + 32));
        dst[155] = _mm_loadu_ps((const float *)(left + 7 * rows + 48));
        dst[148] = _mm_loadu_ps((const float *)(right + 6 * rows));
        dst[149] = _mm_loadu_ps((const float *)(right + 6 * rows + 16));
        dst[150] = _mm_loadu_ps((const float *)(right + 7 * rows));
        dst[151] = _mm_loadu_ps((const float *)(right + 7 * rows + 16));
        dst[156] = _mm_loadu_ps((const float *)(right + 6 * rows + 32));
        dst[157] = _mm_loadu_ps((const float *)(right + 6 * rows + 48));
        dst[158] = _mm_loadu_ps((const float *)(right + 7 * rows + 32));
        dst[159] = _mm_loadu_ps((const float *)(right + 7 * rows + 48));
        dst[192] = _mm_loadu_ps((const float *)(left + 4 * rows + 64));
        dst[193] = _mm_loadu_ps((const float *)(left + 4 * rows + 80));
        dst[194] = _mm_loadu_ps((const float *)(left + 5 * rows + 64));
        dst[195] = _mm_loadu_ps((const float *)(left + 5 * rows + 80));
        dst[200] = _mm_loadu_ps((const float *)(left + 4 * rows + 96));
        dst[201] = _mm_loadu_ps((const float *)(left + 4 * rows + 112));
        dst[202] = _mm_loadu_ps((const float *)(left + 5 * rows + 96));
        dst[203] = _mm_loadu_ps((const float *)(left + 5 * rows + 112));
        dst[196] = _mm_loadu_ps((const float *)(right + 4 * rows + 64));
        dst[197] = _mm_loadu_ps((const float *)(right + 4 * rows + 80));
        dst[198] = _mm_loadu_ps((const float *)(right + 5 * rows + 64));
        dst[199] = _mm_loadu_ps((const float *)(right + 5 * rows + 80));
        dst[204] = _mm_loadu_ps((const float *)(right + 4 * rows + 96));
        dst[205] = _mm_loadu_ps((const float *)(right + 4 * rows + 112));
        dst[206] = _mm_loadu_ps((const float *)(right + 5 * rows + 96));
        dst[207] = _mm_loadu_ps((const float *)(right + 5 * rows + 112));
        dst[208] = _mm_loadu_ps((const float *)(left + 6 * rows + 64));
        dst[209] = _mm_loadu_ps((const float *)(left + 6 * rows + 80));
        dst[210] = _mm_loadu_ps((const float *)(left + 7 * rows + 64));
        dst[211] = _mm_loadu_ps((const float *)(left + 7 * rows + 80));
        dst[216] = _mm_loadu_ps((const float *)(left + 6 * rows + 96));
        dst[217] = _mm_loadu_ps((const float *)(left + 6 * rows + 112));
        dst[218] = _mm_loadu_ps((const float *)(left + 7 * rows + 96));
        dst[219] = _mm_loadu_ps((const float *)(left + 7 * rows + 112));
        dst[212] = _mm_loadu_ps((const float *)(right + 6 * rows + 64));
        dst[213] = _mm_loadu_ps((const float *)(right + 6 * rows + 80));
        dst[214] = _mm_loadu_ps((const float *)(right + 7 * rows + 64));
        dst[215] = _mm_loadu_ps((const float *)(right + 7 * rows + 80));
        dst[220] = _mm_loadu_ps((const float *)(right + 6 * rows + 96));
        dst[221] = _mm_loadu_ps((const float *)(right + 6 * rows + 112));
        dst[222] = _mm_loadu_ps((const float *)(right + 7 * rows + 96));
        dst[223] = _mm_loadu_ps((const float *)(right + 7 * rows + 112));
        dst += 32;
        src += 2 * columns;
    } while (--halves != 0);
}
