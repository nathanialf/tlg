/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_memory.h"

/* derived names: a source of a sound file's bytes: its read callback at
 * +0x28 takes the source itself, the offset, a buffer, a size and where to
 * hand back the bytes' address (FUN_00f170d0's signature) */
struct Stream00f171c0 {
    u8 unknown0[0x28];
    int (*read)(Stream00f171c0 *self, unsigned offset, void *buffer, u64 size,
                const void **out); /* +0x28 */
};

/* derived names: where a chunk was found: its data's offset in the file and
 * its size */
struct Chunk00f171c0 {
    u32 offset; /* +0x0 */
    u32 size;   /* +0x4 */
};

/* derived name: the game's comparison of two blocks by their alignment
 * (sndx_memory.cpp; the link inlines it: its loops stay rolled, the word
 * loop's count compared with 4 at 0xf172e4, the literal read from memory) */
int compareMemory(const void *a, const void *b, unsigned long size);

/* derived names: a 32-bit field of a file stored big-endian (AIFF) or
 * little-endian (RIFF) */
static inline u32 readBigEndian32(const u8 *bytes)
{
    return bytes[0] << 24 | bytes[1] << 16 | bytes[2] << 8 | bytes[3];
}

static inline u32 readLittleEndian32(const u8 *bytes)
{
    return bytes[3] << 24 | bytes[2] << 16 | bytes[1] << 8 | bytes[0];
}

static const u32 kSxdfMagic = 0x46445853; /* "SXDF" */

/* derived name: the chunks of a sound file whose ids are given found: for
 * the format (0 a RIFF WAVE file, 1 an AIFF FORM file, 3 an SXDF file;
 * -1 for any other) the header read and checked (-8 when it is not the
 * format's), then each chunk's header read in turn to the end the header
 * gives; a chunk whose id (for a RIFF LIST, its list type) is one of the
 * `count` ids has its data's offset and size stored in that id's entry.
 * Returns 0, or the read's error. */
// NONMATCHING: 11/623, 2422 bytes for 1968 in a mini with compare_memory.cpp (now sndx_memory.cpp) (round 1780C, 3 compiles).
// The compares are the base's with compareMemory out of line and inlined by the link (single-unit,
// with it inline here, the unit stage unrolls the loops and folds the literals: 33/495, 1573 bytes).
// Left: the chunk loop is unswitched on `format == 3` here (two copies of the loop, four read calls
// for the base's three); the base keeps one loop and dispatches on the format in it (0xf176be): the
// unit's unswitch budget (cookbook 830: LUAnalysisCache::MaxSize is one budget for the whole unit; the
// class of FUN_00ee0d50 and FUN_00edd7f0): the base's unit is not known; the dispatch after the header's read tests 0 first here,
// the base 3, 1, then 0 with a failure (-1) for any other.
int FUN_00f171c0(Stream00f171c0 *stream, unsigned format, const char *const *ids,
                 Chunk00f171c0 *chunks, unsigned count)
{
    clearMemory(chunks, count * sizeof(Chunk00f171c0));
    unsigned offset = 12;
    if (format >= 2) {
        if (format != 3)
            return -1;
        offset = 0x60;
    }
    u8 buffer[0x60];
    const u8 *header;
    if (stream->read(stream, 0, buffer, offset, (const void **)&header) < 0)
        return -8;
    unsigned end;
    if (format == 3) {
        if (*(const u32 *)header != kSxdfMagic)
            return -8;
        end = *(const u32 *)(header + 8);
    } else if (format == 1) {
        if (compareMemory(header, "FORM", 4) != 0 || compareMemory(header + 8, "AIFF", 4) != 0)
            return -8;
        end = readBigEndian32(header + 4) + 8;
    } else if (format == 0) {
        if (compareMemory(header, "RIFF", 4) != 0 || compareMemory(header + 8, "WAVE", 4) != 0)
            return -8;
        end = readLittleEndian32(header + 4) + 8;
    } else {
        return -1;
    }
    int result = 0;
    while (offset < end) {
        u8 chunkBuffer[8];
        const u8 *chunk;
        result = stream->read(stream, offset, chunkBuffer, 8, (const void **)&chunk);
        if (result < 0)
            return result;
        offset += 8;
        const u8 *id = chunk;
        u32 size;
        if (format == 3) {
            size = *(const u32 *)(chunk + 4);
        } else if (format == 1) {
            size = readBigEndian32(chunk + 4);
        } else if (format == 0) {
            size = readLittleEndian32(chunk + 4);
            if (compareMemory(chunk, "LIST", 4) == 0) {
                u8 listType[4];
                result = stream->read(stream, offset, listType, 4, (const void **)&id);
                if (result < 0)
                    return result;
            }
        } else {
            return -1;
        }
        for (unsigned i = 0; i < count; i++) {
            if (compareMemory(id, ids[i], 4) == 0) {
                chunks[i].offset = offset;
                chunks[i].size = size;
                break;
            }
        }
        offset += (size + 1) & ~1u;
        result = 0;
    }
    return result;
}
