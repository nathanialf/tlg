/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include <stddef.h>

#include "tlg_types.h"

/* derived name: the channels of each ATRAC9 channel layout
 * (leaf_00ef9530.cpp) */
extern const u8 D_1557cd8[8];

/* derived names: a block of an ATRAC9 stream's configuration: how many
 * channels it carries and how many times its frame size counts
 * (leaf_00ef9530.cpp's Track00ef9530) */
struct Track00f0bff0 { /* derived name */
    u8 unknown0[0x4];
    u8 channels; /* +0x4 */
    u8 copies;   /* +0x5 */
    u8 unknown6[0x2];
};

/* derived names: the stream FUN_00ec6ca0 asks for each channel's place:
 * its format (66: ATRAC9), its block's bytes, the configuration words,
 * the tracks and, for each track, the copy in use */
struct Stream00f0bff0 { /* derived name */
    u8 unknown0[0x4];
    u32 format;     /* +0x4 */
    u32 blockBytes; /* +0x8 */
    u8 unknownc[0xcc];
    const u32 *config; /* +0xd8 */
    u8 unknowne0[0x8];
    const Track00f0bff0 *tracks; /* +0xe8 */
    u32 trackCount;              /* +0xf0 */
    u8 unknownf4[0x14];
    const u8 *copies; /* +0x108 */
};

/* derived names: where a channel is found: its channel in the
 * configuration word (or in all tracks), that word's channels (or all
 * channels), the word's index, the offset of its data in the block, the
 * bytes of the block after it and the word */
struct Channel00f0bff0 { /* derived name */
    u32 channel;         /* +0x0 */
    u32 channels;        /* +0x4 */
    u32 index;           /* +0x8 */
    u32 offset;          /* +0xc */
    u32 rest;            /* +0x10 */
    u32 word;            /* +0x14 */
};

// The configuration words are read once per track where the search starts (0xf0c070) and serve the
// copy's walk too (0xf0c224). That walk starts again from the found word (0xf0c1f3, 0xf0c1f6) and reads
// a next word only while channels are left (0xf0c1fc, 0xf0c249): its channel layout and its bytes are
// worked out as it is read (0xf0c22d, 0xf0c228), the layout's channels are looked up at their add
// (0xf0c23f). The size is kept in 64 bits (0xf0c0d0) and enters the offset as its low half,
// the first term of a 32-bit product (0xf0c0fc). The other formats' search holds a track's channels as
// the byte they are: its two range tests stay two branches, so its index is widened (0xf0c130, 0xf0c16a)
// and the total that starts from it reads the track again (0xf0c263 on).
/* derived name: an ATRAC9 stream's channel `channel` found in its
 * configuration words, track by track (a stream with no tracks has one of
 * `channels` channels); another format counts the channels of all tracks
 * and their copies. A channel not found is all zero */
void FUN_00f0bff0(const Stream00f0bff0 *stream, u32 channel, u8 channels, Channel00f0bff0 *out)
{
    const Track00f0bff0 *tracks = stream->tracks;
    u32 trackCount;
    Track00f0bff0 single;
    if (tracks) {
        trackCount = stream->trackCount;
    } else {
        single.channels = channels;
        single.copies = 1;
        tracks = &single;
        trackCount = 1;
    }
    if (stream->format == 66) {
        u32 index = 0;
        u32 offset = 0;
        u32 first = 0;
        for (u32 track = 0; track < trackCount; ++track) {
            const u32 trackChannels = tracks[track].channels;
            u32 found = 0;
            size_t size = 0;
            while (found < trackChannels) {
                const u32 *config = stream->config;
                u32 word = config[index];
                u32 layout = (word >> 17) & 7;
                const u32 count = D_1557cd8[layout];
                u32 bytes = (((word >> 5) & 0x7ff) + 1) << ((word >> 3) & 3);
                if (channel >= first && channel < first + count) {
                    out->channel = channel - first;
                    out->channels = count;
                    out->index = index;
                    out->rest = stream->blockBytes - bytes;
                    out->word = word;
                    if (stream->copies) {
                        u32 copy = tracks[track].copies - 1;
                        if (stream->copies[track] < copy)
                            copy = stream->copies[track];
                        if (copy) {
                            while (found < trackChannels) {
                                size += bytes;
                                found += D_1557cd8[layout];
                                if (found >= trackChannels)
                                    break;
                                word = config[++index];
                                layout = (word >> 17) & 7;
                                bytes = (((word >> 5) & 0x7ff) + 1) << ((word >> 3) & 3);
                            }
                            offset += (u32)size * copy;
                        }
                    }
                    out->offset = offset;
                    return;
                }
                found += count;
                size += bytes;
                offset += bytes;
                ++index;
                first += count;
            }
            offset += (u32)size * (tracks[track].copies - 1);
        }
    } else {
        out->index = 0;
        out->offset = 0;
        out->rest = 0;
        out->word = 0;
        u32 first = 0;
        u32 before = 0;
        for (u32 track = 0; track < trackCount; ++track) {
            const u8 count = tracks[track].channels;
            if (channel >= first && channel < first + count) {
                out->channel = channel - first + before;
                for (; track < trackCount; ++track)
                    before += tracks[track].channels * tracks[track].copies;
                out->channels = before;
                return;
            }
            before += tracks[track].copies * count;
            first += count;
        }
    }
    out->channel = 0;
    out->channels = 0;
    out->index = 0;
    out->offset = 0;
    out->rest = 0;
    out->word = 0;
}
