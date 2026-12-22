/* src/include/tlg_game_clipapply013f9e20.h: the appliers FUN_013f9e20 (and
 * its copies FUN_01489ca0, FUN_0148ac70, FUN_0148b730) and FUN_01474cc0: a
 * clip's values at a time written into the fields an owner's records name,
 * read from their bytes. Every name here is derived. */
#ifndef TLG_GAME_CLIPAPPLY013F9E20_H
#define TLG_GAME_CLIPAPPLY013F9E20_H

#include "tlg_game_fadeparam013f9ca0.h"
#include "tlg_types.h"

/* derived names: a value blended toward a new one when the handle it
 * follows changes: the value and the one before at +0x0 and +0x4, the
 * handle and the one before at +0x8 and +0x10 (-1 none), the blend's time
 * and rate at +0x18 and +0x1c, whether it changed this step at +0x20, a
 * flag at +0x24 that keeps it while there is no handle, whether the handle
 * was dropped this step at +0x28 and the length at +0x2c */
struct Blend013fa580 { /* derived name */

    /* derived name: everything cleared, the current value and handle and
     * then the previous ones, the handles none and the rate one over the
     * length (zero for none) */
    void reset()
    {
        value = 0.0f;
        handle = -1;
        previous = 0.0f;
        previousHandle = -1;
        time = 0.0f;
        changed = 0;
        rate = duration != 0.0f ? 1.0f / duration : 0.0f;
    }

    float value;        /* +0x0 */
    float previous;     /* +0x4 */
    s64 handle;         /* +0x8 */
    s64 previousHandle; /* +0x10 */
    float time;         /* +0x18 */
    float rate;         /* +0x1c */
    int changed;        /* +0x20 */
    int keep;           /* +0x24 */
    int dropped;        /* +0x28 */
    float duration;     /* +0x2c */
};

/* derived name: the blend stepped and its value given (leaf_013fa580.cpp) */
void FUN_013fa580(Blend013fa580 *self, float step, float *out);

/* derived names: the frames' timing (the frames' +0x98): the frames a
 * second and the count of frames */
struct ClipTiming013f9e20 { /* derived name */
    int rate;               /* +0x0: frames a second */
    u8 unknown4[0x8];
    int frames; /* +0xc */
};

/* derived names: one channel of the frames (16 bytes): where its values
 * start in a frame's row, or negative for a channel that keeps one value,
 * held here */
struct ClipChannel013f9e20 { /* derived name */
    u8 unknown0[0x6];
    s16 data; /* +0x6: the value's place in a row; negative: constant */

    union {
        float number; /* +0x8 */
        int whole;    /* +0x8: a byte channel's value, kept as an int */
    } constant;

    u8 unknownc[0x4];
};

/* derived names: the frames' channels (the frames' +0xa0): the channels
 * and the rows of values lie at offsets from this header, a row for each
 * frame */
struct ClipChannels013f9e20 { /* derived name */

    /* derived name: the first channel; the others follow it */
    const ClipChannel013f9e20 *list() const
    {
        return reinterpret_cast<const ClipChannel013f9e20 *>(reinterpret_cast<u64>(this) +
                                                             channels);
    }

    /* derived name: the address of a channel's value in the first row */
    u64 values(const ClipChannel013f9e20 &of) const
    {
        return reinterpret_cast<u64>(this) + rows + of.data;
    }

    u8 unknown0[0x4];
    unsigned count; /* +0x4 */
    u8 unknown8[0x4];
    unsigned channels; /* +0xc: the channels' offset */
    unsigned rows;     /* +0x10: the rows' offset */
    unsigned stride;   /* +0x14: a row's size */
};

/* derived name: a clip's frames with their timing and channels */
struct ClipFrameData013f9e20 : ClipFrames013fa6f0 { /* derived name */
    const ClipTiming013f9e20 *timing;               /* +0x98 */
    const ClipChannels013f9e20 *channels;           /* +0xa0 */
};

/* derived name: the channel a group's name has in the frames, or negative */
int FUN_00be3e10(ClipFrameData013f9e20 *frames, const int *group, const int *name);

struct Curve01331a00; /* derived name */

/* derived name: the curve's value at a frame */
float FUN_01331a00(Curve01331a00 *curve, float frame);

/* derived names: a named curve of a clip */
struct ClipCurve013f9e20 { /* derived name */
    u8 unknown0[0x24];
    int name;             /* +0x24 */
    Curve01331a00 *curve; /* +0x28 */
};

/* derived names: a clip's curves (the clip's +0x120) */
struct ClipCurves013f9e20 { /* derived name */

    ClipCurve013f9e20 *at(int index) const
    {
        return curves[index];
    } /* derived name */

    ClipCurve013f9e20 **curves; /* +0x0 */
    unsigned count;             /* +0x8 */
};

/* derived name: the position's frames with their timing and channels */
inline ClipFrameData013f9e20 *clipFrames(const ClipPosition013fa6f0 &position)
{
    return static_cast<ClipFrameData013f9e20 *>(position.frames);
}

/* derived name: the curves of the position's clip */
inline const ClipCurves013f9e20 *clipCurves(const ClipPosition013fa6f0 &position)
{
    return reinterpret_cast<const ClipCurves013f9e20 *>(position.unknown8);
}

/* derived name: the index of the clip's curve of the name, or -1 */
inline int findClipCurve(const ClipPosition013fa6f0 &position, const int *name)
{
    const ClipCurves013f9e20 *curves = clipCurves(position);
    if (curves) {
        for (unsigned i = 0; i < curves->count; ++i) {
            if (*name == curves->at(i)->name)
                return i;
        }
    }
    return -1;
}

/* derived name: a channel's number at the position's time, between the
 * frame's value and the next one's; false when the frames hold nothing */
inline bool sampleClip(const ClipPosition013fa6f0 &position, int index, float *out)
{
    const ClipFrameData013f9e20 *frames = clipFrames(position);
    const ClipTiming013f9e20 *timing = frames->timing;
    const ClipChannels013f9e20 *channels = frames->channels;
    const int frameCount = timing->frames;
    const unsigned channelCount = channels->count;
    if (frameCount <= 0 || channelCount == 0)
        return false;
    const float frame = (float)timing->rate * position.at.time;
    const ClipChannel013f9e20 *channel = channels->list() + index;
    const unsigned whole = (unsigned)frame;
    const float part = frame - (float)whole;
    const float *to;
    const float *from;
    if (channel->data < 0) {
        from = &channel->constant.number;
        to = from;
    } else {
        const unsigned last = frameCount - 1;
        const unsigned next = whole + 1 < last ? whole + 1 : last;
        const unsigned here = whole < last ? whole : last;
        const u64 values = channels->values(*channel);
        from = reinterpret_cast<const float *>(values + here * channels->stride);
        to = reinterpret_cast<const float *>(values + next * channels->stride);
    }
    const float low = *from;
    const float high = *to;
    *out = (high - low) * part + low;
    return true;
}

/* derived name: a channel's byte at the position's time; false when the
 * frames hold nothing */
inline bool sampleClip(const ClipPosition013fa6f0 &position, int index, s8 *out)
{
    const ClipFrameData013f9e20 *frames = clipFrames(position);
    const ClipTiming013f9e20 *timing = frames->timing;
    const ClipChannels013f9e20 *channels = frames->channels;
    const int frameCount = timing->frames;
    const unsigned channelCount = channels->count;
    if (frameCount <= 0 || channelCount == 0)
        return false;
    const ClipChannel013f9e20 *channel = channels->list() + index;
    if (channel->data < 0) {
        *out = (s8)channel->constant.whole;
        return true;
    }
    const unsigned whole = (unsigned)((float)timing->rate * position.at.time);
    const unsigned last = frameCount - 1;
    const unsigned here = whole < last ? whole : last;
    *out = *reinterpret_cast<const s8 *>(channels->values(*channel) + here * channels->stride);
    return true;
}

/* derived names: one record of 0x58 bytes: a field of the destination (the
 * owner's own block, or the element it names) driven by a channel of the
 * clip. A number (kind 2) goes through the blend at +0x54; a byte (kinds 3
 * and 4) is written as an int. */
struct ClipRecord013f9e20 { /* derived name */
    int kind;               /* +0x0: 0 to 4 */
    int destination;        /* +0x4: 0 the owner's block, 1 an element */
    const int *elementId;   /* +0x8: the element's id (destination 1) */
    u8 unknown10[0x8];
    int offset; /* +0x18: the field's byte offset */
    u8 unknown1c[0x4];
    const int *group; /* +0x20: the channel's group */
    u8 unknown28[0x8];
    const int *name; /* +0x30: the channel's and the curve's name */
    u8 unknown38[0x18];
    int disabled;    /* +0x50: the record is skipped unless zero */
    int blendOffset; /* +0x54: the byte offset of the number's Blend013fa580 */
};

/* derived names: what an owner holds at its +0x28: the records and the
 * elements; a record of destination 0 is written into this object itself */
struct ClipRecordSet013f9e20 { /* derived name */

    u64 block() const
    {
        return reinterpret_cast<u64>(this);
    } /* derived name */

    u8 unknown0[0x68];
    const ClipRecord013f9e20 *records; /* +0x68 */
    int recordCount;                   /* +0x70 */
    u8 unknown74[0xfc];
    ParamElement013f9ca0 **elements; /* +0x170 */
    int count;                       /* +0x178 */
};

/* derived name: the object whose +0x28 holds the records */
struct ClipOwner013f9e20 { /* derived name */
    u8 unknown0[0x28];
    ClipRecordSet013f9e20 *set; /* +0x28 */
};

/* derived names: a switch of the block FUN_014753f0 updates (0x18 bytes):
 * whether it was on and is on, and the edges between the two */
struct ClipSwitch014753f0 { /* derived name */

    /* derived name: the edges of the switch taken */
    void update()
    {
        started = !wasOn && on;
        stopped = wasOn && !on;
    }

    int wasOn; /* +0x0 */
    u8 unknown4[0x8];
    int on;      /* +0xc */
    int started; /* +0x10 */
    int stopped; /* +0x14 */
};

/* derived names: the block a record of destination 0 is written into, with
 * four switches at +0x77e0 */
struct ClipBlock014753f0 { /* derived name */
    u8 unknown0[0x77e0];
    ClipSwitch014753f0 switches[4]; /* +0x77e0 */
};

/* derived names: FUN_013f9e20's set with the block a record of destination
 * 0 is written into at +0x188 (FUN_01474b40's ParamBlockTarget01474b40), a
 * flag at +0x130 and an element of its own at +0x148 for an id no element
 * has (as ParamElementSet013f9ca0's) */
struct ClipBlockSet01474cc0 { /* derived name */

    u64 block() const
    {
        return reinterpret_cast<u64>(target);
    } /* derived name */

    /* derived name: the element of the id, or the set's own (the id read
     * through its pointer, after the elements, as ParamElementSet013f9ca0's) */
    ParamElement013f9ca0 *elementOrOwn(const int *id)
    {
        ParamElement013f9ca0 *found = 0;
        for (int i = 0; i < count; ++i) {
            if (elements[i]->id == *id) {
                found = elements[i];
                break;
            }
        }
        return found ? found : &own;
    }

    u8 unknown0[0x68];
    const ClipRecord013f9e20 *records; /* +0x68 */
    int recordCount;                   /* +0x70 */
    u8 unknown74[0xbc];
    int flag; /* +0x130 */
    u8 unknown134[0x14];
    ParamElement013f9ca0 own; /* +0x148 */
    u8 unknown168[0x8];
    ParamElement013f9ca0 **elements; /* +0x170 */
    int count;                       /* +0x178 */
    u8 unknown17c[0xc];
    ClipBlock014753f0 *target; /* +0x188 */
};

/* derived names: the time FUN_014753f0 gives its elements, at +0xc */
struct ClipTime014753f0 { /* derived name */
    u8 unknown0[0xc];
    float time; /* +0xc */
};

/* derived name: the object whose +0x28 holds that set */
struct ClipBlockOwner01474cc0 { /* derived name */
    u8 unknown0[0x18];
    const ClipTime014753f0 *time; /* +0x18 */
    u8 unknown20[0x8];
    ClipBlockSet01474cc0 *set; /* +0x28 */
    int id;                    /* +0x30 */
};

/* derived name: FUN_013f9e20's form with the set's block at +0x188 for
 * destination 0 (leaf_01474cc0.cpp); no position for modes 0 and 2 */
void FUN_01474cc0(ClipBlockOwner01474cc0 *owner, const int &mode, u64 key,
                  const ClipPosition013fa6f0 *position, float weight);

/* derived name: the set's element with the id, or null */
template <class Set> inline ParamElement013f9ca0 *findClipElement(Set *set, const int *id)
{
    for (int i = 0; i < set->count; ++i) {
        if (set->elements[i]->id == *id)
            return set->elements[i];
    }
    return 0;
}

/* derived name: the record's blend stepped by the weight, its value written
 * into the record's field (numbers only) */
inline void stepClipRecord(const ClipRecord013f9e20 &record, u64 block, float weight)
{
    if (record.kind == 2)
        FUN_013fa580(reinterpret_cast<Blend013fa580 *>(block + record.blendOffset), weight,
                     reinterpret_cast<float *>(block + record.offset));
}

/* derived name: the record's blend started from the field's value, with no
 * handle (numbers only) */
inline void startClipRecord(const ClipRecord013f9e20 &record, u64 block)
{
    if (record.kind == 2) {
        const float *field = reinterpret_cast<const float *>(block + record.offset);
        Blend013fa580 *blend = reinterpret_cast<Blend013fa580 *>(block + record.blendOffset);
        blend->value = *field;
        blend->handle = -1;
    }
}

/* derived name: every record of the owner in order, into the owner's block
 * or into the element the record names: mode 0 starts the record's blend,
 * mode 1 gives the record's field the clip's value at the position (a number
 * into the field's blend with the key as its handle, a byte into the field;
 * kinds 0 and 1 only look their channel up; an element's blend is stepped at
 * once, the block's is not), mode 2 steps the blend by the weight. */
template <class Owner>
inline void applyClip013f9e20(Owner *owner, const int &mode, u64 key,
                              const ClipPosition013fa6f0 &position, float weight)
{
    int count = owner->set->recordCount;
    if (count == 0)
        return;
    const ClipRecord013f9e20 *record = owner->set->records;
    const u64 block = owner->set->block();
    for (; count--; ++record) {
        if (record->disabled != 0)
            continue;
        if (record->destination == 0) {
            switch (mode) {
            case 0:
                startClipRecord(*record, block);
                break;
            case 1:
                switch (record->kind) {
                case 0:
                case 1:
                    if (clipFrames(position))
                        FUN_00be3e10(clipFrames(position), record->group, record->name);
                    break;
                case 2: {
                    ClipFrameData013f9e20 *frames = clipFrames(position);
                    if (!frames)
                        break;
                    float value;
                    const int curve = findClipCurve(position, record->name);
                    if (curve >= 0) {
                        value = FUN_01331a00(clipCurves(position)->at(curve)->curve,
                                             30.0f * position.at.time);
                    } else {
                        const int channel = FUN_00be3e10(frames, record->group, record->name);
                        if (channel < 0)
                            break;
                        sampleClip(position, channel, &value);
                    }
                    Blend013fa580 *blend =
                        reinterpret_cast<Blend013fa580 *>(block + record->blendOffset);
                    blend->value = value;
                    blend->handle = key;
                    break;
                }
                case 3: {
                    ClipFrameData013f9e20 *frames = clipFrames(position);
                    if (!frames)
                        break;
                    int *field = reinterpret_cast<int *>(block + record->offset);
                    const int channel = FUN_00be3e10(frames, record->group, record->name);
                    if (channel < 0)
                        break;
                    s8 value;
                    if (sampleClip(position, channel, &value))
                        *field = value;
                    break;
                }
                case 4: {
                    ClipFrameData013f9e20 *frames = clipFrames(position);
                    if (!frames)
                        break;
                    int *field = reinterpret_cast<int *>(block + record->offset);
                    const int channel = FUN_00be3e10(frames, record->group, record->name);
                    if (channel < 0)
                        break;
                    s8 value;
                    if (sampleClip(position, channel, &value))
                        *field = value;
                    break;
                }
                }
                break;
            case 2:
                stepClipRecord(*record, block, weight);
                break;
            }
        } else if (record->destination == 1) {
            ParamElement013f9ca0 *element = findClipElement(owner->set, record->elementId);
            if (!element)
                continue;
            switch (mode) {
            case 0:
                startClipRecord(*record, reinterpret_cast<u64>(element));
                break;
            case 1:
                switch (record->kind) {
                case 0:
                case 1:
                    if (clipFrames(position))
                        FUN_00be3e10(clipFrames(position), record->group, record->name);
                    break;
                case 2: {
                    ClipFrameData013f9e20 *frames = clipFrames(position);
                    if (!frames)
                        break;
                    float value;
                    const int curve = findClipCurve(position, record->name);
                    if (curve >= 0) {
                        value = FUN_01331a00(clipCurves(position)->at(curve)->curve,
                                             30.0f * position.at.time);
                    } else {
                        const int channel = FUN_00be3e10(frames, record->group, record->name);
                        if (channel < 0)
                            break;
                        sampleClip(position, channel, &value);
                    }
                    Blend013fa580 *blend = reinterpret_cast<Blend013fa580 *>(
                        reinterpret_cast<u64>(element) + record->blendOffset);
                    blend->value = value;
                    blend->handle = key;
                    break;
                }
                case 3: {
                    ClipFrameData013f9e20 *frames = clipFrames(position);
                    if (!frames)
                        break;
                    int *field =
                        reinterpret_cast<int *>(reinterpret_cast<u64>(element) + record->offset);
                    const int channel = FUN_00be3e10(frames, record->group, record->name);
                    if (channel < 0)
                        break;
                    s8 value;
                    if (sampleClip(position, channel, &value))
                        *field = value;
                    break;
                }
                case 4: {
                    ClipFrameData013f9e20 *frames = clipFrames(position);
                    if (!frames)
                        break;
                    int *field =
                        reinterpret_cast<int *>(reinterpret_cast<u64>(element) + record->offset);
                    const int channel = FUN_00be3e10(frames, record->group, record->name);
                    if (channel < 0)
                        break;
                    s8 value;
                    if (sampleClip(position, channel, &value))
                        *field = value;
                    break;
                }
                }
                /* an element's blend is stepped in the same pass */
            case 2:
                stepClipRecord(*record, reinterpret_cast<u64>(element), weight);
                break;
            }
        }
    }
}

#endif
