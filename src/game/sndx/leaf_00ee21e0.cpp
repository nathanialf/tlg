/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: functions of the player's sequences (sndx_player_sequence.c,
 * named by the file's report FUN_00ee0540): the twins of leaf_00eeac70.cpp's
 * over the table at +0x70 of the player. */
extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it (leaf_00eeac70.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c308b[]; /* the report of a sequence index out of range */
extern const char D_15c38d6[]; /* the source file's path (sndx_player_sequence.c) */

int FUN_00ef9960(int, int, int code, const char *file, int line, const char *format,
                 va_list args); /* derived name */

/* derived name: the error report of the file (the shape of
 * leaf_00eeac70.cpp's FUN_00eeadf0); its second parameter is not read (the
 * callers leave rsi unset) */
// NONMATCHING: list-ilp order, the base computes the va_list's address first
// (`lea rcx, [rbp - 0x30]`), the build the overflow area (FUN_00eeadf0's residual)
int FUN_00ee0540(int code, int, int line, const char *format, ...) /* derived name */
{
    if ((D_179efa0 & 1) || D_5a8e0b0 != 0) {
        va_list args;
        va_start(args, format);
        FUN_00ef9960(0, 1, code, D_15c38d6, line, format, args);
        va_end(args);
    }
    return code;
}

/* derived names: a block of a sequence's chain, the next one at a
 * self-relative offset from its own link (0 ends the chain) */
struct Block00ee2250 { /* derived name */
    u8 id;             /* +0x0 */
    u8 unknown1;
    s16 next; /* +0x2 */
};

struct Sequence00ee21e0 { /* derived name */
    u8 flags;             /* +0x0: bit 0, the sequence has a chain of blocks */
    u8 unknown1[0x3];
    u8 unknown4; /* +0x4 */
    u8 unknown5;
    u16 unknown6; /* +0x6 */
    u8 unknown8[0x4];
    u32 unknownc;        /* +0xc */
    s32 unknown10;       /* +0x10: a self-relative offset (0 for none) */
    Block00ee2250 chain; /* +0x14 */
};

struct Player00ee21e0 { /* derived name */
    u8 unknown0[0x70];
    s32 *sequences;    /* +0x70: self-relative offsets, 0 for none */
    u32 sequenceCount; /* +0x78 */
};

struct Result00ee21e0 { /* derived name */
    u8 unknown0[0x30];
    u8 unknown30; /* +0x30 */
    u8 unknown31;
    u16 unknown32;         /* +0x32 */
    u32 unknown34;         /* +0x34 */
    const void *unknown38; /* +0x38 */
};

/* derived name: the sequence at an index of a player's table, null for a
 * null player, an index out of range or an empty entry (leaf_00eeac70.cpp's
 * findTransition) */
static inline const Sequence00ee21e0 *findSequence(const Player00ee21e0 *player, u32 index)
{
    if (player && index < player->sequenceCount) {
        s32 *slot = &player->sequences[index];
        if (*slot != 0)
            return reinterpret_cast<const Sequence00ee21e0 *>(*slot + reinterpret_cast<s64>(slot));
    }
    return 0;
}

/* derived name: the sequence at an index read into the result; -7 reported
 * at line 2815 for a missing sequence */
int FUN_00ee21e0(const Player00ee21e0 *player, u32 index, Result00ee21e0 *result) /* derived name */
{
    const Sequence00ee21e0 *sequence = findSequence(player, index);
    if (!sequence)
        return FUN_00ee0540(-7, 0, 2815, D_15c308b, index);
    result->unknown30 = sequence->unknown4;
    result->unknown32 = sequence->unknown6;
    result->unknown38 = sequence->unknown10
                            ? reinterpret_cast<const void *>(
                                  sequence->unknown10 + reinterpret_cast<s64>(&sequence->unknown10))
                            : 0;
    result->unknown34 = sequence->unknownc;
    return 0;
}

/* derived name: the block of a given id in the chain of the sequence at an
 * index, stored through the fourth argument (null when there is none); -1
 * without a place to store it, -7 reported at line 2839 for a missing
 * sequence */
int FUN_00ee2250(const Player00ee21e0 *player, u32 index, u32 id,
                 const Block00ee2250 **found) /* derived name */
{
    if (!found)
        return -1;
    *found = 0;
    const Sequence00ee21e0 *sequence = findSequence(player, index);
    if (!sequence)
        return FUN_00ee0540(-7, 0, 2839, D_15c308b, index);
    if (sequence->flags & 1) {
        const Block00ee2250 *block = &sequence->chain;
        while (block) {
            if (block->id == id) {
                *found = block;
                return 0;
            }
            block = block->next ? reinterpret_cast<const Block00ee2250 *>(
                                      block->next + reinterpret_cast<s64>(&block->next))
                                : 0;
        }
    }
    return 0;
}

extern const char D_15c3840[]; /* "Over flow call stack\n" */
extern const char D_15c3856[]; /* "Out of range jump (%d)\n" */
extern const char D_15c3786[]; /* "Unsupported control type (%d)\n" */

/* derived names: where a track returns to after a call */
struct Return00ee5770 { /* derived name */
    s64 start;          /* +0x0 */
    s64 position;       /* +0x8 */
    u64 length;         /* +0x10 */
};

struct Data00ee5770 { /* derived name */
    u8 unknown0[0x20];
    s64 base; /* +0x20: what a sequence's start is counted from */
    u8 unknown28[0x48];
    s32 *sequences;    /* +0x70: self-relative offsets, 0 for none */
    u32 sequenceCount; /* +0x78 */
};

static const s32 kReturns = 4; /* derived name */

struct TrackSource00ee5650 { /* derived name */
    u32 id;                  /* +0x0 */
};

/* derived names: a MIDI channel of a track */
struct Channel00ee5650 { /* derived name */
    s16 pitchBend;       /* +0x0: -0x4000 to 0x3ffe */
    u8 unknown2[0xa];
};

static const u32 kChannels = 16; /* derived name */

/* derived names: a track playing a sequence */
struct Track00ee5770 {                 /* derived name */
    const TrackSource00ee5650 *source; /* +0x0: named in the trace, -7 when there is none */
    void *unknown8;                    /* +0x8: the trace's first "$%p" */
    u8 unknown10[0x90];
    const Data00ee5770 *data; /* +0xa0 */
    u8 unknowna8[0x349];
    u8 ended; /* +0x3f1: set by the jump to -1 */
    u8 unknown3f2[0x2];
    u8 restarted; /* +0x3f4: set by the jump to -2 */
    u8 unknown3f5[0x3];
    s64 start;      /* +0x3f8: the sequence's start from the data's base, 0 for none */
    u64 length;     /* +0x400 */
    s64 position;   /* +0x408 */
    s64 address;    /* +0x410: the sequence's start as an address, 0 for none */
    float fade;     /* +0x418 */
    u32 unknown41c; /* +0x41c */
    u8 unknown420[0xa8];
    Return00ee5770 returns[kReturns]; /* +0x4c8 */
    s32 returnTop;                    /* +0x528: the last return in use */
    u8 unknown52c[0x14];
    Channel00ee5650 channels[kChannels]; /* +0x540 */
};

/* derived name: the sequence at an index of the data's table (findSequence
 * over the track's data) */
static inline const Sequence00ee21e0 *findSequence(const Data00ee5770 *data, u32 index)
{
    if (data && index < data->sequenceCount) {
        s32 *slot = &data->sequences[index];
        if (*slot != 0)
            return reinterpret_cast<const Sequence00ee21e0 *>(*slot + reinterpret_cast<s64>(slot));
    }
    return 0;
}

/* derived name: a track's jump (kind 0), call (1), jump to another sequence
 * (2) or call of one (3); the targets -3 (nothing), -2 (restart at `at`) and
 * -1 (end) are the same for every kind. Lines 817, 880 and 887 report a full
 * return stack, a jump past the sequence's length and a missing sequence. */
int FUN_00ee5770(Track00ee5770 *track, u32 kind, s32 target, s64 at) /* derived name */
{
    switch (target) {
    case -1:
        track->ended = 1;
        return 0;
    case -2:
        track->unknown41c = 0;
        track->restarted = 1;
        track->position = at;
        track->fade = 0.0f;
        return 0;
    case -3:
        return 0;
    }
    if (kind == 1 || kind == 3) {
        const bool full = track->returnTop >= kReturns - 1;
        if (!full) {
            Return00ee5770 *place = &track->returns[++track->returnTop];
            place->start = track->start;
            place->position = track->position;
            place->length = track->length;
        } else {
            const int result = FUN_00ee0540(-8, 0, 817, D_15c3840);
            if (result < 0)
                return result;
        }
    }
    switch (kind) {
    case 0:
    case 1:
        if (u32(track->length) - 1 < u32(target))
            return FUN_00ee0540(-8, 0, 880, D_15c3856, target);
        track->position = target;
        return 0;
    case 2:
    case 3: {
        const Sequence00ee21e0 *sequence = findSequence(track->data, target);
        if (!sequence)
            return FUN_00ee0540(-7, 0, 887, D_15c308b, target);
        const void *start =
            sequence->unknown10
                ? reinterpret_cast<const void *>(sequence->unknown10 +
                                                 reinterpret_cast<s64>(&sequence->unknown10))
                : 0;
        track->start = start ? reinterpret_cast<s64>(start) - track->data->base : 0;
        track->length = sequence->unknownc;
        track->position = 0;
        track->address = track->start ? track->start + track->data->base : 0;
        return 0;
    }
    }
    return -1;
}

/* derived names: a control type's row of the table at 0x1521900 */
struct ControlType00ee5c10 { /* derived name */
    s32 parameter;           /* +0x0: negative for a type that is not supported */
    float scale;             /* +0x4 */
};

extern const ControlType00ee5c10 D_1521900[192]; /* derived name */

struct Control00ee5c10 { /* derived name */
    s32 parameter;       /* +0x0 */
    float time;          /* +0x4: seconds */
    float value;         /* +0x8 */
    float fade;          /* +0xc */
};

struct Target00edd7f0; /* derived name */

int FUN_00eddac0(Target00edd7f0 *target, const Control00ee5c10 *control,
                 u32 flags); /* derived name */
int FUN_00edd7f0(Track00ee5770 *track, u32 unknown,
                 int (*apply)(Target00edd7f0 *, const Control00ee5c10 *, u32),
                 const Control00ee5c10 *control, u32 flags); /* derived name */

static const u32 kControlTypes = 192; /* derived name */

/* derived name: a control change of a track: the type's parameter set to
 * the value over `time` milliseconds (the parameters 0x1000 to 0x1003 take
 * another type's parameter as their value), the track's fade with it; line
 * 1299 reports a type that is not supported */
int FUN_00ee5c10(Track00ee5770 *track, u32 unknown, u32 type, s32 value, u32 time,
                 u32 flags) /* derived name */
{
    if (type >= kControlTypes || D_1521900[type].parameter < 0)
        return FUN_00ee0540(-7, 0, 1299, D_15c3786, type);
    const s32 parameter = D_1521900[type].parameter;
    const float seconds = float(time) * 0.001f;
    float amount;
    if ((parameter & ~3) == 0x1000)
        amount = float(D_1521900[value].parameter);
    else
        amount = float(value) * D_1521900[type].scale;
    if (track->fade > 0.0f) {
        const Control00ee5c10 control = {parameter, seconds, amount, track->fade};
        FUN_00edd7f0(track, unknown, FUN_00eddac0, &control, flags);
    } else {
        const Control00ee5c10 control = {parameter, seconds, amount, 0.0f};
        FUN_00edd7f0(track, unknown, FUN_00eddac0, &control, flags);
    }
    return 0;
}

/* volatile: no code of the executable stores to it (as D_5a8e0b0) */
extern volatile s32 D_5a8e0e8; /* derived name */
extern const char D_15c31f1[]; /* "$%x,$%p,$%p:MIDI_PITCH_BEND $%02x,$%02x,$%02x\n" */

void FUN_00ef9ab0(int, u32 mask, int, int, int, const char *format, ...); /* derived name */

static const u32 kTraceMidi = 0x20000;   /* derived name */
static const s32 kControlPitchBend = 20; /* derived name */

/* derived name: the bend of a pitch bend message's two data bytes, twice
 * the 14-bit value less its centre; a function of its own in the source
 * (the bytes stay 16-bit values across the trace: `movzx esi, r12w`) */
static inline s16 midiPitchBend(u16 low, u16 high) /* derived name */
{
    return s16((high << 8 | low << 1) - 0x4000);
}

/* derived name: a pitch bend message of a track: the channel's bend kept and
 * sent as the control 20, the trace */
// NONMATCHING: 64/74, 275 bytes for 278, checked in a mini with
// leaf_00eccf50.cpp (the trace's unit): one class, the track is in r14 and the
// channel in rbx where the base has rbx and r14 (three REX prefixes)
void FUN_00ee5650(Track00ee5770 *track, const u8 *message) /* derived name */
{
    const u8 status = message[0];
    const u16 low = message[1];
    const u16 high = message[2];
    const u32 channel = status & 0xf;
    if ((D_179efa0 & kTraceMidi) || D_5a8e0e8 != 0) {
        FUN_00ef9ab0(0, kTraceMidi, 0, 0, 0, D_15c31f1, track->source ? track->source->id : -7,
                     track->unknown8, track, status, low, high);
    }
    const s16 bend = midiPitchBend(low, high);
    track->channels[channel].pitchBend = bend;
    const Control00ee5c10 control = {kControlPitchBend, 0.0f, float(bend) / 16384.0f, 0.0f};
    FUN_00edd7f0(track, channel, FUN_00eddac0, &control, 0x20000000);
}
