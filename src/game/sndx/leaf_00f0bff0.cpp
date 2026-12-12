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

// NONMATCHING: 214/281, 1142 bytes for 1142 (rounds 1779E to 1785E). Every block is the base's: the
// search, the copy's rest of the track walked from the found word (the base's guard, the found word's
// bytes and channels added before the first load), the zero tail and the vectorised total of the
// other formats. The configuration pointer is read once per track where the search loop starts
// (0xf0c070, after the track's channels test) and reused by the copy's walk after the out stores (the
// base's r14): the unit is built without strict aliasing, so a read of stream->config after the
// stores is a reload. The walk's head test is the base's (0xf0c1e8: a `for (;;)` with the test once
// loses it, round 1781E). The search loop adds the word's bytes to the size before the offset (the
// widened bytes and the bytes live together, 0xf0c0c6: one register more, so D_1557cd8's address is
// rematerialised in the loop, 0xf0c082); the walk works out the bytes before the channels (its
// hoisted bextr controls 0xb05 then 0x311, 0xf0c204). The offset is declared before the first
// channel: the base zeroes it first at the search's start (0xf0c055). Left, registers: the size's zero
// one instruction later than the base's (0xf0c077), the track's copies added into the offset's own
// register (0xf0c0fc: here the product's, then a copy), the other formats' loop (0xf0c130..), the
// walk's count load.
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
            size_t size = 0;
            for (u32 found = 0; found < trackChannels;) {
                const u32 *config = stream->config;
                const u32 word = config[index];
                u32 count = D_1557cd8[(word >> 17) & 7];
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
                                found += count;
                                if (found >= trackChannels)
                                    break;
                                const u32 next = config[++index];
                                bytes = (((next >> 5) & 0x7ff) + 1) << ((next >> 3) & 3);
                                count = D_1557cd8[(next >> 17) & 7];
                            }
                            offset += size * copy;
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
            offset += (tracks[track].copies - 1) * size;
        }
    } else {
        out->index = 0;
        out->offset = 0;
        out->rest = 0;
        out->word = 0;
        u32 first = 0;
        u32 before = 0;
        for (u32 track = 0; track < trackCount; ++track) {
            const u32 count = tracks[track].channels;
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
