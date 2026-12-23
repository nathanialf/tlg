/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_game_memory.h"
#include "tlg_libc.h"
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_player.h"
#include "tlg_types.h"

/* derived names: functions of the player's sequences (sndx_player_sequence.c,
 * named by the file's report FUN_00ee0540): the twins of leaf_00eeac70.cpp's
 * over the table at +0x70 of the player. */
extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it (leaf_00eeac70.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c308b[]; /* the report of a sequence index out of range */
extern const char D_15c38d6[]; /* the source file's path (sndx_player_sequence.c) */

void FUN_00ef9960(u32 channel, u32 mask, int code, const char *file, int line, const char *format,
                  va_list args); /* derived name */

/* derived name: the error report of the file (the shape of
 * leaf_00eeac70.cpp's FUN_00eeadf0); its second parameter is not read (the
 * callers leave rsi unset) */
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
    u32 flags;   /* +0x0: bit 0, the sequence has a chain of blocks; bits 1 and 2 (FUN_00ee0d50) */
    u8 unknown4; /* +0x4: what the sequence holds: 1 MIDI, 0 a stream */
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

static const s32 kReturns = 4; /* derived name */

/* derived names: a MIDI channel of a track (FUN_00ee0d50 makes each one:
 * `mov dword [rax-8], 0; mov byte [rax-4], 0x7f; mov byte [rax-3], 0x7f;
 * mov byte [rax-2], 0; mov word [rax], 0` from 0x538 on, 12 bytes apart) */
struct Channel00ee5650 { /* derived name */
    u32 unknown0;        /* +0x0 */
    u8 unknown4;         /* +0x4 */
    u8 unknown5;         /* +0x5 */
    u8 unknown6;         /* +0x6 */
    s16 pitchBend;       /* +0x8: -0x4000 to 0x3ffe */
};

static const u32 kChannels = 16; /* derived name */

/* derived names: what a track keeps of a MIDI sequence */
struct Midi00ee0d50 {                    /* derived name */
    u8 unknown0;                         /* +0x0 */
    u16 division;                        /* +0x2: the sequence's ticks per beat */
    float tick;                          /* +0x4: 500000 over the division */
    u16 unknown8;                        /* +0x8: a bit per channel */
    u16 unknowna;                        /* +0xa: a bit per channel */
    Channel00ee5650 channels[kChannels]; /* +0xc */
};

/* derived names: what a track keeps of a stream; only what FUN_00ee0d50
 * clears is traced */
struct Stream00ee0d50 { /* derived name */
    u8 unknown0[0x10];
    u8 unknown10[0x20];
    u32 unknown30; /* +0x30 */
};

/* derived names: a track playing a sequence: a player (its owner named in
 * the trace, -7 when there is none; its parent the trace's first "$%p"; its
 * object the resource whose sequences it plays), then the track's own */
struct Track00ee5770 {     /* derived name */
    Player00edd500 player; /* +0x0 */
    u8 kind;               /* +0x3f0: what it plays: 1 MIDI, 0 a stream, 0x80 nothing yet */
    u8 ended;              /* +0x3f1: set by the jump to -1 */
    u8 unknown3f2;         /* +0x3f2: set for a sequence whose flags have bit 1 */
    u8 unknown3f3;         /* +0x3f3 */
    u8 restarted;          /* +0x3f4: set by the jump to -2 */
    u8 unknown3f5[0x3];
    s64 start;      /* +0x3f8: the sequence's start from the data's base, 0 for none */
    u64 length;     /* +0x400 */
    s64 position;   /* +0x408 */
    s64 address;    /* +0x410: the sequence's start as an address, 0 for none */
    float fade;     /* +0x418 */
    u32 unknown41c; /* +0x41c */
    u8 unknown420[0xa0];
    s32 unknown4c0;                   /* +0x4c0 */
    Return00ee5770 returns[kReturns]; /* +0x4c8 */
    s32 returnTop;                    /* +0x528: the last return in use */

    /* +0x52c: by `kind`: FUN_00ee0d50 writes the MIDI state's fields for
     * kind 1 and 0x80, and for kind 0 clears 16 bytes and the word at +0x30
     * through the one address (`lea rax, [rdi+0x52c]; vmovups [rax], xmm0;
     * mov dword [rax+0x30], 0`) */
    union {
        Midi00ee0d50 midi;
        Stream00ee0d50 stream;
    };
};

/* derived name: the sequence at an index of the object's table (findSequence
 * over the track's object) */
static inline const Sequence00ee21e0 *findSequence(const Object00efb0a0 *object, u32 index)
{
    if (object && index < object->sequenceCount) {
        s32 *slot = &object->sequences[index];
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
        const Sequence00ee21e0 *sequence = findSequence(track->player.object, target);
        if (!sequence)
            return FUN_00ee0540(-7, 0, 887, D_15c308b, target);
        const void *start =
            sequence->unknown10
                ? reinterpret_cast<const void *>(sequence->unknown10 +
                                                 reinterpret_cast<s64>(&sequence->unknown10))
                : 0;
        track->start =
            start ? reinterpret_cast<s64>(start) - reinterpret_cast<s64>(track->player.object->base)
                  : 0;
        track->length = sequence->unknownc;
        track->position = 0;
        track->address =
            track->start ? track->start + reinterpret_cast<s64>(track->player.object->base) : 0;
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
        FUN_00edd7f0(&track->player, unknown, FUN_00eddac0, &control, flags);
    } else {
        const Control00ee5c10 control = {parameter, seconds, amount, 0.0f};
        FUN_00edd7f0(&track->player, unknown, FUN_00eddac0, &control, flags);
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
void FUN_00ee5650(Track00ee5770 *track, const u8 *message) /* derived name */
{
    const u8 status = message[0];
    const u32 channel = status & 0xf;
    const u16 low = message[1];
    const u16 high = message[2];
    if ((D_179efa0 & kTraceMidi) || D_5a8e0e8 != 0) {
        FUN_00ef9ab0(0, kTraceMidi, 0, 0, 0, D_15c31f1,
                     track->player.owner ? track->player.owner->id : -7, track->player.parent,
                     track, status, low, high);
    }
    const s16 bend = midiPitchBend(low, high);
    track->midi.channels[channel].pitchBend = bend;
    const Control00ee5c10 control = {kControlPitchBend, 0.0f, float(bend) / 16384.0f, 0.0f};
    FUN_00edd7f0(&track->player, channel, FUN_00eddac0, &control, 0x20000000);
}

/* derived name: the trace of a track's command: its owner (-7 for none), its
 * parent, itself, then the command's values (35 sites in FUN_00ee22d0) */
#define TRACK_TRACE(track, format, ...) /* derived name */                                         \
    do {                                                                                           \
        if ((D_179efa0 & kTraceMidi) || D_5a8e0e8 != 0) {                                          \
            FUN_00ef9ab0(0, kTraceMidi, 0, 0, 0, format,                                           \
                         (track)->player.owner ? (track)->player.owner->id : -7,                   \
                         (track)->player.parent, track, ##__VA_ARGS__);                            \
        }                                                                                          \
    } while (0)

extern const char D_15c327c[]; /* "$%x,$%p,$%p:SFX_NONE\n" */
extern const char D_15c3292[]; /* "$%x,$%p,$%p:SFX_WAIT %d\n" */
extern const char D_15c33e8[]; /* "$%x,$%p,$%p:SFX_HOLD_BEGIN %d\n" */
extern const char D_15c3425[]; /* "$%x,$%p,$%p:SFX_TRACE %d\n" */
extern const char D_15c343f[]; /* "$%x,$%p,$%p:SFX_TERM\n" */
extern const char D_15c350a[]; /* "$%x,$%p,$%p:SFX_MIDI_PARAM %d,%d,%d,%d,%d\n" */
extern const char D_15c36c6[]; /* "Currently unsupported (%X)\n" */
extern const char D_15c372f[]; /* "$%x,$%p,$%p:SFX_SET_PARAM %d,%d,%d,%d,%d,%d\n" */
extern const char D_15c3805[]; /* "$%x,$%p,$%p:SFX_UNKNOWN\n" */
extern const char D_15c381e[]; /* "Unknown SFX command (%X)\n" */
extern const char D_15c3838[]; /* "%X(%d)\n" */

s32 FUN_00ee0620(Track00ee5770 *track, s32 missing); /* derived name: the next operand */

extern const char D_14b35d1[]; /* "%s" */

size_t FUN_00ed2060(char *buffer, size_t size, const char *format, va_list args); /* derived name */

static const u32 kTracePrint = 4; /* derived name */

/* derived name: the trace a sequence asks for (SFX_TRACE): FUN_00f054e0's twin
 * (leaf_00f054e0.cpp) in this file, local to it: the base's body holds its one
 * call's format (0xee5b82) and that call leaves rdi unset (0xee466d to 0xee4677) */
static void FUN_00ee5ae0(const char *format, ...) /* derived name */
{
    const u32 print = D_179efa0 & kTracePrint;
    if (print || D_5a8e0b0 != 0) {
        char text[256];
        va_list args;
        va_start(args, format);
        text[255] = 0;
        text[0] = 0;
        FUN_00ed2060(text, sizeof(text), format, args);
        va_end(args);
        if (print)
            printf(D_14b35d1, text);
    }
}

/* a track's commands, by the names their traces give them; a byte below
 * 0xa0 is an operand's */
enum Command00ee22d0 {                             /* derived name */
                       kCommandFirst = 0xa0,       /* derived name */
                       kCommandUnsupported = 0xa1, /* derived name */
                       kSfxSetParam = 0xa9,
                       kSfxSetParamTimed =
                           0xb8, /* derived name: SFX_SET_PARAM too, the time ahead of the value */
                       kSfxMidiParam = 0xc0,
                       kSfxNone = 0xf0,
                       kSfxWait = 0xf1,
                       kSfxHoldBegin = 0xfc,
                       kSfxTrace = 0xfe,
                       kSfxTerm = 0xff
};

/* derived name: a track's next command, read and carried out; -8 when the
 * sequence ends first or the command is not known */
// NONMATCHING: begun: the reading loop and the commands 0xa1, 0xa9, 0xb8, 0xc0, 0xf0, 0xf1, 0xfc,
// 0xfe, 0xff and the unknown ones. Not written: 0xa0, 0xa2 to 0xa8, 0xaa to 0xac, 0xae, 0xb0 to
// 0xb3, 0xb9, 0xc3, 0xc4, 0xd0 to 0xd3, 0xe0, 0xf2 to 0xf6, 0xf9 to 0xfb, 0xfd (they go to the
// unknown ones' report here), and with them the use of `elapsed` (0xee3523, 0xee3d7d)
int FUN_00ee22d0(Track00ee5770 *track, float elapsed) /* derived name */
{
    u32 command;
    do {
        command = reinterpret_cast<const u8 *>(track->address)[track->position++];
        if (command >= kCommandFirst)
            break;
        if (track->length <= u64(track->position))
            return -8;
    } while (true);
    switch (command) {
    case kCommandUnsupported:
        return FUN_00ee0540(-8, 0, 1801, D_15c36c6, command);
    case kSfxSetParam:
    case kSfxSetParamTimed: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 type = FUN_00ee0620(track, 0);
        s32 value;
        s32 time;
        if (command == kSfxSetParam) {
            value = FUN_00ee0620(track, 0);
            time = FUN_00ee0620(track, 0);
        } else {
            time = FUN_00ee0620(track, 0);
            value = FUN_00ee0620(track, 0);
        }
        const s32 first = FUN_00ee0620(track, 0);
        const s32 second = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c372f, key, type, value, time, first, second);
        return FUN_00ee5c10(track, key, type, value, time,
                            (first ? 1 : 0) | (second ? 0x1000000 : 0x10000000));
    }
    case kSfxMidiParam: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 type = FUN_00ee0620(track, 0);
        const s32 value = FUN_00ee0620(track, 0);
        const s32 time = FUN_00ee0620(track, 0);
        const s32 first = FUN_00ee0620(track, 0);
        const s32 second = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c350a, key, type, value, time, first);
        return FUN_00ee5c10(track, key, type, value, time,
                            (first ? 1 : 0) | (second ? 0x1000000 : 0x10000000));
    }
    case kSfxNone:
        TRACK_TRACE(track, D_15c327c);
        return 0;
    case kSfxWait: {
        const s32 seconds = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c3292, seconds);
        track->unknown41c += seconds * 1000;
        return 0;
    }
    case kSfxHoldBegin: {
        const s32 value = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c33e8, value);
        return 0;
    }
    case kSfxTrace: {
        const s32 value = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c3425, value);
        FUN_00ee5ae0(D_15c3838, value, value);
        return 0;
    }
    case kSfxTerm:
        TRACK_TRACE(track, D_15c343f);
        track->ended = 1;
        return 0;
    default:
        TRACK_TRACE(track, D_15c3805);
        return FUN_00ee0540(-8, 0, 1923, D_15c381e, command);
    }
}

extern const char D_15c386e[]; /* the report of a marker out of range */
extern const char D_15c3890[]; /* the report of a range out of the sequence */

/* derived names: a block of kind 4 of a sequence's chain: a table of
 * markers at a self-relative offset */
struct Marker00ee0d50 { /* derived name */
    u32 position;       /* +0x0 */
    u8 unknown4[0x8];
};

struct MarkerBlock00ee0d50 { /* derived name */
    Block00ee2250 block;     /* +0x0 */
    s32 count;               /* +0x4 */
    s32 markers;             /* +0x8: a self-relative offset (0 for none) */
};

static const u32 kBlockMarkers = 4; /* derived name */

/* derived names: the markers a track plays between (negative for the
 * sequence's own end) */
struct Range00ee0d50 { /* derived name */
    s32 first;         /* +0x0 */
    s32 last;          /* +0x4 */
};

/* derived names: what a track is started with */
struct Start00ee0d50 { /* derived name */
    u8 unknown0[0xc];
    float fade; /* +0xc */
    u8 unknown10[0x10];
    const Range00ee0d50 *range; /* +0x20 */
    s32 kind;                   /* +0x28: 0 a sequence of the object, 1 MIDI messages sent to it */
    u32 index;                  /* +0x2c */
};

/* derived name: the track's channels made as a MIDI reset leaves them */
static inline void resetChannels(Track00ee5770 *track)
{
    for (u32 i = 0; i < kChannels; ++i) {
        const u16 mask = ~(1 << i);
        track->midi.unknowna &= mask;
        track->midi.unknown8 &= mask;
        track->midi.channels[i].unknown0 = 0;
        track->midi.channels[i].unknown4 = 0x7f;
        track->midi.channels[i].unknown5 = 0x7f;
        track->midi.channels[i].unknown6 = 0;
        track->midi.channels[i].pitchBend = 0;
    }
}

/* derived name: a track made ready for what it is started with: nothing of
 * its own for MIDI messages sent to it, or the sequence at an index of its
 * object: a MIDI sequence's division and tick, a stream's markers (lines
 * 260 and 265 report a marker out of range and a range out of the
 * sequence); line 216 reports a missing sequence */
// NONMATCHING: 15/203, 903 bytes against 885 (four compiles); the blocks and tests are in the base's order. In the
// base's order: (1) kind 1: the base stores the division (word), the tick (dword) and the two masks (one dword)
// apart (0xee0db8); here the division, the tick and the first mask are one qword store; (2) the channel loop's mask
// is in ebx in the base (rbx saved for it), here in a scratch register; (3) the stream's word at +0x30 is stored
// through the cleared block's address in the base (`mov dword [rax+0x30], 0`, 0xee0fb4), here from the track;
// (4) the base tests `range` inside the block loop on every pass (0xee0fe4); here the loop is copied on it
// (LoopUnswitch: the unit's budget, cookbook 830; the functions of the file between 0xee0540 and here are not
// written).
int FUN_00ee0d50(Track00ee5770 *track, const Start00ee0d50 *start) /* derived name */
{
    const Range00ee0d50 *range = start->range;
    track->ended = 0;
    track->unknown3f2 = 0;
    track->unknown3f3 = 1;
    track->unknown41c = 0;
    track->unknown4c0 = -1;
    track->returnTop = -1;
    track->fade = start->fade;
    switch (start->kind) {
    case 0: {
        const u32 index = start->index;
        const Sequence00ee21e0 *sequence = findSequence(track->player.object, index);
        if (!sequence)
            return FUN_00ee0540(-7, 0, 216, D_15c308b, index);
        const u32 flags = sequence->flags;
        if (flags & 2) {
            track->player.flags |= 2;
            track->unknown3f2 = 1;
        }
        if (flags & 4)
            track->player.unknownb2 = 1;
        track->player.sound = index | 0x1000000;
        u64 position = 0;
        u64 length = sequence->unknownc;
        switch (sequence->unknown4) {
        case 0:
            track->kind = 0;
            clearMemory(track->stream.unknown0, sizeof track->stream.unknown0);
            track->stream.unknown30 = 0;
            if (sequence->flags & 1) {
                const Block00ee2250 *block = &sequence->chain;
                while (block) {
                    if (block->id == kBlockMarkers) {
                        const MarkerBlock00ee0d50 *table =
                            reinterpret_cast<const MarkerBlock00ee0d50 *>(block);
                        const Marker00ee0d50 *markers =
                            table->markers
                                ? reinterpret_cast<const Marker00ee0d50 *>(
                                      table->markers + reinterpret_cast<s64>(&table->markers))
                                : 0;
                        if (range) {
                            const s32 first = range->first;
                            const s32 last = range->last;
                            if (table->count <= first || table->count <= last)
                                return FUN_00ee0540(-7, 0, 260, D_15c386e, first, last);
                            position = first >= 0 ? markers[first].position : 0;
                            if (last >= 0)
                                length = markers[last].position;
                            if (length < position || sequence->unknownc < length)
                                return FUN_00ee0540(-7, 0, 265, D_15c3890, position, length);
                        }
                    }
                    block = block->next ? reinterpret_cast<const Block00ee2250 *>(
                                              block->next + reinterpret_cast<s64>(&block->next))
                                        : 0;
                }
            }
            break;
        case 1: {
            track->kind = 1;
            track->midi.unknown0 = 0;
            const u16 division = sequence->unknown6;
            track->midi.division = division;
            track->midi.tick = 500000.0f / float(division);
            track->midi.unknown8 = 0;
            track->midi.unknowna = 0;
            resetChannels(track);
            break;
        }
        }
        const void *begin =
            sequence->unknown10
                ? reinterpret_cast<const void *>(sequence->unknown10 +
                                                 reinterpret_cast<s64>(&sequence->unknown10))
                : 0;
        track->start =
            begin ? reinterpret_cast<s64>(begin) - reinterpret_cast<s64>(track->player.object->base)
                  : 0;
        track->length = length;
        track->position = position;
        track->address = 0;
        break;
    }
    case 1:
        track->kind = 0x80;
        track->midi.unknown0 = 0;
        track->midi.division = 0;
        track->midi.tick = 0.0f;
        track->midi.unknown8 = 0;
        track->midi.unknowna = 0;
        resetChannels(track);
        track->start = 0;
        track->length = 0;
        track->position = 0;
        track->address = 0;
        break;
    }
    return 0;
}
