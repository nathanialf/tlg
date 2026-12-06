/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"

/* derived name: the five coefficients of a second-order filter, each over
 * a0 (b0, b1, b2, a1, a2; FUN_00f05e30 keeps them at +0x4 and +0x18 of its
 * object): the filter of `type` at `frequency` (of 48000 a second) with the
 * amplitude `gain`: 1 a low shelf, 2 a high shelf (both of slope 1), any
 * other a low pass that does not read the gain; all zero when a0 is not
 * positive */
// NONMATCHING: 43/95, 408 bytes for 409, three compiles: the blocks, the frame
// and every operation are the base's; the residual is the order of the
// operations inside the three cases and the registers of the six values
// they hand on (scheduling and register class). The base keeps a1 in xmm0
// (the cosine's register: `vmulss xmm0, xmm0, [-2.0]` at 0xf0a0bc after `1 -
// cosine`) and b2 in xmm4, the build b2 in xmm0 and a1 in xmm4, and the
// base's cases run level by level (both products with the cosine, the four
// sums, then b1, a0, a2, b0, b2) where the build finishes b0 first.
// Measured: the coefficients behind a struct pointer sink all five stores
// and the SLP vectorizer joins four (402 bytes); a float pointer keeps the
// first store in each arm as the base does (MergedLoadStoreMotion sinkStore
// wants a GEP instruction for the address); the case written first is the
// one tested last (case 2 first gives the base's `cmp ebx, 1` first); the
// six values declared and assigned a0, a1, a2, b0, b1, b2 in every case is
// further off (35/95 at 410 bytes, round 944D, the third compile: a0 leaves
// xmm3 and the divisions run b0, b1, a1, store, b2, a2). Read from the two
// objects: in every block and in the divisions the base and this form
// differ by a1 and b2 trading places (the base divides b0, b1, a1, a2,
// store, b2; this form b0, b1, b2, a2, store, a1), and the base computes a1
// straight after the cosine's last use in all three cases.
void FUN_00f09f90(float *coefficients, int type, float frequency, float gain) /* derived name */
{
    const float omega = frequency * 6.2831855f / 48000.0f;
    const float sine = sinf(omega);
    const float cosine = cosf(omega);
    const float beta = 2.0f * sqrtf(gain);
    float b0;
    float b1;
    float b2;
    float a0;
    float a1;
    float a2;
    switch (type) {
    case 2:
        b0 = gain * ((gain + 1.0f) + (gain - 1.0f) * cosine + sine * beta);
        b1 = -2.0f * gain * ((gain - 1.0f) + (gain + 1.0f) * cosine);
        b2 = gain * ((gain + 1.0f) + (gain - 1.0f) * cosine - sine * beta);
        a0 = (gain + 1.0f) - (gain - 1.0f) * cosine + sine * beta;
        a1 = 2.0f * ((gain - 1.0f) - (gain + 1.0f) * cosine);
        a2 = (gain + 1.0f) - (gain - 1.0f) * cosine - sine * beta;
        break;
    case 1:
        b0 = gain * ((gain + 1.0f) - (gain - 1.0f) * cosine + sine * beta);
        b1 = 2.0f * gain * ((gain - 1.0f) - (gain + 1.0f) * cosine);
        b2 = gain * ((gain + 1.0f) - (gain - 1.0f) * cosine - sine * beta);
        a0 = (gain + 1.0f) + (gain - 1.0f) * cosine + sine * beta;
        a1 = -2.0f * ((gain - 1.0f) + (gain + 1.0f) * cosine);
        a2 = (gain + 1.0f) + (gain - 1.0f) * cosine - sine * beta;
        break;
    default:
        b0 = (1.0f - cosine) * 0.5f;
        b1 = 1.0f - cosine;
        b2 = (1.0f - cosine) * 0.5f;
        a0 = 1.0f + sine;
        a1 = -2.0f * cosine;
        a2 = 1.0f - sine;
        break;
    }
    if (a0 <= 0.0f) {
        coefficients[0] = 0.0f;
        coefficients[1] = 0.0f;
        coefficients[2] = 0.0f;
        coefficients[3] = 0.0f;
        coefficients[4] = 0.0f;
    } else {
        coefficients[0] = b0 / a0;
        coefficients[1] = b1 / a0;
        coefficients[2] = b2 / a0;
        coefficients[3] = a1 / a0;
        coefficients[4] = a2 / a0;
    }
}
