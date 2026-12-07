/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <emmintrin.h>

#include "tlg_types.h"

/* derived names: one of the tiling kernels (as leaf_001a9730.cpp's), two
 * bands: thirty-two aligned 16-byte blocks at `src`, taken in pairs, the
 * pair k (blocks 2k and 2k+1) and its twin sixteen blocks on interleaved by
 * 64-bit halves: the low halves stored as one 32-byte row at a place of
 * the band, the high halves `4 * pitch` bytes below it. The eight places
 * are rows 0 and 8 (`pitch` bytes apart) and columns 0, 4, 8 and 12 (`step`
 * bytes apart), the pairs in the order (0, 0), (0, 4), (8, 0), (8, 4),
 * (0, 8), (0, 12), (8, 8), (8, 12); the next band `16 * pitch` bytes
 * further. Its callers are not traced. */
// NONMATCHING: 15/144, 806 bytes for 827: the eight blocks of each group loaded first as the
// base does; the base makes the four halves of a pair before its four stores (`vpunpcklqdq
// xmm2; vpunpcklqdq xmm3; vpunpckhqdq xmm0; vpunpckhqdq xmm1`, then the stores), the build
// stores each as it is made, and the row addresses take other registers (the high row of
// the first place `[r14+rdi]`, here `[rcx+rdi-0x10]`). Next: each pair's halves as locals.
void FUN_001a9ad0(u8 *dst, const __m128i *src, u32 pitch, u32 step) /* derived name */
{
    const u32 stride = 16 * pitch;
    u32 bands = 2;
    do {
        const __m128i first0 = src[0];
        const __m128i second0 = src[1];
        const __m128i third0 = src[16];
        const __m128i fourth0 = src[17];
        const __m128i first1 = src[2];
        const __m128i second1 = src[3];
        const __m128i third1 = src[18];
        const __m128i fourth1 = src[19];
        _mm_storeu_si128((__m128i *)(dst), _mm_unpacklo_epi64(first0, second0));
        _mm_storeu_si128((__m128i *)(dst + 16), _mm_unpacklo_epi64(third0, fourth0));
        _mm_storeu_si128((__m128i *)(dst + 4 * pitch), _mm_unpackhi_epi64(first0, second0));
        _mm_storeu_si128((__m128i *)(dst + 4 * pitch + 16), _mm_unpackhi_epi64(third0, fourth0));
        _mm_storeu_si128((__m128i *)(dst + 4 * step), _mm_unpacklo_epi64(first1, second1));
        _mm_storeu_si128((__m128i *)(dst + 4 * step + 16), _mm_unpacklo_epi64(third1, fourth1));
        _mm_storeu_si128((__m128i *)(dst + 4 * pitch + 4 * step),
                         _mm_unpackhi_epi64(first1, second1));
        _mm_storeu_si128((__m128i *)(dst + 4 * pitch + 4 * step + 16),
                         _mm_unpackhi_epi64(third1, fourth1));
        const __m128i first2 = src[4];
        const __m128i second2 = src[5];
        const __m128i third2 = src[20];
        const __m128i fourth2 = src[21];
        const __m128i first3 = src[6];
        const __m128i second3 = src[7];
        const __m128i third3 = src[22];
        const __m128i fourth3 = src[23];
        _mm_storeu_si128((__m128i *)(dst + 8 * pitch), _mm_unpacklo_epi64(first2, second2));
        _mm_storeu_si128((__m128i *)(dst + 8 * pitch + 16), _mm_unpacklo_epi64(third2, fourth2));
        _mm_storeu_si128((__m128i *)(dst + 12 * pitch), _mm_unpackhi_epi64(first2, second2));
        _mm_storeu_si128((__m128i *)(dst + 12 * pitch + 16), _mm_unpackhi_epi64(third2, fourth2));
        _mm_storeu_si128((__m128i *)(dst + 8 * pitch + 4 * step),
                         _mm_unpacklo_epi64(first3, second3));
        _mm_storeu_si128((__m128i *)(dst + 8 * pitch + 4 * step + 16),
                         _mm_unpacklo_epi64(third3, fourth3));
        _mm_storeu_si128((__m128i *)(dst + 12 * pitch + 4 * step),
                         _mm_unpackhi_epi64(first3, second3));
        _mm_storeu_si128((__m128i *)(dst + 12 * pitch + 4 * step + 16),
                         _mm_unpackhi_epi64(third3, fourth3));
        const __m128i first4 = src[8];
        const __m128i second4 = src[9];
        const __m128i third4 = src[24];
        const __m128i fourth4 = src[25];
        const __m128i first5 = src[10];
        const __m128i second5 = src[11];
        const __m128i third5 = src[26];
        const __m128i fourth5 = src[27];
        _mm_storeu_si128((__m128i *)(dst + 8 * step), _mm_unpacklo_epi64(first4, second4));
        _mm_storeu_si128((__m128i *)(dst + 8 * step + 16), _mm_unpacklo_epi64(third4, fourth4));
        _mm_storeu_si128((__m128i *)(dst + 4 * pitch + 8 * step),
                         _mm_unpackhi_epi64(first4, second4));
        _mm_storeu_si128((__m128i *)(dst + 4 * pitch + 8 * step + 16),
                         _mm_unpackhi_epi64(third4, fourth4));
        _mm_storeu_si128((__m128i *)(dst + 12 * step), _mm_unpacklo_epi64(first5, second5));
        _mm_storeu_si128((__m128i *)(dst + 12 * step + 16), _mm_unpacklo_epi64(third5, fourth5));
        _mm_storeu_si128((__m128i *)(dst + 4 * pitch + 12 * step),
                         _mm_unpackhi_epi64(first5, second5));
        _mm_storeu_si128((__m128i *)(dst + 4 * pitch + 12 * step + 16),
                         _mm_unpackhi_epi64(third5, fourth5));
        const __m128i first6 = src[12];
        const __m128i second6 = src[13];
        const __m128i third6 = src[28];
        const __m128i fourth6 = src[29];
        const __m128i first7 = src[14];
        const __m128i second7 = src[15];
        const __m128i third7 = src[30];
        const __m128i fourth7 = src[31];
        _mm_storeu_si128((__m128i *)(dst + 8 * pitch + 8 * step),
                         _mm_unpacklo_epi64(first6, second6));
        _mm_storeu_si128((__m128i *)(dst + 8 * pitch + 8 * step + 16),
                         _mm_unpacklo_epi64(third6, fourth6));
        _mm_storeu_si128((__m128i *)(dst + 12 * pitch + 8 * step),
                         _mm_unpackhi_epi64(first6, second6));
        _mm_storeu_si128((__m128i *)(dst + 12 * pitch + 8 * step + 16),
                         _mm_unpackhi_epi64(third6, fourth6));
        _mm_storeu_si128((__m128i *)(dst + 8 * pitch + 12 * step),
                         _mm_unpacklo_epi64(first7, second7));
        _mm_storeu_si128((__m128i *)(dst + 8 * pitch + 12 * step + 16),
                         _mm_unpacklo_epi64(third7, fourth7));
        _mm_storeu_si128((__m128i *)(dst + 12 * pitch + 12 * step),
                         _mm_unpackhi_epi64(first7, second7));
        _mm_storeu_si128((__m128i *)(dst + 12 * pitch + 12 * step + 16),
                         _mm_unpackhi_epi64(third7, fourth7));
        src += 32;
        dst += stride;
    } while (--bands != 0);
}
