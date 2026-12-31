#ifndef TLG_SNDX_WAVEFORM_H
#define TLG_SNDX_WAVEFORM_H

#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_instance.h"
#include "tlg_sndx_part.h"
#include "tlg_sndx_player.h"
#include "tlg_sndx_settings05a8e0e0.h"
#include "tlg_sndx_stream00f00860.h"
#include "tlg_types.h"

/* derived names: a player of a waveform: its own fields follow the player */
struct WaveformPlayer00ef6640 { /* derived name */
    Player00edd500 player;
    SndxPart00f0b5d0 part; /* +0x3f0 */
    Link05a8e0e0 link;     /* +0x538: taken off its list when its stream stops (0xef766b) */
    u32 unknown550;        /* +0x550: over 1 the link is left where it is (0xef7661) */
    u8 unknown554[0x4];
    /* +0x558, +0x560: FUN_00ef9950 and the record itself, set where the pool is made
     * (FUN_00ef4670, 0xef47be) */
    void (*callback)(WaveformPlayer00ef6640 *self);
    WaveformPlayer00ef6640 *argument;
    Object00f00860 *stream; /* +0x568: the stream it plays from; may be null */
    const u8 *data;         /* +0x570: its waveform's bytes, 0 for its record's (0xef70b9) */
    u8 unknown578;
    u8 waveform;     /* +0x579: what its part is started with, as the next one (0xef6e5e) */
    u8 channels;     /* +0x57a */
    u8 unknown57b;   /* +0x57b: 0x80 set where it starts for an instance with flag 8 (0xef7523) */
    u32 dirtyGroups; /* +0x57c: groups its last steps left to be applied (0xef7728, 0xef7883) */
    s64 record;      /* +0x580: the waveform's record, a place in its object's data (0xef6dec) */
    u8 unknown588;
    /* +0x589: bit 0: a silent one is left alone, bit 2: stepped though it is stopped */
    u8 unknown589;
    u8 unknown58a; /* +0x58a: bit 0: its parameters 8 and 9 are left alone (0xef7bbb) */
    u8 unknown58b;
    u16 unknown58c; /* +0x58c: samples taken off the first frame's place (0xef7350) */
    u16 unknown58e; /* +0x58e: samples ahead of the first one (0xef7338) */
    u8 unknown590[0x2];
    u16 frameSamples; /* +0x592 */
    u8 unknown594[0x2];
    u16 frameSize; /* +0x596: bytes */
    /* +0x598: derived name: with its instance's +0x104 in 0 to 127, negative as it is */
    s8 priority;
    /* +0x599: derived name: 0 none, 1 to 127 one of the resource `id` names (0xef6eeb) */
    u8 bank;
    u8 unknown59a;
    u8 unknown59b;
    f32 gain;       /* +0x59c */
    f32 rate;       /* +0x5a0: its waveform's own, times its parameters' (0xef7db7) */
    u32 unknown5a4; /* +0x5a4: told to its parents where it starts (0xef8546) */
    u8 unknown5a8;
    u8 valueCount; /* +0x5a9 */
    u8 unknown5aa[0x2];
    u32 values[5];  /* +0x5ac */
    s32 first;      /* +0x5c0: the sample it is played from */
    u32 position;   /* +0x5c4: derived name: the sample it has come to (0xef8697, 0xef870f) */
    u32 unknown5c8; /* +0x5c8: a place stepped by the runtime's samples, in its loop (0xef8886) */
    u32 unknown5cc; /* +0x5cc: the most +0x5c8 comes to with no loop (0xef8891) */
    s32 end;        /* +0x5d0: the sample behind its last one */
    s32 loopBegin;  /* +0x5d4: negative where it has no loop (0xef66fc) */
    s32 loopEnd;    /* +0x5d8 */
    /* +0x5dc: derived name: the seconds of a sample, by its products (0xef88eb) */
    f32 samplePeriod;
    u32 ids[2];     /* +0x5e0: the start's own where idsPlace is 0 (0xef6e66) */
    s64 unknown5e8; /* a place in its object's data, `unknown601` things (0xef712b) */
    s64 unknown5f0; /* another, `unknown602` things (0xef715b) */
    s64 idsPlace;   /* +0x5f8: another, `idCount` ids */
    u8 idCount;     /* +0x600 */
    u8 unknown601;
    u8 unknown602;
    u8 unknown603;
    u8 unknown604[0x14];               /* +0x604: what its placement is given (0xef7b34) */
    PlacementWords00ed4be0 unknown618; /* +0x618: its own, used where its count is set (0xef7cfb) */
    u32 unknown628;                    /* +0x628 (0xef7b66) */
    u8 unknown62c[0x4];
    u64 played; /* +0x630: derived name: its first voice's samples at its last step (0xef885a) */
    u8 unknown638[0x8];
    s64 markers;     /* +0x640: derived name: a place in its object's data (0xef86d0) */
    u16 markerCount; /* +0x648: derived name (0xef86f9) */
    u16 marker;      /* +0x64a: derived name: the marker that comes next (0xef86f1) */
    u8 unknown64c[0x4];

    /* derived name: the address of a place in its object's data, 0 for none */
    const u8 *at(s64 place) const /* derived name */
    {
        return place ? player.object->base + place : 0;
    }

    /* derived name: the ids it is started and played with (0xef6e66, 0xef70fb) */
    const u32 *usedIds() const /* derived name */
    {
        const u32 *used = ids;
        if (idsPlace)
            used = reinterpret_cast<const u32 *>(player.object->base + idsPlace);
        return used;
    }

    /* +0x650: the place in its waveform the bytes at +0x658 stand for (0xef6cb0) */
    u64 headPlace;
    s64 head;     /* +0x658: the waveform's first bytes, a place in its object's data (0xef6bc7) */
    u64 headSize; /* +0x660 */
};

static_assert(offsetof(WaveformPlayer00ef6640, stream) == 0x568, "the stream");
static_assert(offsetof(WaveformPlayer00ef6640, loopBegin) == 0x5d4, "0xef66fc");
static_assert(sizeof(WaveformPlayer00ef6640) == 0x668, "FUN_00ef4670's stride");

void FUN_00ef8c60(WaveformPlayer00ef6640 *self, int, int); /* derived name */

#endif
