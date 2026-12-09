/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include <stddef.h>

#include "tlg_types.h"

extern const char D_15c3bfd[30]; /* "Unsupported wave format (%d)\n" */
extern const char D_15c3cf1[38]; /* "Invalid ATRAC9 configure data (%08X)\n" */

/* derived names: an ATRAC9 frame's samples by the configuration's rate
 * index, and the channels of each of its channel layouts */
extern const u16 D_1523c80[16];
extern const u8 D_1557cd8[8];

/* the report of sndx_player_wave.c (leaf_00ef8970.cpp) */
int FUN_00ef8b80(int code, int, int line, const char *format, ...); /* derived name */

/* derived names: a wave's sample data, reached through its bank */
struct Bank00ef9530 { /* derived name */
    u8 unknown0[0x20];
    u8 *data; /* +0x20 */
};

/* derived names: a block of an ATRAC9 wave's configuration: how many
 * channels it carries and how many times its frame size counts */
struct Track00ef9530 { /* derived name */
    u8 unknown0[0x4];
    u8 channels; /* +0x4 */
    u8 copies;   /* +0x5 */
    u8 unknown6[0x2];
};

/* derived names: a wave's record (0x668 bytes, FUN_00ef4670; the voice of
 * leaf_00ef8a70.cpp) as far as its format: the format and channel count,
 * the samples and bytes of one block and of one superframe of `frames`
 * blocks, the counts and loop points kept to whole blocks, and an ATRAC9
 * wave's configuration (inline or in the bank's data) and its tracks */
struct Wave00ef9530 { /* derived name */
    u8 unknown0[0xa0];
    Bank00ef9530 *bank; /* +0xa0 */
    u8 unknowna8[0x4d1];
    u8 format;   /* +0x579 */
    u8 channels; /* +0x57a */
    u8 unknown57b[0x10];
    u8 frames;             /* +0x58b */
    u16 unknown58c;        /* +0x58c */
    u16 unknown58e;        /* +0x58e */
    u16 blockSamples;      /* +0x590 */
    u16 superframeSamples; /* +0x592 */
    u16 blockBytes;        /* +0x594 */
    u16 superframeBytes;   /* +0x596 */
    u8 unknown598[0x28];
    u32 unknown5c0; /* +0x5c0 */
    u8 unknown5c4[0x8];
    u32 length;     /* +0x5cc */
    u32 unknown5d0; /* +0x5d0 */
    s32 loopStart;  /* +0x5d4 */
    s32 loopEnd;    /* +0x5d8 */
    u8 unknown5dc[0x4];
    u32 config[2];    /* +0x5e0: the configuration when it is not in the bank */
    u64 tracksOffset; /* +0x5e8: the tracks' offset in the bank's data, 0 for none */
    u8 unknown5f0[0x8];
    u64 configOffset; /* +0x5f8: the configuration's offset in the bank's data, 0 for none */
    u8 unknown600;    /* +0x600 */
    u8 trackCount;    /* +0x601 */
};

/* derived name: a count of samples raised to whole blocks */
static inline size_t wholeBlocks(size_t samples, size_t block) /* derived name */
{
    return (samples + block - 1) / block * block;
}

/* derived name: a wave's counts and loop kept to whole blocks of `block`
 * samples: the loop start lowered and its end raised, or no loop (-1) when
 * the loop is empty or starts before the wave */
static void alignToBlocks(Wave00ef9530 *wave, u32 block) /* derived name */
{
    wave->unknown5c0 = wholeBlocks(wave->unknown5c0, block);
    wave->length = wholeBlocks(wave->length, block);
    wave->unknown5d0 = wholeBlocks(wave->unknown5d0, block);
    if (wave->loopStart >= 0 && wave->loopStart < wave->loopEnd) {
        wave->loopStart = static_cast<u32>(wave->loopStart) / block * block;
        wave->loopEnd = (static_cast<u32>(wave->loopEnd) + block - 1) / block * block;
    } else {
        wave->loopStart = -1;
        wave->loopEnd = -1;
    }
}

/* derived name: a wave's block sizes from its format: PCM of 1, 2, 3, 4 or
 * 8 bytes a sample (one sample a block), ADPCM (28 samples in 16 bytes a
 * channel), format 34 (6 samples in 4 bytes a channel), ATRAC9 (66: the
 * frame from the configuration, each track's frames summed); formats 40
 * and 48 to 53 keep what they have. The superframe is `frames` blocks.
 * Another format is reported (-8) */
// NONMATCHING: 193/244, 1038 bytes for 1048 (mini with leaf_00ef8970.cpp; round 1646D, 6 compiles).
// Every format's case, the rounding and both arms of the ATRAC9 tracks are the base's: the zero store
// of blockBytes cloned into both arms by jump threading (the single track's count of 1 known, the
// bank's not), so the loop stores through a phi of the two addresses (`lea r13`; CodeGenPrepare does
// not fold an address with a phi use). Left: the base tests tracksOffset first and loads trackCount
// after it; here trackCount is read before the test (what keeps its zext out of LVI's reach) and
// SimplifyCFG merges the two tests into one `and` with the count first, then the inner loop's
// registers. Reading the count inside the condition (184/244, 1015 bytes) lets LVI see it nonzero:
// both arms thread to one target and the zero store stays in the join. Reading the tracks' address
// before the test merges the bank load with the configuration's (163/244)
int FUN_00ef9530(Wave00ef9530 *wave) /* derived name */
{
    switch (wave->format) {
    case 0:
    case 1:
        wave->blockBytes = wave->channels;
        wave->blockSamples = 1;
        break;
    case 4:
    case 5:
        wave->blockBytes = wave->channels * 2;
        wave->blockSamples = 1;
        break;
    case 8:
    case 9:
        wave->blockBytes = wave->channels * 3;
        wave->blockSamples = 1;
        break;
    case 12:
    case 13:
    case 16:
    case 17:
        wave->blockBytes = wave->channels * 4;
        wave->blockSamples = 1;
        break;
    case 20:
    case 21:
        wave->blockBytes = wave->channels * 8;
        wave->blockSamples = 1;
        break;
    case 32:
    case 33:
        wave->blockBytes = wave->channels * 16;
        wave->blockSamples = 28;
        alignToBlocks(wave, 28);
        break;
    case 34:
        wave->blockBytes = wave->channels * 4;
        wave->blockSamples = 6;
        alignToBlocks(wave, 6);
        break;
    case 40:
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
        break;
    case 66: {
        const u32 *config =
            wave->configOffset
                ? reinterpret_cast<const u32 *>(wave->bank->data + wave->configOffset)
                : wave->config;
        const u32 first = config[0];
        wave->frames = 1 << ((first >> 3) & 3);
        const u16 samples = D_1523c80[(first >> 20) & 0xf];
        wave->blockSamples = samples;
        wave->unknown58e = samples;
        wave->unknown58c = samples;
        const Track00ef9530 *tracks;
        u32 trackCount = wave->trackCount;
        Track00ef9530 single;
        if (wave->tracksOffset && trackCount != 0) {
            tracks = reinterpret_cast<const Track00ef9530 *>(wave->bank->data + wave->tracksOffset);
        } else {
            single.channels = wave->channels;
            single.copies = 1;
            tracks = &single;
            trackCount = 1;
        }
        wave->blockBytes = 0;
        u32 index = 0;
        for (u32 track = 0; track < trackCount; ++track) {
            const u32 channels = tracks[track].channels;
            for (u32 found = 0; found < channels;) {
                const u32 word = config[index];
                if ((word & 0xff000000) != 0xfe000000)
                    return FUN_00ef8b80(-8, 0, 317, D_15c3cf1, word);
                ++index;
                wave->blockBytes += tracks[track].copies * (((word >> 5) & 0x7ff) + 1);
                found += D_1557cd8[(word >> 17) & 7];
            }
        }
        break;
    }
    default:
        return FUN_00ef8b80(-8, 0, 339, D_15c3bfd, wave->format);
    }
    wave->superframeSamples = wave->blockSamples * wave->frames;
    wave->superframeBytes = wave->frames * wave->blockBytes;
    return 0;
}
