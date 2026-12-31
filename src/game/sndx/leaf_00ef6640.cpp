/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_instance.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_part.h"
#include "tlg_sndx_placement.h"
#include "tlg_sndx_player.h"
#include "tlg_sndx_record05a8e170.h"
#include "tlg_sndx_settings05a8e0e0.h"
#include "tlg_sndx_waveform.h"
#include "tlg_sndx_slot.h"
#include "tlg_sndx_start.h"
#include "tlg_sndx_stream00f00860.h"
#include "tlg_sndx_voice.h"
#include "tlg_types.h"

/* derived names: what a waveform's record begins with (0xef6e39) */
struct WaveformRecord00ef6640 { /* derived name */
    u8 flags;                   /* 8: started as if its player's +0xb3 were 1 */
    u8 unknown1[0x23];
    s32 data; /* +0x24: its bytes, an offset from this slot (0: none) (0xef70ca) */
};

/* derived names: a run of a waveform's bytes to be played (0xef7374 to 0xef73a2) */
struct WaveformBlock00ef6640 { /* derived name */
    const u8 *data;
    u64 size;     /* +0x8 */
    u8 unknown10; /* +0x10 */
    u8 once;      /* +0x11: derived name: 0 for the run a loop repeats (0xef739b, 0xef73ee) */
    u16 skip;     /* +0x12: derived name: the samples left out of its first frame */
    u32 samples;  /* +0x14: derived name */
};

/* derived names: what the event 0 of a part is sent with (0xef70e5 to 0xef71a7) */
struct WaveformPlay00ef6640 { /* derived name */
    u32 unknown0;
    u32 waveform;
    u32 frameSize;
    WaveformBlock00ef6640 blocks[8]; /* +0x10 */
    u32 blockCount;                  /* +0xd0 */
    const u32 *ids;                  /* +0xd8 */
    u32 idCount;
    const void *unknowne8;
    u32 unknownf0;
    const void *unknownf8;
    u32 unknown100;
    const void *unknown108;
};

static_assert(offsetof(WaveformPlay00ef6640, unknown108) == 0x108, "0xef71a7");

/* derived names: what the event 3 is sent with (0xef7473 to 0xef74b9); the count of its values'
 * places is taken from the player's own (+0x5ac to +0x5c0) */
struct WaveformValues00ef6640 { /* derived name */
    u32 unknown0;
    u32 count;
    u32 values[5];
};

/* derived names: a marker of a waveform, told as the play comes to it (0xef8720 to 0xef877f) */
struct WaveformMarker00ef6640 { /* derived name */
    u32 position;
    u32 id;
    s32 name; /* +0x8: an offset from this slot (0: none) */
};

/* derived names: what a waveform that starts tells the players above it (0xef8527 to 0xef85aa) */
struct WaveformStarted00ef6640 { /* derived name */
    Object00efb0a0 *object;
    u32 waveform;    /* +0x8 */
    u32 unknownc;    /* +0xc: the player's +0x5a4 */
    u32 channels;    /* +0x10 */
    u32 unknown14;   /* +0x14: the player's +0x5cc */
    s32 first;       /* +0x18 */
    s32 loopBegin;   /* +0x1c */
    s32 loopEnd;     /* +0x20 */
    u32 markerCount; /* +0x24 */
    s64 markers;     /* +0x28 */
};

int FUN_00ef8b80(int code, int, int line, const char *format, ...); /* derived name */
void FUN_00ed1a40(void *buffer, const void *data, u64 size);        /* derived name */
extern const f32 D_1522560[]; /* derived name: 2 to the octave, by the semitone from -144 */
extern const f32 D_1522870[]; /* derived name: 2 to the 128th of a semitone */

void FUN_00ef9110(Placement00ef9110 *placement, const Parameters00edb7d0 *parameters,
                  u32 id);                                            /* derived name */
int FUN_00efb0a0(Object00efb0a0 *object);                             /* derived name */
int FUN_00edc860(Player00edd500 *player);                             /* derived name */
int FUN_00f00860(Object00f00860 *object);                             /* derived name */
int FUN_00ec62a0(SndxPart00f0b5d0 *part, const Start00ec8cf0 *start); /* derived name */
int FUN_00eff2a0(u32 id, bool registered, const char *caller,
                 Entry05a8e0d8 **entry);                               /* derived name */
int FUN_00ec6ca0(SndxPart00f0b5d0 *part, u32 event, const void *data); /* derived name */
int FUN_00ec6590(SndxPart00f0b5d0 *part, u32 event);                   /* derived name */
void FUN_00f01930(Object00f00860 *object, u64 count);                  /* derived name */

/* derived name: whether two runs of bytes share one (0xef6905, 0xef6955) */
static inline bool runsOverlap(const u8 *a, u64 aSize, const u8 *b, u64 bSize) /* derived name */
{
    return (a >= b && b + bSize > a) || (b >= a && a + aSize > b);
}

/* derived name: whether a slot in use of any pool lies over the run */
static inline bool slotInUse(const u8 *data, u64 size) /* derived name */
{
    SlotPool00f004c0 *pool;
    u32 i;
    for (pool = static_cast<SlotPool00f004c0 *>(D_5a8e0e0->poolRing.prev->owner); pool;
         pool = static_cast<SlotPool00f004c0 *>(pool->link.prev->owner)) {
        if (!runsOverlap(data, size, pool->data, pool->size))
            continue;
        for (i = 0; i < pool->capacity; ++i) {
            if (pool->bits.test(i) &&
                runsOverlap(data, size, pool->data + i * pool->stride, pool->stride))
                return true;
        }
    }
    return false;
}

/* derived name: a free slot of a pool of id `id`: 0, or -4 when there is none; `pools` counts
 * the pools of that id it has looked in */
static inline int slotFind(Slot00f004c0 *slot, u32 id, u32 *pools) /* derived name */
{
    SlotPool00f004c0 *pool;
    u32 i;
    for (pool = static_cast<SlotPool00f004c0 *>(D_5a8e0e0->poolRing.prev->owner); pool;
         pool = static_cast<SlotPool00f004c0 *>(pool->link.prev->owner)) {
        if (pool->id != id)
            continue;
        ++*pools;
        if (pool->used < 0)
            continue;
        for (i = 0; i < pool->capacity; ++i) {
            if (pool->bits.test(i) || slotInUse(pool->data + i * pool->stride, pool->stride))
                continue;
            pool->bits.words[i >> 5] |= 1u << (i & 31);
            ++pool->used;
            slot->pool = pool;
            slot->index = i;
            slot->data = pool->data + i * pool->stride;
            slot->size = pool->stride;
            slot->unknown20 = pool->stride;
            return 0;
        }
    }
    return -4;
}

/* derived name: a count of bytes cut to whole frames of `frame` (0xef6b32, 0xef6b53, 0xef6b72) */
static inline u64 wholeFrames(u32 size, u64 frame) /* derived name */
{
    return size - size % frame;
}

/* derived name: slotFind under the pools' lock */
static inline int slotTake(Slot00f004c0 *slot, u32 id, u32 *pools) /* derived name */
{
    int result;
    slot->pool = 0;
    slot->index = 0;
    sndxSpinLock(&D_5a8e0e0->lock);
    result = slotFind(slot, id, pools);
    sndxSpinUnlock(&D_5a8e0e0->lock);
    return result;
}

/* derived name: a stream's block filled from the first bytes of what it plays, when it stands at
 * `place` and nothing of it has been played */
static inline void streamFill(Object00f00860 *stream, const void *data, u64 place,
                              u64 size) /* derived name */
{
    Mark00f01930 *mark;
    sndxSpinLock(&stream->lock);
    mark = &stream->marks[stream->mark];
    if (size && !stream->unknownc0 && mark->unknown10 == place) {
        Slot00f004c0 *block = &stream->blocks[stream->writeBlock];
        u32 count = smaller(block->size - stream->writeOffset, stream->limit - stream->queued);
        count -= count % stream->unknown48;
        count = smaller(count, mark->unknown18);
        count = smaller(count, size);
        FUN_00ed1a40(block->data + stream->writeOffset, data, count);
        FUN_00f01930(stream, count);
        stream->unknownc0 += count;
        FUN_00f01a70(stream, mark->unknown18, mark->unknown20, mark->unknown28);
    }
    sndxSpinUnlock(&stream->lock);
}

/* derived name: the place in the table of the resource `id`, or an error's code (0xef6f00) */
static inline int resourceIndex(u32 id) /* derived name */
{
    /* volatile: the callers' count other threads change, as read: stored at 0xef6f0b, read again at
     * 0xef6f19 (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the value to exchange it for (tlg_sndx_lock.h) */
    volatile s32 next;
    Entry05a8e0d8 *entry;
    int result;
    if (sndxEnter(current, next) < 0)
        return -3;
    result = FUN_00eff2a0(id, false, 0, &entry);
    if (result >= 0) {
        result = entry->index;
        sndxResourceRelease(entry);
    }
    if (sndxLeave(current, next) < 0)
        return -3;
    return result;
}

/* derived name: the frames that hold `samples` samples from `begin` on (0xef7332, 0xef73a9,
 * 0xef73f9) */
static inline void blockSet(WaveformBlock00ef6640 *block, const WaveformPlayer00ef6640 *self,
                            const u8 *data, u32 first, u32 samples, bool once) /* derived name */
{
    const u32 begin = first + self->unknown58e;
    const u32 frame = (begin - self->unknown58c) / self->frameSamples;
    const u32 end = (begin + samples + self->frameSamples - 1) / self->frameSamples;
    const u64 place = static_cast<u64>(self->frameSize) * frame;
    block->data = data + place;
    block->size = static_cast<u64>(self->frameSize) * end - place;
    block->skip = begin - frame * self->frameSamples;
    block->samples = samples;
    block->once = once;
    block->unknown10 = 0;
}

/* derived name: what every event 0 of a waveform carries beside its blocks (0xef70e5 to 0xef71a7,
 * 0xef78c9 to 0xef79a4) */
static inline void playDescribe(WaveformPlay00ef6640 *play,
                                const WaveformPlayer00ef6640 *self) /* derived name */
{
    play->waveform = self->waveform;
    play->frameSize = self->frameSize;
    play->ids = self->usedIds();
    play->idCount = self->idCount;
    play->unknowne8 = self->at(self->unknown5e8);
    play->unknownf0 = self->unknown601;
    play->unknownf8 = self->at(self->unknown5f0);
    play->unknown100 = self->unknown602;
    play->unknown108 = self->player.owner->unknownF2 & 8 ? self->player.owner->unknown4b8 : 0;
}

/* derived name: the instance told of the markers in the next `count` samples (0xef86c1 to
 * 0xef8811) */
static inline void markersTell(WaveformPlayer00ef6640 *self, u32 count) /* derived name */
{
    const WaveformMarker00ef6640 *markers;
    FUN_00efb0a0(self->player.object);
    markers = reinterpret_cast<const WaveformMarker00ef6640 *>(self->at(self->markers));
    if (markers) {
        const u32 begin = self->position;
        const u32 end = begin + count;
        u32 i;
        for (i = self->marker; i < self->markerCount; ++i) {
            const WaveformMarker00ef6640 *marker = &markers[i];
            SndxInstance05a8e008 *owner = self->player.owner;
            if (end <= marker->position)
                break;
            if (begin <= marker->position && owner->notify)
                owner->notify(owner->handle, 0, marker->position, marker->id,
                              marker->name
                                  ? reinterpret_cast<const char *>(&marker->name) + marker->name
                                  : "",
                              owner->notifyContext);
        }
        self->marker = i;
    }
    sndxObjectReadUnlock(self->player.object);
}

/* derived name: the whole of a waveform given to its part (0xef70b3 to 0xef7470) */
static inline void waveformPlay(WaveformPlayer00ef6640 *self,
                                const WaveformRecord00ef6640 *record) /* derived name */
{
    WaveformPlay00ef6640 play;
    s32 loop;
    const u8 *data = self->data;
    if (record && !data)
        data = record->data ? reinterpret_cast<const u8 *>(&record->data) + record->data : 0;
    playDescribe(&play, self);
    switch (play.waveform) {
    case 0:
    case 1:
    case 4:
    case 5:
    case 8:
    case 9:
    case 12:
    case 13:
    case 16:
    case 17:
    case 20:
    case 21:
    case 32:
    case 33:
    case 34:
    case 66:
        play.unknown0 = 0;
        loop = self->loopEnd - self->loopBegin;
        if (loop > 0) {
            play.blockCount = 2;
            blockSet(&play.blocks[0], self, data, self->first, self->loopEnd - self->first, true);
            blockSet(&play.blocks[1], self, data, self->loopBegin, loop, false);
        } else {
            play.blockCount = 1;
            blockSet(&play.blocks[0], self, data, self->first, self->end - self->first, true);
        }
        break;
    case 40:
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
        play.unknown0 = 0;
        play.blockCount = 1;
        play.blocks[0].data = 0;
        play.blocks[0].size = 0;
        play.blocks[0].skip = 0;
        play.blocks[0].samples = 0xffffffff;
        play.blocks[0].once = 0;
        play.blocks[0].unknown10 = 0;
        break;
    default:
        FUN_00ef8b80(-8, 0, 1662, "Unsupported wave format (%d)", play.waveform);
        return;
    }
    FUN_00ec6ca0(&self->part, 0, &play);
}

/* derived name: a waveform player started once that is due: its stream given a block and its first
 * bytes, its part its ids, its blocks and its values; `apply` set where it was (every other way
 * out goes on at 0xef752e) */
static inline void waveformStart(WaveformPlayer00ef6640 *self, bool *apply) /* derived name */
{
    Object00f00860 *stream;
    SndxInstance05a8e008 *owner;
    const WaveformRecord00ef6640 *record;
    Start00ec8cf0 start;
    u64 queued;
    s32 priority;
    int result;
    if (self->player.unknownb4 & 2 && !(self->unknown589 & 4))
        return;
    if (self->unknown589 & 1) {
        Parameters00edb7d0 parameters;
        f32 gain;
        f32 volume;
        f32 unknown3;
        f32 unknown4;
        f32 unknown24;
        FUN_00edca40(&self->player, &parameters);
        gain = self->gain;
        volume = parameters.value(1);
        unknown3 = parameters.value(3);
        unknown4 = parameters.value(4);
        unknown24 = parameters.value(24);
        if (self->loopBegin >= 0 && gain * volume * unknown3 * unknown4 * unknown24 == 0.0f)
            return;
    }
    stream = self->stream;
    if (stream) {
        if (stream->result < 0) {
            self->player.owner->unknown30 = stream->result;
            self->player.unknownb4 |= 0x102;
            return;
        }
        if (!stream->queued && !stream->markCount && stream->unknown3a) {
            self->player.unknownb4 |= 0x102;
            return;
        }
        if (!stream->blockCount) {
            Slot00f004c0 *block;
            u32 pools = 0;
            u8 *data;
            u64 size;
            int result = slotTake(stream->blocks, self->player.owner->streamPool, &pools);
            if (!pools || result < 0) {
                FUN_00f004c0(stream->blocks);
                if (!pools) {
                    FUN_00ef8b80(-11, 0, 1897, "Unregistered stream buffer pool ID (%d)",
                                 self->player.owner->streamPool);
                    self->player.unknownb4 |= 0x102;
                }
                return;
            }
            stream->blockCount = 1;
            block = stream->blocks;
            data = block->data + stream->alignment - 1;
            data -= reinterpret_cast<u64>(data) % stream->alignment;
            size = block->data + block->size - data;
            size -= size % stream->unknown48;
            block->data = data;
            block->size = size;
            block->unknown20 = size;
            stream->limit = size;
            if (block->pool) {
                stream->unknown80 = wholeFrames(size * block->pool->unknown68, stream->unknown48);
                stream->unknown88 = wholeFrames(size * block->pool->unknown6c, stream->unknown48);
                stream->unknown90 = wholeFrames(size * block->pool->unknown70, stream->unknown48);
            } else {
                stream->unknown80 = size / 2 - size / 2 % stream->unknown48;
                stream->unknown88 = size;
                stream->unknown90 = size;
            }
        }
        if (self->headSize) {
            const u8 *head;
            FUN_00efb0a0(self->player.object);
            head = self->head ? self->player.object->base + self->head : 0;
            if (head && self->stream)
                streamFill(self->stream, head, self->headPlace, self->headSize);
            sndxObjectReadUnlock(self->player.object);
        }
        if (FUN_00f00ae0(self->stream, &queued) < 0) {
            self->player.unknownb4 |= 0x102;
            return;
        }
        if (!queued) {
            u64 left;
            if (self->unknown578 == 1 && !self->player.parent && !self->unknown588 &&
                FUN_00f00ae0(self->stream, &left) >= 0 && self->stream) {
                const u64 size = self->stream->blocks->size;
                owner = self->player.owner;
                if (left * 2 < size && owner->notify)
                    owner->notify(owner->handle, 0x30, left, size, 0, owner->notifyContext);
            }
            return;
        }
    }
    record = reinterpret_cast<const WaveformRecord00ef6640 *>(
        self->record ? self->player.object->base + self->record : 0);
    owner = self->player.owner;
    priority = self->priority;
    if (priority >= 0) {
        priority += owner->unknown104;
        priority = priority < 0 ? 0 : (priority > 127 ? 127 : priority);
    }
    if (record)
        start.unknown0 = record->flags & 8 ? 1 : self->player.unknownb3;
    else
        start.unknown0 = 0;
    start.waveform = self->waveform;
    start.ids = self->usedIds();
    start.count = self->idCount;
    start.channels = self->channels;
    start.unknown18 = priority;
    start.levels.unknown0 = self->bank;
    start.levels.unknown4 = self->unknown59a;
    start.levels.unknown8 = self->unknown59b;
    if (!start.levels.unknown0) {
        start.levels.unknown0 = 0;
        start.levels.unknown4 = 0;
        start.levels.unknown8 = 0;
    } else if (start.levels.unknown0 > 0 && start.levels.unknown0 < 128) {
        const int index = resourceIndex(self->player.id);
        start.levels.unknown0 = self->bank | index << 16;
        start.levels.unknown4 = self->unknown59a;
        start.levels.unknown8 = self->unknown59b;
    } else {
        start.levels.unknown0 = self->bank | -1 << 16;
        start.levels.unknown4 = self->unknown59a;
        start.levels.unknown8 = self->unknown59b;
    }
    start.levels.unknownc = owner->categoryFlags;
    start.source = owner;
    result = FUN_00ec62a0(&self->part, &start);
    if (result >= 0) {
        WaveformValues00ef6640 values;
        u32 i;
        if (self->stream)
            FUN_00ef8c60(self, 1, 0);
        else
            waveformPlay(self, record);
        values.unknown0 = self->unknown5a8;
        values.count = self->valueCount;
        for (i = 0; i < values.count; ++i)
            values.values[i] = self->values[i];
        FUN_00ec6ca0(&self->part, 3, &values);
        FUN_00ec6ca0(&self->part, 16, 0);
        self->player.parameters.dirtyGroups = 0xffffffff;
        result = 0;
    }
    self->player.unknownb4 |= result < 0 ? static_cast<u16>(0x102) : static_cast<u16>(2);
    self->unknown589 &= ~4;
    if (self->player.owner->flags & 8 || self->player.unknownb2)
        self->unknown57b |= 0x80;
    *apply = true;
}

/* NONMATCHING: unit alone, not linked: 9071 bytes of 8997, 1870 instructions of 1871, 1304 of them
 * the base's. Left: the registers and the slots, the bank's range
 * test (0xef6eeb), the flags' or (0xef74eb), the order of the compare at 0xef6905 */
/* derived name: a waveform player's step */
int FUN_00ef6640(WaveformPlayer00ef6640 *self, bool apply, f32 elapsed) /* derived name */
{
    Parameters00edb7d0 parameters;
    SndxPart00f0b5d0 *part;
    SndxInstance05a8e008 *owner;
    Object00f00860 *stream;
    u32 flags;
    u32 groups;
    u32 changed;
    u32 events;
    s32 result;
    u32 i;
    bool playing;
    waveformStart(self, &apply);
    if ((!(self->player.unknownb4 & 2) || self->unknown589 & 4) &&
        !(self->player.parameters.unknown28 & 0x48)) {
        self->unknown57b |= self->player.parameters.unknown28 & ~self->player.parameters.unknown29;
        if (apply) {
            FUN_00edca40(&self->player, &parameters);
            self->dirtyGroups |= parameters.dirtyGroups;
        }
        return 0;
    }
    part = &self->part;
    flags = 0;
    playing = false;
    for (i = 0; i < part->pending; ++i) {
        if (part->others[i]) {
            const u32 state = part->others[i]->flags;
            if (!(state & 0x100))
                playing = true;
            flags |= state;
        }
    }
    if (playing)
        flags &= ~0x100;
    else
        flags |= 0x100;
    if (part->mode == 1 && part->stopped == D_5a8e170->unknown17c0)
        flags &= ~0x100;
    stream = self->stream;
    result = stream ? stream->result : 0;
    if (flags & 1 && (flags & 0x100 || result < 0)) {
        if (part->state || part->pending)
            FUN_00f0b5d0(part, 0);
        stream = self->stream;
        if (stream) {
            if (result < 0)
                self->player.owner->unknown30 = result;
            if (self->unknown550 <= 1)
                linkRemove(&self->link);
            if (!stream->stopped) {
                if (stream->callbacks && stream->callbacks->stop)
                    stream->callbacks->stop(stream->id, stream->unknownd0, stream->unknownd8);
                stream->stopped = 1;
            }
        }
    }
    if (flags & 0x10)
        self->player.owner->unknownF8 = 1;
    stream = self->stream;
    owner = self->player.owner;
    if (!stream || stream->written)
        owner->unknownF6 = 1;
    if (owner->flags & 8 || self->player.unknownb2) {
        f32 peak = 0.0f;
        for (i = 0; i < part->state; ++i) {
            if (part->voices[i])
                peak = part->voices[i]->peak > peak ? part->voices[i]->peak : peak;
        }
        for (i = 0; i < part->pending; ++i) {
            if (part->others[i])
                peak = part->others[i]->peak > peak ? part->others[i]->peak : peak;
        }
        owner->unknown4cc = peak > owner->unknown4cc ? peak : owner->unknown4cc;
        self->player.unknown2d4 = peak;
    }
    if (flags & 0x100 && !self->player.children.prev->player &&
        (!stream || (FUN_00f00860(stream), !stream->unknownd0) || !stream->unknownc8)) {
        FUN_00edc860(&self->player);
        return 0;
    }
    if (!(self->player.unknownb4 & 2) &&
        self->player.parameters.unknown28 & ~self->player.parameters.unknown29 & 0x48) {
        FUN_00edc860(&self->player);
        return 0;
    }
    if (apply || self->dirtyGroups || self->unknown589 & 2) {
        FUN_00edca40(&self->player, &parameters);
        groups = self->dirtyGroups | parameters.dirtyGroups;
        changed = parameters.changedGroups;
        self->dirtyGroups = 0;
        if (groups & changed & 0x80) {
            WaveformPlay00ef6640 play;
            play.unknown0 = 4;
            play.blockCount = 0;
            playDescribe(&play, self);
            FUN_00ec6ca0(part, 0, &play);
        }
        if (groups & 0x321 || self->unknown589 & 2) {
            Placement00ef9110 placement;
            f32 level;
            owner = self->player.owner;
            placement.unknown0 = parameters.value(0);
            level = self->gain * parameters.value(1) * parameters.value(4) * parameters.value(24);
            if (owner->unknownF2 & 0x10 && self->player.unknownb0 < 16)
                level *= owner->unknown4d0[self->player.unknownb0] * (1.0f / 128);
            self->player.unknown2d8 = level;
            level *= parameters.value(3);
            if (self->unknown589 & 1 && level == 0.0f && !self->stream) {
                if (self->unknown589 & 2) {
                    if (part->state || part->pending)
                        FUN_00f0b5d0(part, 0);
                    if (self->loopBegin >= 0) {
                        self->unknown589 |= 4;
                        self->unknown57b |= 1;
                    }
                    return 0;
                }
                self->unknown589 |= 2;
            } else {
                self->unknown589 &= ~2;
            }
            placement.unknown4 = level * parameters.value(5);
            placement.unknown8 = level * parameters.value(6);
            placement.unknownc = parameters.value(7);
            placement.unknown10 = owner->unknownF2 & 2 ? owner->unknown488 : 0;
            placement.unknown18 = self->unknown604;
            placement.unknown20 = owner->unknownF2 & 4 ? owner->unknown4a8 : 0;
            placement.unknown28 = self->unknown628;
            placement.direction = parameters.value(10) + parameters.value(25);
            placement.level = parameters.value(11);
            if (self->unknown58a & 1) {
                placement.unknown2c = 0.0f;
                placement.unknown30 = 1.0f;
            } else {
                placement.unknown2c = parameters.value(8);
                placement.unknown30 = parameters.value(9);
            }
            placement.unknown3c = parameters.value(12);
            placement.unknown40 = parameters.value(13);
            placement.elevation = parameters.value(14);
            placement.unknown48 = parameters.value(15);
            placement.unknown4c = parameters.value(34);
            placement.unknown50 = parameters.value(27);
            if (groups & 0x100)
                FUN_00ef9110(&placement, &parameters, 28);
            if (groups & 0x200)
                FUN_00ef9110(&placement, &parameters, 31);
            if (owner->unknownF2 & 1)
                placement.unknown58 = &owner->unknown498;
            else if (self->unknown618.count)
                placement.unknown58 = &self->unknown618;
            else
                placement.unknown58 = &D_57adae0[self->channels];
            FUN_00ec6ca0(part, 1, &placement);
        }
        if (groups & 0x42) {
            f32 semitones = (self->waveform == 40 ? 0.0f : parameters.value(2)) +
                            parameters.value(17) + parameters.value(26);
            f32 rate = self->rate;
            s32 step = semitones * 128.0f;
            step = step < -0x4800 ? 0 : (step > 0x1800 ? 0x1800 : step) + 0x4800;
            rate = D_1522560[step >> 7] * D_1522870[step & 127] * (parameters.value(16) * rate);
            self->player.unknown3e8 = rate;
            FUN_00ec6ca0(part, 2, &rate);
        }
        if (groups & 0x10) {
            f32 levels[2];
            levels[0] = parameters.value(22);
            levels[1] = parameters.value(23);
            FUN_00ec6ca0(part, 5, levels);
        }
        if (groups & 0xff0000 && changed & 0xff0000) {
            for (i = 0; i < 8; ++i) {
                if (groups & 1u << (16 + i)) {
                    Filter00ee6440 filter;
                    filter.kind = parameters.value(35 + i);
                    filter.unknown4 = parameters.value(43 + i);
                    filter.unknown8 = parameters.value(51 + i);
                    filter.unknownc = parameters.value(59 + i);
                    filter.unknown10 = parameters.value(67 + i);
                    FUN_00ec6ca0(part, 7 + i, &filter);
                }
            }
        }
        if (groups & 0xff000000 && changed & 0xff000000) {
            for (i = 0; i < 8; ++i) {
                if (groups & 1u << (24 + i)) {
                    Send00ee6440 send;
                    send.target = parameters.value(75 + i);
                    send.level = parameters.value(83 + i);
                    FUN_00ec6ca0(part, 17 + i, &send);
                }
            }
        }
        if (groups & changed & 0x400) {
            Values00ee6440 values;
            u64 id;
            values.set = 0;
            values.changed = 0;
            for (id = 91; id < 107; ++id) {
                values.values[id - 91] = parameterOf(&parameters, id);
                if (parameters.isSet(id))
                    values.set |= 1ul << (id - 91);
                if (parameters.isChanged(id))
                    values.changed |= 1ul << (id - 91);
            }
            FUN_00ec6ca0(part, 26, &values);
        }
    }
    if (self->player.unknown3e0 > 0.0f && !(self->player.parameters.unknown28 & 0x4a)) {
        self->player.unknown3e4 += elapsed * self->player.unknown3e8;
        if (self->player.unknown3e4 >= self->player.unknown3e0)
            self->player.parameters.unknown28 |= 8;
    }
    events =
        (self->player.parameters.unknown28 & ~self->player.parameters.unknown29) | self->unknown57b;
    self->unknown57b = 0;
    for (i = 0; events && i < 8; ++i, events >>= 1) {
        if (!(events & 1))
            continue;
        FUN_00ec6590(part, i);
        if (i)
            continue;
        if (self->stream && self->unknown550 <= 1)
            linkMove(&D_5a8e170->waveforms[self->unknown550], &self->link);
        if (self->player.unknownb2) {
            WaveformStarted00ef6640 started;
            Player00edd500 *child;
            Player00edd500 *parent;
            started.object = self->player.object;
            started.waveform = self->waveform;
            started.unknownc = self->unknown5a4;
            started.channels = self->channels;
            started.unknown14 = self->unknown5cc;
            started.first = self->first;
            started.loopBegin = self->loopBegin;
            started.loopEnd = self->loopEnd;
            started.markerCount = self->markerCount;
            started.markers = self->markers;
            child = &self->player;
            for (parent = child->parent; parent; parent = parent->parent) {
                if (parent->ops->ask &&
                    parent->ops->ask(parent, &self->player, child, 0, &started) == 1)
                    break;
                child = parent;
            }
        }
    }
    if (!self->player.parent || self->player.owner->setup.head.kind == 2 ||
        self->player.unknownb2) {
        const u64 samples = part->pending ? part->others[0]->decoded[0] : 0;
        const u32 steps = samples - self->played;
        f64 period;
        u32 done;
        u32 count;
        for (done = 0; done < steps; done += count) {
            bool turned = false;
            count = steps - done;
            if (self->loopBegin >= 0) {
                const u32 left = self->loopEnd - self->position;
                if (left <= count) {
                    count = left;
                    turned = true;
                }
            }
            if (self->markerCount)
                markersTell(self, count);
            if (turned) {
                self->position = self->loopBegin;
                self->marker = 0;
            } else {
                self->position += count;
            }
        }
        self->played = samples;
        if (!(self->player.parameters.unknown28 & 2)) {
            const u32 end = self->loopEnd;
            const u32 length = self->loopEnd - self->loopBegin;
            u32 next = D_5a8e170->now + self->unknown5c8;
            if (length) {
                while (next >= end)
                    next -= length;
            } else {
                next = next < self->unknown5cc ? next : self->unknown5cc;
            }
            self->unknown5c8 = next;
        }
        owner = self->player.owner;
        period = self->samplePeriod;
        owner->time = self->position * period;
        owner->unknown480 = samples * period;
    }
    return 0;
}
