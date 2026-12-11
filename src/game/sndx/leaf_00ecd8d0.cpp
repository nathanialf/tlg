/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: a callback whose address FUN_00ec9630 stores in a request it
 * builds on its stack (lea at 0xec9a52): unless the request's flags at +0x20
 * have a bit of 0xc, passes the record at +0x8 to FUN_00f05e30 when a bit of
 * 0x3 is set, then that record and the pointer at +0x0 to FUN_00f06160;
 * returns 0. The types and the callees' return types are not traced. */
struct Request00ecd8d0 { /* derived name */
    void *unknown0;
    void *unknown8;
    u8 unknown10[0x10];
    unsigned unknown20;
};

struct Record00f05e30;                        /* derived name: leaf_00f05e30.cpp */
void FUN_00f05e30(Record00f05e30 *record);    /* derived name */
void FUN_00f06160(void *record, void *value); /* derived name */

int FUN_00ecd8d0(Request00ecd8d0 *request) /* derived name */
{
    unsigned flags = request->unknown20;
    if ((flags & 0xc) == 0) {
        void *record = request->unknown8;
        if (flags & 0x3) {
            FUN_00f05e30(static_cast<Record00f05e30 *>(record));
        }
        FUN_00f06160(record, request->unknown0);
    }
    return 0;
}

/* derived names: the record FUN_00ec9630 stores at +0x8 of the request it
 * builds with FUN_00ecd5e0 as the callback (lea at 0xec99b4, its +0x148):
 * the overdrive's two settings in decibels */
struct Overdrive00ecd5e0 { /* derived name */
    float drive;
    float level;
};

/* derived names: the decibel tables of the sndx runtime, read by
 * FUN_00ec18b0, FUN_00ecd910 and FUN_00ecf7f0 as well: 10^(dB/20) in whole
 * decibels from -144 dB, and 10^(f/20) in 128ths of a decibel */
extern const float D_15208f0[289];
extern const float D_1520d80[128];

/* derived name: a gain in decibels as a linear factor in 1024ths; 0 dB is
 * exactly 1024, -96 dB and below is silence */
static inline int gainOf00ecd5e0(float decibels) /* derived name */
{
    if (decibels == 0.0f) {
        return 0x400;
    }
    if (decibels <= -96.0f) {
        return 0;
    }
    decibels = decibels > -144.0f ? decibels : -144.0f;
    decibels = 144.0f < decibels ? 144.0f : decibels;
    float position = decibels + 144.0f;
    int whole = static_cast<int>(position);
    int fraction = static_cast<int>((position - static_cast<float>(whole)) * 128.0f);
    return static_cast<int>(D_15208f0[whole] * D_1520d80[fraction] * 1024.0f);
}

/* derived name: a 16-bit sample, saturated */
static inline short clip00ecd5e0(int value) /* derived name */
{
    if (value < -32768) {
        return -32768;
    }
    if (value > 32767) {
        return 32767;
    }
    return static_cast<short>(value);
}

/* derived name: the overdrive's callback, stored beside FUN_00ecd8d0's by
 * FUN_00ec9630: unless the request's flags at +0x20 have a bit of 0xc, each
 * of the eight channels' 256 samples is taken to 16 bits, raised by the
 * drive, shaped by the symmetrical soft clip (twice the input below a
 * third, 1 - (2 - 3x)^2 / 3 below two thirds, full scale above) and scaled
 * by the level; returns 0 */
// NONMATCHING: 764/751 bytes, the scalar part equal; in the vector loop the shaper's three arms blend 2x, curve, full scale where the base blends 2x, full scale, curve (the phi's incoming order) with the same `slt 0x5555` mask, so the loop's registers differ
int FUN_00ecd5e0(Request00ecd8d0 *request) /* derived name */
{
    if ((request->unknown20 & 0xc) == 0) {
        const Overdrive00ecd5e0 *overdrive =
            static_cast<const Overdrive00ecd5e0 *>(request->unknown8);
        float **channels = static_cast<float **>(request->unknown0);
        int drive = gainOf00ecd5e0(overdrive->drive * 3.0f);
        if (drive < 0) {
            drive = 0;
        } else if (drive > 0x8000) {
            drive = 0x8000;
        }
        int level = gainOf00ecd5e0(overdrive->level);
        if (level < 0) {
            level = 0;
        } else if (level > 0x8000) {
            level = 0x8000;
        }
        for (int channel = 0; channel < 8; channel++) {
            float *samples = channels[channel];
            for (int i = 0; i < 256; i++) {
                int input = (clip00ecd5e0(static_cast<int>(samples[i] * 32768.0f)) * drive) >> 10;
                int sign = input >> 31;
                int magnitude = (input + sign) ^ sign;
                int shaped;
                if (magnitude < 0x2aaa) {
                    shaped = input * 2;
                } else if (magnitude < 0x5555) {
                    unsigned rest = 0x10000 - 3 * magnitude;
                    int curve = 0x8000 - static_cast<int>((((rest * rest) >> 16) * 0x1555) >> 14);
                    shaped = input < 0 ? -curve : curve;
                } else {
                    shaped = input < 0 ? -32768 : 32767;
                }
                samples[i] = clip00ecd5e0((shaped * level) >> 10) * (1.0f / 32768.0f);
            }
        }
    }
    return 0;
}
