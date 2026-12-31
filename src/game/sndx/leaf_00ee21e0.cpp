/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_game_memory.h"
#include "tlg_libc.h"
#include "tlg_sndx_argument.h"
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_player.h"
#include "tlg_sndx_player00ef0800.h"
#include "tlg_sndx_stream00f00860.h"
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
static const s32 kLoops = 4;   /* derived name */

/* derived names: a MIDI channel of a track (FUN_00ee0d50 makes each one:
 * `mov dword [rax-8], 0; mov byte [rax-4], 0x7f; mov byte [rax-3], 0x7f;
 * mov byte [rax-2], 0; mov word [rax], 0` from 0x538 on, 12 bytes apart) */
struct Channel00ee5650 { /* derived name */
    u8 program;   /* +0x0: derived name: set by a program change (0xee14c1), the sound (0xee4e37) */
    u8 bank;      /* +0x1: derived name: which of the owner's ids (0xee519c, 0xee4da6) */
    u8 soundBank; /* +0x2: derived name: the first word of the sound's key (0xee5317, 0xee4dbc) */
    u8 data;      /* +0x3: derived name: set, raised and lowered (0xee523f, 0xee51bb, 0xee521b) */
    u8 volume;    /* +0x4: derived name: controller 7 (0xee5262), of 128 */
    u8 expression; /* +0x5: derived name: controller 11 (0xee52c2), of 128 */
    s8 pan;        /* +0x6: derived name: controller 10 less 64 (0xee5291), signed (0xee53fc) */
    s16 pitchBend; /* +0x8: -0x4000 to 0x3ffe */
    u8 unknowna[0x2];
};

static const u32 kChannels = 16; /* derived name */

/* derived names: two masks of the MIDI channels, cleared as one (0xee0dcb, 0xee0f09) */
struct ChannelMasks00ee0d50 { /* derived name */
    u16 held; /* +0x0: derived name: a bit per channel, controller 64 (0xee5176, 0xee552d) */
    u16 mono; /* +0x2: derived name: a bit per channel, controllers 126 and 127 (0xee54e9) */
};

/* derived names: what a track keeps of a MIDI sequence */
struct Midi00ee0d50 {                    /* derived name */
    u8 status;                           /* +0x0: derived name: the running status (0xee185b) */
    u16 division;                        /* +0x2: the sequence's ticks per beat */
    float tick;                          /* +0x4: 500000 over the division */
    ChannelMasks00ee0d50 masks;          /* +0x8 */
    Channel00ee5650 channels[kChannels]; /* +0xc */
};

/* derived names: what a track keeps of a stream */
struct Stream00ee0d50 { /* derived name */
    float levels[4];    /* set by SFX_LET (0xee4c3b) */
    u32 values[8];      /* +0x10 (0xee0afc, 0xee0b22, 0xee0b64, 0xee0b8b) */
    u32 valuesSet;      /* +0x30: a bit for each of `values` written (0xee0b32, 0xee0b9b) */
};

/* derived names: a track playing a sequence: a player (its owner named in
 * the trace, -7 when there is none; its parent the trace's first "$%p"; its
 * object the resource whose sequences it plays), then the track's own */
struct Track00ee5770 {     /* derived name */
    Player00edd500 player; /* +0x0 */
    u8 kind;               /* +0x3f0: what it plays: 1 MIDI, 0 a stream, 0x80 nothing yet */
    u8 ended;              /* +0x3f1: set by the jump to -1 */
    u8 unknown3f2;         /* +0x3f2: set for a sequence whose flags have bit 1 */
    u8 stepping;           /* +0x3f3: derived name: one call goes on while it is held (0xee1100) */
    u8 restarted;          /* +0x3f4: set by the jump to -2 */
    u8 unknown3f5[0x3];
    s64 start;                  /* +0x3f8: the sequence's start from the data's base, 0 for none */
    u64 length;                 /* +0x400 */
    s64 position;               /* +0x408 */
    s64 address;                /* +0x410: the sequence's start as an address, 0 for none */
    float fade;                 /* +0x418 */
    s32 wait;                   /* +0x41c: derived name: microseconds to the next command */
    Loop00ee0190 loops[kLoops]; /* +0x420 */
    s32 loopTop;                /* +0x4c0: the last loop in use */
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

/* derived name: a track sent back to `at`, its wait and its fade given up
 * (0xee459f, 0xee480b and the jump to -2, 0xee57a0) */
static inline void restartTrack(Track00ee5770 *track, s64 at) /* derived name */
{
    track->wait = 0;
    track->restarted = 1;
    track->position = at;
    track->fade = 0.0f;
}

extern const char D_15c305f[]; /* "Over flow loop stack\n" */

/* derived name: a loop of a track begun, `count` turns of it (0 for no end); line 358 reports a
 * full stack. One function of the file, in line at its four callers: each reports the same line
 * (FUN_00ee0190 0xee0257, FUN_00ee10d0 0xee202c, FUN_00ee22d0 0xee40f2, FUN_00ee5010 0xee559f) */
static inline int pushLoop(Track00ee5770 *track, u32 count, const char *name,
                           u32 length) /* derived name */
{
    if (track->loopTop >= kLoops - 1)
        return FUN_00ee0540(-8, 0, 358, D_15c305f);
    Loop00ee0190 *loop = &track->loops[++track->loopTop];
    loop->time = track->player.owner->time;
    loop->position = track->position;
    loop->count = name || count ? count : -1;
    loop->unknown18 = name;
    loop->unknown20 = length;
    return 0;
}

extern float D_5a8e020[32];    /* derived name: the runtime's levels */
extern const char D_15c38ba[]; /* "Unknown SFX data type (%X)\n" */

/* derived name (leaf_00f03000.cpp): one of `count` chosen for a key and a part by a mode */
u32 FUN_00f03000(u32 key, u32 part, u32 mode, u32 count);
static const u32 kFunctionPlaying = 0x40;  /* derived name: the one name known (0xee5d46) */
static const u32 kKeyPlayers = 0x10000000; /* derived name: the players of a key (0xee6182) */
static const s32 kQuestionPlaying = 1;     /* derived name (0xee618f) */

/* derived name: what a text asks the players of a key: by a name, else by a number */
struct Playing00ee5d20 { /* derived name */
    const char *name;    /* +0x0 */
    s32 number;          /* +0x8 */
    s32 part;            /* +0xc */
    u32 found;           /* +0x10: the answer */
};

/* derived name: what a text of a track calls: whether a player of a key plays what the arguments
 * name */
// NONMATCHING: unit alone, not linked: 399 bytes against 1279, 103 instructions against 340 (nops
// apart), 58 of them the base's: the number helpers are calls here, in line only at the link. With
// them in line one reload is left out (0xee5f88).
int FUN_00ee5d20(void *context, u32 id, const char *name, void *arguments, u32 unknown4,
                 void *result) /* derived name */
{
    Track00ee5770 *track = static_cast<Track00ee5770 *>(context);
    const ArgumentList00f0f040 *list = static_cast<const ArgumentList00f0f040 *>(arguments);
    Argument00f0f040 *answer = static_cast<Argument00f0f040 *>(result);
    if (id == kFunctionPlaying) {
        Question00ededb0 question;
        Playing00ee5d20 playing = {0};
        u32 key;
        f32 found;
        argumentUnsigned(list, 0, 0, &key);
        if (list->count > 1 && list->arguments[list->count - 2].isText())
            playing.name = argumentText(&list->arguments[list->count - 2]);
        else
            argumentSigned(list, 1, -1, &playing.number);
        argumentSigned(list, 2, 0, &playing.part);
        question.asker = &track->player;
        question.question = kQuestionPlaying;
        question.data = &playing;
        FUN_00edd7f0(&track->player, key, FUN_00ededb0, &question, kKeyPlayers);
        found = playing.found ? 1.0f : 0.0f;
        answer->unknown0 = 0;
        answer->kind = 0;
        answer->pair.low = answer->pair.high = found;
    }
    return 0;
}

s32 FUN_00ee0620(Track00ee5770 *track, s32 missing);

/* derived names: the kinds of a command's operand, the high half of its first byte */
enum Operand00ee0620 {
    kOperandNumber = 0x00,       /* derived name */
    kOperandNegative = 0x10,     /* derived name */
    kOperandRange = 0x20,        /* derived name */
    kOperandRangeByMode = 0x30,  /* derived name */
    kOperandChoice = 0x50,       /* derived name */
    kOperandChoiceByMode = 0x60, /* derived name */
    kOperandText = 0x70,         /* derived name */
    kOperandEnd = 0xa0           /* derived name: from here on a command */
};

/* derived names: the flags of a range or a choice: one of the stream's values, kept or used again.
 * The two bits are tested in 64 bits (`mov r14, rax; test ah, 2`, 0xee09b7; `mov rdx, r14; test dh,
 * 1`, 0xee0b74), the index is a word of 32 (0xee09b3) */
static const u32 kChoiceIndex = 7;     /* derived name */
static const u64 kChoiceKeep = 0x100;  /* derived name */
static const u64 kChoiceAgain = 0x200; /* derived name */

/* derived name: a number of a track's sequence, two decimal digits a byte (0xee06f0, 0xee07c1); the
 * bytes are counted in 64 bits (`dec r8`, 0xee070f) */
static inline u32 readNumber(Track00ee5770 *track, u64 size)
{
    u32 number = 0;
    u64 i;
    u32 digits;
    for (i = 0; i < size; ++i) {
        digits = reinterpret_cast<const u8 *>(track->address)[track->position++];
        number = number * 100 + (digits >> 4) * 10 + (digits & 0xf);
    }
    return number;
}

/* derived name: how FUN_00f03000 chooses, 0 for a mode that is not known (0xee06b2, 0xee0834) */
static inline u32 readMode(Track00ee5770 *track)
{
    s32 mode;
    mode = FUN_00ee0620(track, 0);
    return mode >= 1 && mode <= 3 ? mode : 0;
}

/* derived name: one of `count` chosen for a track's place, or the one kept at the flags' index
 * (0xee0a77, 0xee09b0) */
static inline u32 choose(Track00ee5770 *track, u32 mode, u32 count, u32 flags)
{
    u32 index;
    u32 choice;
    index = flags & kChoiceIndex;
    if (flags & kChoiceAgain)
        choice =
            track->stream.valuesSet & (1ull << index) ? track->stream.values[index] % count : 0;
    else
        choice = FUN_00f03000(track->player.id, track->start + track->position, mode, count);
    if (flags & kChoiceKeep) {
        track->stream.values[index] = choice;
        track->stream.valuesSet |= 1ull << index;
    }
    return choice;
}

/* derived name: the next operand of a track's command: a number, a value of a range, one of a list
 * by their weights, or what a text evaluates to; `missing` where the sequence ends or the next
 * command begins. Line 776 reports a kind that is not known */
s32 FUN_00ee0620(Track00ee5770 *track, s32 missing) /* derived name */
{
    u32 head;
    u32 kind;
    u32 size;
    s32 value;
    if (track->length <= u64(track->position))
        return missing;
    head = reinterpret_cast<const u8 *>(track->address)[track->position];
    kind = head & 0xf0;
    if (kind >= kOperandEnd)
        return missing;
    size = head & 0xf;
    ++track->position;
    value = 0;
    switch (kind) {
    case kOperandNumber:
    case kOperandNegative:
        value = readNumber(track, size);
        if (kind == kOperandNegative)
            value = -value;
        break;
    case kOperandRange:
    case kOperandRangeByMode: {
        u32 mode;
        s32 first;
        s32 second;
        s32 step;
        u32 flags;
        s32 high;
        s32 low;
        mode = kind == kOperandRangeByMode ? readMode(track) : 0;
        first = FUN_00ee0620(track, 0);
        second = FUN_00ee0620(track, 0);
        step = FUN_00ee0620(track, 0);
        flags = size == 1 ? FUN_00ee0620(track, 0) : 0;
        high = second < first ? first : second;
        low = second < first ? second : first;
        if (step <= 0)
            step = 1;
        value = low + choose(track, mode, (high - low + step) / step, flags) * step;
        break;
    }
    case kOperandChoice:
    case kOperandChoiceByMode: {
        u32 count;
        s32 *values;
        u32 *weights;
        u32 mode;
        u32 total;
        u32 i;
        s32 weight;
        u32 flags;
        u32 choice;
        u32 begin;
        u32 end;
        count = readNumber(track, 1);
        if (count == 0)
            return missing;
        values = static_cast<s32 *>(alloca(count * sizeof(s32)));
        weights = static_cast<u32 *>(alloca(count * sizeof(u32)));
        mode = kind == kOperandChoiceByMode ? readMode(track) : 0;
        total = 0;
        for (i = 0; i < count; ++i) {
            values[i] = FUN_00ee0620(track, 0);
            weight = FUN_00ee0620(track, 0);
            weights[i] = weight < 0 ? -weight : weight;
            total += weights[i];
        }
        flags = size == 2 ? FUN_00ee0620(track, 0) : 0;
        if (total == 0) {
            for (i = 0; i < count; ++i)
                weights[i] = 1;
            total = count;
        }
        choice = choose(track, mode, total, flags);
        begin = 0;
        for (i = 0; i < count; ++i) {
            if (weights[i] == 0)
                continue;
            end = begin + weights[i];
            if (begin <= choice && choice < end) {
                value = values[i];
                break;
            }
            begin = end;
        }
        break;
    }
    case kOperandText: {
        Evaluator00eeaed0 evaluator;
        u64 length;
        evaluator.object = track->player.object;
        evaluator.scope = &track->player.owner->scope;
        evaluator.function = FUN_00ee5d20;
        evaluator.globals = D_5a8e020;
        evaluator.locals = track->stream.levels;
        evaluator.globalCount = 32;
        evaluator.localCount = 4;
        evaluator.context = track;
        FUN_00f0f370(&evaluator, reinterpret_cast<const char *>(track->address) + track->position,
                     0, &value, &length);
        track->position += u32(length);
        break;
    }
    default:
        FUN_00ee0540(-8, 0, 776, D_15c38ba, head);
        break;
    }
    return value;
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
        restartTrack(track, at);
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
        Control00ee5c10 control = {parameter, seconds, amount, track->fade};
        FUN_00edd7f0(&track->player, unknown, FUN_00eddac0, &control, flags);
    } else {
        Control00ee5c10 control = {parameter, seconds, amount, 0.0f};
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
    Control00ee5c10 control = {kControlPitchBend, 0.0f, float(bend) / 16384.0f, 0.0f};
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

extern const char D_15c32ff[]; /* "$%x,$%p,$%p:SFX_JUMP %d,%d,%d,%d,%d" */
extern const char D_15c3324[]; /* "$%x,$%p,$%p:SFX_SWITCH %d,%d,%d,%d,%d" */
extern const char D_15c334b[]; /* "$%x,$%p,$%p:SFX_SWITCH %d,%d,%d,%d" */
extern const char D_15c336f[]; /* "$%x,$%p,$%p:SFX_MARKER %d" */
extern const char D_15c338a[]; /* "$%x,$%p,$%p:SFX_STOP_TONE %d,%d,%d" */
extern const char D_15c33c6[]; /* "$%x,$%p,$%p:SFX_BREAK_TONE %d,%d" */
extern const char D_15c3455[]; /* "$%x,$%p,$%p:SFX_LET %d,%d,%dM" */
extern const char D_15c34a1[]; /* "$%x,$%p,$%p:SFX_MIDI_STOP %d,%d" */
extern const char D_15c34c2[]; /* "$%x,$%p,$%p:SFX_MIDI_RELEASE %d,%d" */
extern const char D_15c34e6[]; /* "$%x,$%p,$%p:SFX_MIDI_SYNC %d,%d,%d" */
extern const char D_15c3535[]; /* "$%x,$%p,$%p:SFX_MIDI_ADSR %d,%d,%d,%d,%d,%d,%d,%d,%d,%d" */
extern const char D_15c356e[]; /* "$%x,$%p,$%p:SFX_MIDI_ADSR %d,%d,%d,%d,%d,%d" */
extern const char D_15c35c3[]; /* "$%x,$%p,$%p:SFX_STOP %d,%d" */
extern const char D_15c35df[]; /* "$%x,$%p,$%p:SFX_RELEASE %d,%d" */
extern const char D_15c35fe[]; /* "$%x,$%p,$%p:SFX_SYNC %d,%d,%d" */
extern const char D_15c3712[]; /* "$%x,$%p,$%p:SFX_BREAK %d,%d" */
extern const char D_15c375c[]; /* "$%x,$%p,$%p:SFX_SET_MY_PARAM %d,%d,%d,%d" */
extern const char D_15c37a5[]; /* "$%x,$%p,$%p:SFX_ADSR %d,%d,%d,%d,%d,%d,%d,%d,%d,%d" */
extern const char D_15c37d9[]; /* "$%x,$%p,$%p:SFX_ENVELOPE %d,%d,%d,%d,%d,%d" */
extern const char D_15c33ae[]; /* "Unknown stop mode (%d)" */
extern const char D_15c327c[]; /* "$%x,$%p,$%p:SFX_NONE\n" */
extern const char D_15c3292[]; /* "$%x,$%p,$%p:SFX_WAIT %d\n" */
extern const char D_15c32ab[]; /* "$%x,$%p,$%p:SFX_RETURN %d\n" */
extern const char D_15c32c6[]; /* "$%x,$%p,$%p:SFX_LOOP_BEGIN %d\n" */
extern const char D_15c32e5[]; /* "$%x,$%p,$%p:SFX_LOOP_END\n" */
extern const char D_15c33e8[]; /* "$%x,$%p,$%p:SFX_HOLD_BEGIN %d\n" */
extern const char D_15c3407[]; /* "$%x,$%p,$%p:SFX_WAIT_REPEASE\n" */
extern const char D_15c3425[]; /* "$%x,$%p,$%p:SFX_TRACE %d\n" */
extern const char D_15c343f[]; /* "$%x,$%p,$%p:SFX_TERM\n" */
extern const char D_15c3474[]; /* "$%x,$%p,$%p:SFX_MIDI_PLAY %d,%d,%d,%d,%d,%d\n" */
extern const char D_15c350a[]; /* "$%x,$%p,$%p:SFX_MIDI_PARAM %d,%d,%d,%d,%d\n" */
extern const char D_15c359b[]; /* "$%x,$%p,$%p:SFX_PLAY %d,%d,%d,%d,%d,%d\n" */
extern const char D_15c361d[]; /* "$%x,$%p,$%p:SFX_PLAY_BY_ID %d,%d,%d,%d\n" */
extern const char D_15c3645[]; /* "$%x,$%p,$%p:SFX_PLAY_WAVEFORM %d,%d,%d,%d\n" */
extern const char D_15c3670[]; /* "$%x,$%p,$%p:SFX_PLAY_SEQUENCE %d,%d,%d,%d\n" */
extern const char D_15c369b[]; /* "$%x,$%p,$%p:SFX_PLAY_EXTERNAL %d,%d,%d,%d\n" */
extern const char D_15c36e2[]; /* "$%x,$%p,$%p:SFX_PLAY_TONE %d,%d,%d,%d,%d,%d,%d\n" */
extern const char D_15c36c6[]; /* "Currently unsupported (%X)\n" */
extern const char D_15c372f[]; /* "$%x,$%p,$%p:SFX_SET_PARAM %d,%d,%d,%d,%d,%d\n" */
extern const char D_15c3805[]; /* "$%x,$%p,$%p:SFX_UNKNOWN\n" */
extern const char D_15c381e[]; /* "Unknown SFX command (%X)\n" */
extern const char D_15c3838[]; /* "%X(%d)\n" */

static const u32 kNotifyLoop = 0x24;     /* derived name */
static const u8 kStateLeaveLoop = 0x10;  /* derived name: a player's state (0xee0362) */
static const u32 kTrackLoopBegin = 0xf3; /* derived name (0xee0230) */
static const u32 kTrackLoopEnd = 0xf4;   /* derived name (0xee020f) */
static const u32 kTrackFirstTime =
    0xa0;                      /* derived name: the bytes below it are passed over (0xee0318) */
extern const char D_15c3075[]; /* "Loop stack underflow\n" */

/* derived name: a turn of a track's innermost loop ended: the reading place set back to the loop's
 * start, or the loop left where a state asks for it, its turns are used up or the owner's answer to
 * its name says so. Where no loop is open the sequence is read from its start up to `at` to find
 * those open there; line 412 reports that there is none */
int FUN_00ee0190(Track00ee5770 *track, u64 at) /* derived name */
{
    s64 position;
    u32 head;
    int result;
    const u8 *data;
    Loop00ee0190 *loop;
    const char *from;
    u32 size;
    u64 room;
    char *name;
    char *to;
    const Owner00edd500 *owner;
    s32 count;
    bool last;
    if (track->loopTop < 0 && track->kind == 0) {
        position = track->position;
        track->position = 0;
        while (u64(track->position) < at) {
            head = reinterpret_cast<const u8 *>(track->address)[track->position++];
            switch (head) {
            case kTrackLoopBegin:
                result = pushLoop(track, FUN_00ee0620(track, 0), 0, 0);
                if (result < 0)
                    return result;
                break;
            case kTrackLoopEnd:
                if (track->loopTop < 0) {
                    result = FUN_00ee0540(-8, 0, 412, D_15c3075);
                    if (result < 0)
                        return result;
                } else {
                    --track->loopTop;
                }
                break;
            }
            data = reinterpret_cast<const u8 *>(track->address);
            while ((u64(track->position) < at) & (data[track->position] < kTrackFirstTime))
                ++track->position;
        }
        track->position = position;
    }
    if (track->loopTop < 0)
        return FUN_00ee0540(-8, 0, 412, D_15c3075);
    loop = &track->loops[track->loopTop];
    if (track->player.parameters.unknown28 & kStateLeaveLoop) {
        last = true;
    } else if (loop->unknown18) {
        from = loop->unknown18;
        size = loop->unknown20 + 1;
        name = static_cast<char *>(alloca(size));
        room = u64(size) - 1;
        if (size)
            name[room] = '\0';
        to = name;
        while ((room != 0) & (*from != '\0')) {
            *to++ = *from++;
            --room;
        }
        if (room)
            *to = '\0';
        owner = track->player.owner;
        count = loop->count++;
        last = owner->notify &&
               owner->notify(owner->id, kNotifyLoop, count, 0, name, owner->notifyContext);
    } else {
        last = loop->count >= 0 && loop->count-- <= 0;
    }
    if (last) {
        --track->loopTop;
        return 0;
    }
    if (loop->count < 0) {
        if (loop->unknown10) {
            track->wait = 0;
            track->restarted = 1;
        } else {
            loop->unknown10 = 1;
        }
    }
    track->position = loop->position;
    if (!track->player.parent)
        track->player.owner->time = loop->time;
    return 0;
}

/* derived name: a request played under a parent; the players it made stored through the last
 * argument when that is not null */
int FUN_00edbff0(Player00edd500 *parent, Owner00edd500 *owner, const PlayerSetupHead00edbff0 *setup,
                 Player00edd500 **out);

/* derived names: what a play command names (a setup's kind) */
enum PlayKind00edbff0 {
    kPlayWaveform = 0,    /* derived name */
    kPlaySequence = 1,    /* derived name */
    kPlayRequest = 0x80,  /* derived name */
    kPlaySound = 0x82,    /* derived name */
    kPlayExternal = 0x83, /* derived name */
};

static const u64 kSetupSize = 0x30;       /* derived name */
static const u32 kOwnersKey = 0x80000000; /* derived name: a key of the commands 0xb0 to 0xb3 */

/* derived name: the part a play command asks for, its three last operands
 * (seven sites, 0xee2696 the first): null when the first one is missing */
static inline const Range00ee0d50 *readRange(Track00ee5770 *track, Range00ee0d50 *range)
{
    const s32 first = FUN_00ee0620(track, -1);
    if (first == -1)
        return 0;
    range->first = first;
    range->last = FUN_00ee0620(track, -1);
    range->unknown8 = FUN_00ee0620(track, -1);
    range->unknownc = 0;
    return range;
}

/* derived name: a setup's flags from a play command's operands (seven sites,
 * 0xee2757 the first): none for a mode that is not known */
static inline u16 playFlags(s32 mode, s32 last)
{
    const u16 flags = last ? 0x80 : 0;
    if (mode == 1)
        return flags | 0x2000;
    if (mode == 2)
        return flags | 0x4000;
    if (mode == 0)
        return flags;
    return 0;
}

/* derived name: what the play commands' setups have in common (seven sites,
 * 0xee274b the first) */
static inline void preparePlay(PlayerSetup00edd0c0 *setup, u64 size, const Track00ee5770 *track,
                               u32 key, u8 kind, s32 mode, s32 last, const Range00ee0d50 *range)
{
    setup->size = size;
    setup->id = track->player.id;
    setup->unknown10 = key;
    setup->unknown14 = track->player.unknownb0;
    setup->kind = kind;
    setup->flags = playFlags(mode, last);
    setup->unknown18 = 0;
    setup->range = range;
    setup->fade = track->fade;
}

/* derived name: a sound played by its key: what SFX_PLAY_TONE, SFX_PLAY and SFX_MIDI_PLAY do
 * behind their traces (0xee2bd3, 0xee32ca, 0xee3b30, one sequence at the three sites, the velocity
 * handed on in quarters: its shift stands ahead of the mode's tests, 0xee2bdf, 0xee32d6,
 * 0xee3b3c) */
static inline void playSound(Track00ee5770 *track, u32 key, s32 bank, s32 sound, s32 note,
                             s32 velocity, s32 mode, s32 last, const Range00ee0d50 *range)
{
    PlayerSetup00edd0c0 setup;
    preparePlay(&setup, kSetupSize, track, key, kPlaySound, mode, last, range);
    setup.key.unknown0 = bank;
    setup.key.first = sound;
    setup.key.note = note;
    setup.key.velocity = velocity;
    FUN_00edbff0(&track->player, track->player.owner, &setup, 0);
}

/* derived name: which players a command's key chooses: every one of the
 * track's id, or the track's children (0xee25a8's siblings: 0xee2d05,
 * 0xee339f, 0xee33a5, 0xee3434, 0xee34e9, 0xee361c, 0xee37b1, 0xee395a) */
static inline u32 chosenPlayers(s32 all) /* derived name */
{
    return all ? 0x1000000 : 0x10000000;
}

/* derived names: the states a command sets (FUN_00edd740) */
enum PlayerState00edd740 {
    kStateRelease = 3, /* SFX_RELEASE */
    kStateBreak = 4,   /* SFX_BREAK */
    kStateStop = 6,    /* SFX_STOP */
};

/* derived name: a state set on the players a key chooses (seven commands,
 * 0xee3ca9 and 0xee3451 their ends) */
static inline int setPlayersState(Track00ee5770 *track, u32 key, int state, s32 all)
{
    const u32 flags = chosenPlayers(all);
    SndxStateChange00ede020 change;
    change.state = state;
    return FUN_00edd7f0(&track->player, key, FUN_00edd740, &change, flags);
}

/* derived name: the track sent back to `at` while the key still chooses a
 * player, or, with `fading`, one that has more than `elapsed` to go (0xee34e3
 * and 0xee3d43) */
static inline void waitForPlayers(Track00ee5770 *track, u32 key, s32 all, s32 fading, float elapsed,
                                  s64 at)
{
    const u32 flags = chosenPlayers(all);
    int count;
    if (fading) {
        Waiting00eddfe0 waiting;
        waiting.count = 0;
        waiting.elapsed = elapsed;
        FUN_00edd7f0(&track->player, key, FUN_00eddfe0, &waiting, flags);
        count = waiting.count;
    } else {
        count = FUN_00edd7f0(&track->player, key, 0, 0, flags);
    }
    if (count)
        restartTrack(track, at);
}

/* derived names: the first word of what FUN_00eddfb0 hands on */
static const u32 kEnvelopeAdsr = 0x2000;  /* derived name */
static const u32 kEnvelopeTimed = 0x2001; /* derived name */

/* derived name: an envelope given to the players a key chooses (0xee3855,
 * 0xee3998) */
static inline void setPlayersEnvelope(Track00ee5770 *track, u32 key, u32 kind, u32 value, u32 flags)
{
    Words00eddfb0 words;
    words.first = kind;
    words.second = value;
    FUN_00edd7f0(&track->player, key, FUN_00eddfb0, &words, flags);
}

/* derived name: an envelope's word from the operands of SFX_ADSR and
 * SFX_MIDI_ADSR (0xee37b1): the rates are taken from the slowest, the sustain
 * rate's sign is its direction */
static inline u32 adsrValue(s32 attackMode, u32 attackRate, u32 decayRate, u32 sustainLevel,
                            s32 sustainMode, s32 sustainRate, s32 releaseMode, u32 releaseRate)
{
    const u32 attackKind = attackMode == 1 ? 1 : 0;
    const u32 attack = attackRate < 0x7f ? attackRate : 0x7f;
    const u32 decay = decayRate < 0xf ? decayRate : 0xf;
    const u32 level = sustainLevel < 0xf ? sustainLevel : 0xf;
    const u32 sustain =
        sustainRate < 0 ? (sustainMode == 1 ? 0xc000 : 0x4000) : (sustainMode == 1 ? 0x8000 : 0);
    const s32 rate = sustainRate < 0 ? sustainRate : -sustainRate;
    const u32 releaseKind = releaseMode == 1 ? 1 : 0;
    return attackKind << 31 | attack << 24 | decay << 20 | level << 16 | sustain |
           (0x7f + rate) << 6 | releaseKind << 5 | releaseRate;
}

/* derived name: an envelope's word from the operands of SFX_ENVELOPE and the
 * shorter SFX_MIDI_ADSR (0xee300b, 0xee3967): the time as 12 bits and a power
 * of two. That the time is halved in a value of its own, made behind the
 * exponent, is INFERRED from the word's last `or` (0xee39e1), which the
 * parameter halved in place does not give */
static inline u32 envelopeValue(s32 attackMode, u32 attackRate, u32 level, u32 time)
{
    u32 exponent = 0;
    u32 mantissa = time;
    while (mantissa >= 0x1000) {
        mantissa >>= 1;
        exponent += 0x1000;
    }
    return (attackMode ? 1u : 0u) << 31 | (attackRate & 0x7f) << 24 | (level & 0xff) << 16 |
           (exponent & 0xf000) | (mantissa & 0xfff);
}

void FUN_00f0f8d0(void *owner, const char *text, u32 *out, u64 *length);    /* derived name */
int FUN_00ee5950(Player00edd500 *player, s32 first, s32 second, int state); /* derived name */

/* derived name: the control types of SFX_SET_MY_PARAM, the last sixteen not reached (0xee25ad) */
static const ControlType00ee5c10 D_1521780[48] = {
#include "gen/D_1521780.inc"
};

static const u32 kOwnControlTypes = 32; /* derived name */

/* derived name: a control change of the track itself (FUN_00ee5c10 over the table above, with no
 * players to choose). A function of the file: the line it reports, 1341 (0xee2650), stands behind
 * FUN_00ee5c10's 1299 and ahead of FUN_00ee22d0's first, 1564, though its command comes behind the
 * one that reports 1801 */
static inline int setOwnParameter(Track00ee5770 *track, u32 type, s32 value, u32 time,
                                  u32 flags) /* derived name */
{
    if (type >= kOwnControlTypes || D_1521780[type].parameter < 0)
        return FUN_00ee0540(-7, 0, 1341, D_15c3786, type);
    const s32 parameter = D_1521780[type].parameter;
    const float seconds = float(time) * 0.001f;
    const float amount = float(value) * D_1521780[type].scale;
    if (track->fade > 0.0f) {
        Control00ee5c10 control = {parameter, seconds, amount, track->fade};
        FUN_00eddac0(&track->player, &control, flags);
    } else {
        Control00ee5c10 control = {parameter, seconds, amount, 0.0f};
        FUN_00eddac0(&track->player, &control, flags);
    }
    return 0;
}

static const u32 kNotifyMarker = 16; /* derived name */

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
enum Command00ee22d0 {                       /* derived name */
                       kCommandFirst = 0xa0, /* derived name */
                       kSfxPlayById = 0xa0,
                       kCommandUnsupported = 0xa1, /* derived name */
                       kSfxPlayWaveform = 0xa2,
                       kSfxPlaySequence = 0xa3,
                       kSfxPlayTone = 0xa4,
                       kSfxRelease = 0xa5,
                       kSfxBreak = 0xa6,
                       kSfxStop = 0xa7,
                       kSfxSync = 0xa8,
                       kSfxSetParam = 0xa9,
                       kSfxSetParamTimed =
                           0xb8, /* derived name: SFX_SET_PARAM too, the time ahead of the value */
                       kSfxPlayExternal = 0xae,
                       kSfxSetMyParam = 0xaa,
                       kSfxAdsr = 0xab,
                       kSfxEnvelope = 0xac,
                       kSfxSetMyParamTimed = 0xb9, /* derived name: the time ahead of the value */
                       kSfxPlay = 0xb0,
                       kSfxStopOwners = 0xb1,    /* derived name */
                       kSfxReleaseOwners = 0xb2, /* derived name */
                       kSfxSyncOwners = 0xb3,    /* derived name */
                       kSfxMidiParam = 0xc0,
                       kSfxMidiAdsr = 0xc3,
                       kSfxMidiEnvelope = 0xc4, /* derived name: SFX_MIDI_ADSR too */
                       kSfxMidiPlay = 0xd0,
                       kSfxMidiStop = 0xd1,
                       kSfxMidiRelease = 0xd2,
                       kSfxMidiSync = 0xd3,
                       kSfxLet = 0xe0,
                       kSfxNone = 0xf0,
                       kSfxWait = 0xf1,
                       kSfxReturn = 0xf2,
                       kSfxLoopBegin = 0xf3,
                       kSfxLoopEnd = 0xf4,
                       kSfxJump = 0xf5,
                       kSfxSwitch = 0xf6,
                       kSfxMarker = 0xf9,
                       kSfxBreakTone = 0xfa,
                       kSfxStopTone = 0xfb,
                       kSfxHoldBegin = 0xfc,
                       kSfxWaitRelease = 0xfd, /* SFX_WAIT_REPEASE in its trace */
                       kSfxTrace = 0xfe,
                       kSfxTerm = 0xff
};

/* derived name: SFX_JUMP carried out: one of two places by a condition; a place that is not given
 * is the next command (-3), or the one behind it (-2). INFERRED as a function of the file: its four
 * variables are written twice and stand in the order they are declared (0xee415d to 0xee41fc), which
 * the locals of FUN_00ee22d0 itself, nearly all written once, do not keep */
static inline int jump(Track00ee5770 *track, s64 at) /* derived name */
{
    const s32 condition = FUN_00ee0620(track, 0);
    s32 kind = FUN_00ee0620(track, -1);
    s32 target = FUN_00ee0620(track, -3);
    s32 otherKind = FUN_00ee0620(track, -1);
    s32 otherTarget = FUN_00ee0620(track, -3);
    if (kind < 0 && otherKind < 0) {
        kind = 0;
        target = -3;
        otherKind = 0;
        otherTarget = -2;
    } else if (otherKind < 0) {
        otherKind = 0;
        otherTarget = -3;
    }
    TRACK_TRACE(track, D_15c32ff, condition, kind, target, otherKind, otherTarget);
    if (condition)
        return FUN_00ee5770(track, kind, target, at);
    return FUN_00ee5770(track, otherKind, otherTarget, at);
}

/* derived name: a track's next command, read and carried out; -8 when the
 * sequence ends first or the command is not known */
int FUN_00ee22d0(Track00ee5770 *track, float elapsed) /* derived name */
{
    const s64 at = track->position;
    u32 command;
    do {
        command = reinterpret_cast<const u8 *>(track->address)[track->position++];
        if (command >= kCommandFirst)
            break;
        if (track->length <= u64(track->position))
            return -8;
    } while (true);
    switch (command) {
        /* what FUN_00f0f8d0 gives back to SFX_LET: the switch's own words, not the case's: each
         * keeps a place in the frame that no command's range shares (0xee3de2, 0xee3e27), and no
         * block of the function ends with them (0xee27ce returns by a jump). The place is INFERRED by
         * exclusion: the bytes show the frame only */
        u64 length;
        u32 variable;
    case kSfxNone:
        TRACK_TRACE(track, D_15c327c);
        return 0;
    case kSfxWait: {
        const s32 seconds = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c3292, seconds);
        track->wait += seconds * 1000;
        return 0;
    }
    case kSfxReturn: {
        const s32 wanted = FUN_00ee0620(track, 1);
        TRACK_TRACE(track, D_15c32ab, wanted);
        if (wanted) {
            if (track->returnTop < 0) {
                track->ended = 1;
            } else {
                const Return00ee5770 *place = &track->returns[track->returnTop];
                track->start = place->start;
                track->position = place->position;
                track->length = place->length;
                track->address =
                    track->start ? track->start + reinterpret_cast<s64>(track->player.object->base)
                                 : 0;
                --track->returnTop;
            }
        }
        return 0;
    }
    case kSfxLoopBegin: {
        const u32 count = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c32c6, count);
        return pushLoop(track, count, 0, 0);
    }
    case kSfxLoopEnd:
        TRACK_TRACE(track, D_15c32e5);
        return FUN_00ee0190(track, at);
    case kSfxJump:
        return jump(track, at);
    case kSfxSwitch: {
        const s32 value = FUN_00ee0620(track, 0);
        const s32 otherKind = FUN_00ee0620(track, 0);
        const s32 otherTarget = FUN_00ee0620(track, -3);
        s32 index = 0;
        while (u64(track->position) < track->length &&
               reinterpret_cast<const u8 *>(track->address)[track->position] < kCommandFirst) {
            const s32 choice = FUN_00ee0620(track, -2);
            const s32 kind = FUN_00ee0620(track, 0);
            const s32 target = FUN_00ee0620(track, -3);
            if (value == choice) {
                TRACK_TRACE(track, D_15c3324, value, index, choice, kind, target);
                return FUN_00ee5770(track, kind, target, at);
            }
            ++index;
        }
        TRACK_TRACE(track, D_15c334b, value, index, otherKind, otherTarget);
        return FUN_00ee5770(track, otherKind, otherTarget, at);
    }
    case kSfxMarker: {
        const s32 value = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c336f, value);
        const Owner00edd500 *owner = track->player.owner;
        if (owner->notify)
            owner->notify(owner->id, kNotifyMarker, value, 0, 0, owner->notifyContext);
        return 0;
    }
    case kSfxStopTone: {
        const s32 first = FUN_00ee0620(track, 0);
        const s32 second = FUN_00ee0620(track, 0);
        const s32 mode = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c338a, first, second, mode);
        switch (mode) {
        case 0:
            return FUN_00ee5950(&track->player, first, second, kStateStop);
        case 1:
            return FUN_00ee5950(&track->player, first, second, kStateRelease);
        case 2:
            return FUN_00ee5950(&track->player, first, second, 5);
        }
        return FUN_00ee0540(-8, 0, 1564, D_15c33ae, mode);
    }
    case kSfxBreakTone: {
        const s32 first = FUN_00ee0620(track, 0);
        const s32 second = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c33c6, first, second);
        return FUN_00ee5950(&track->player, first, second, kStateBreak);
    }
    case kSfxHoldBegin: {
        const s32 value = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c33e8, value);
        return 0;
    }
    case kSfxWaitRelease:
        if (!(track->player.parameters.unknown28 & 8))
            restartTrack(track, at);
        TRACK_TRACE(track, D_15c3407);
        return 0;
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
    case kSfxLet: {
        s32 id = -1;
        if (track->length > u64(track->position)) {
            const u8 *bytes = reinterpret_cast<const u8 *>(track->address);
            const u8 kind = bytes[track->position++];
            if ((kind & 0xf0) == 0x70) {
                Evaluator00eeaed0 evaluator = {track->player.object, &track->player.owner->scope};
                FUN_00f0f8d0(&evaluator, reinterpret_cast<const char *>(bytes + track->position),
                             &variable, &length);
                track->position += u32(length);
                id = variable;
            }
        }
        const s32 value = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c3455, id, value);
        if (id < 0)
            return -1;
        const u32 kind = id & 0xff0000;
        const u32 index = id & 0xffff;
        switch (kind) {
        case 0x40000:
            if (index >= 4)
                return -1;
            track->stream.levels[index] = float(value);
            return 0;
        case 0x50000:
            if (index >= 32)
                return -1;
            D_5a8e020[index] = float(value);
            return 0;
        case 0x10000:
            return FUN_00f0a310(&track->player.owner->scope, track->player.object, index, 0,
                                float(value));
        case 0x20000:
            return FUN_00f0a6f0(index, 0, 0, float(value));
        }
        return -1;
    }
    case kSfxMidiPlay: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 sound = FUN_00ee0620(track, 0);
        const s32 note = FUN_00ee0620(track, 0);
        const s32 velocity = FUN_00ee0620(track, 0x1000);
        const s32 mode = FUN_00ee0620(track, 0);
        const s32 last = FUN_00ee0620(track, 0);
        Range00ee0d50 range;
        const Range00ee0d50 *part = readRange(track, &range);
        TRACK_TRACE(track, D_15c3474, key, sound, note, velocity, mode, last);
        playSound(track, key, 0, sound, note, velocity << 2, mode, last, part);
        return 0;
    }
    case kSfxMidiStop: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 all = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c34a1, key, all);
        return setPlayersState(track, key, kStateStop, all);
    }
    case kSfxMidiRelease: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 all = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c34c2, key, all);
        return setPlayersState(track, key, kStateRelease, all);
    }
    case kSfxMidiSync: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 all = FUN_00ee0620(track, 0);
        const s32 fading = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c34e6, key, all, fading);
        waitForPlayers(track, key, all, fading, elapsed, at);
        return 0;
    }
    case kSfxMidiParam: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 type = FUN_00ee0620(track, 0);
        const s32 value = FUN_00ee0620(track, 0);
        const s32 time = FUN_00ee0620(track, 0);
        const s32 first = FUN_00ee0620(track, 0);
        const s32 second = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c350a, key, type, value, time, first);
        return FUN_00ee5c10(track, key, type, value, time, (first ? 1 : 0) | chosenPlayers(second));
    }
    case kSfxMidiAdsr: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 attack = FUN_00ee0620(track, 0);
        const s32 attackMode = FUN_00ee0620(track, 0);
        const s32 attackRate = FUN_00ee0620(track, 0);
        const s32 decayRate = FUN_00ee0620(track, 0);
        const s32 sustainLevel = FUN_00ee0620(track, 0);
        const s32 sustainMode = FUN_00ee0620(track, 0);
        const s32 sustainRate = FUN_00ee0620(track, 0);
        const s32 releaseMode = FUN_00ee0620(track, 0);
        const s32 releaseRate = FUN_00ee0620(track, 0);
        const s32 all = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c3535, key, attack, attackMode, attackRate, decayRate, sustainLevel,
                    sustainMode, sustainRate, releaseMode, releaseRate, all);
        const u32 flags = chosenPlayers(all);
        const u32 value = adsrValue(attackMode, attackRate, decayRate, sustainLevel, sustainMode,
                                    sustainRate, releaseMode, releaseRate);
        setPlayersEnvelope(track, key, kEnvelopeAdsr, value, flags);
        return 0;
    }
    case kSfxMidiEnvelope: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 attackMode = FUN_00ee0620(track, 0);
        const s32 attackRate = FUN_00ee0620(track, 0);
        const s32 level = FUN_00ee0620(track, 0);
        const s32 time = FUN_00ee0620(track, 0);
        const s32 all = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c356e, key, attackMode, attackRate, level, time, all);
        const u32 flags = chosenPlayers(all);
        const u32 value = envelopeValue(attackMode, attackRate, level, time);
        setPlayersEnvelope(track, key, kEnvelopeTimed, value, flags);
        return 0;
    }
    case kSfxPlay: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 sound = FUN_00ee0620(track, 0);
        const s32 note = FUN_00ee0620(track, 0);
        const s32 velocity = FUN_00ee0620(track, 0x1000);
        const s32 mode = FUN_00ee0620(track, 0);
        const s32 last = FUN_00ee0620(track, 0);
        Range00ee0d50 range;
        const Range00ee0d50 *part = readRange(track, &range);
        TRACK_TRACE(track, D_15c359b, key, sound, note, velocity, mode, last);
        playSound(track, key | kOwnersKey, 1, sound, note, velocity << 2, mode, last, part);
        return 0;
    }
    case kSfxStopOwners: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 all = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c35c3, key, all);
        return setPlayersState(track, key | kOwnersKey, kStateStop, all);
    }
    case kSfxReleaseOwners: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 all = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c35df, key, all);
        return setPlayersState(track, key | kOwnersKey, kStateRelease, all);
    }
    case kSfxSyncOwners: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 all = FUN_00ee0620(track, 0);
        const s32 fading = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c35fe, key, all, fading);
        waitForPlayers(track, key | kOwnersKey, all, fading, elapsed, at);
        return 0;
    }
    case kSfxPlayById: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 index = FUN_00ee0620(track, 0);
        const s32 mode = FUN_00ee0620(track, 0);
        const s32 last = FUN_00ee0620(track, 0);
        Range00ee0d50 range;
        const Range00ee0d50 *part = readRange(track, &range);
        TRACK_TRACE(track, D_15c361d, key, index, mode, last);
        PlayerSetup00edd0c0 setup;
        preparePlay(&setup, kSetupSize, track, key, kPlayRequest, mode, last, part);
        setup.request = index;
        FUN_00edbff0(&track->player, track->player.owner, &setup, 0);
        return 0;
    }
    case kSfxPlayWaveform: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 index = FUN_00ee0620(track, 0);
        const s32 mode = FUN_00ee0620(track, 0);
        const s32 last = FUN_00ee0620(track, 0);
        Range00ee0d50 range;
        const Range00ee0d50 *part = readRange(track, &range);
        TRACK_TRACE(track, D_15c3645, key, index, mode, last);
        PlayerSetup00edd0c0 setup;
        preparePlay(&setup, sizeof(setup), track, key, kPlayWaveform, mode, last, part);
        setup.waveform.unknown0 = 0;
        setup.waveform.index = index;
        FUN_00edbff0(&track->player, track->player.owner, &setup, 0);
        return 0;
    }
    case kSfxPlaySequence: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 index = FUN_00ee0620(track, 0);
        const s32 mode = FUN_00ee0620(track, 0);
        const s32 last = FUN_00ee0620(track, 0);
        Range00ee0d50 range;
        const Range00ee0d50 *part = readRange(track, &range);
        TRACK_TRACE(track, D_15c3670, key, index, mode, last);
        PlayerSetup00edd0c0 setup;
        preparePlay(&setup, kSetupSize, track, key, kPlaySequence, mode, last, part);
        setup.sequence.kind = 0;
        setup.sequence.index = index;
        FUN_00edbff0(&track->player, track->player.owner, &setup, 0);
        return 0;
    }
    case kSfxPlayExternal: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 index = FUN_00ee0620(track, 0);
        const s32 mode = FUN_00ee0620(track, 0);
        const s32 last = FUN_00ee0620(track, 0);
        Range00ee0d50 range;
        const Range00ee0d50 *part = readRange(track, &range);
        TRACK_TRACE(track, D_15c369b, key, index, mode, last);
        PlayerSetup00edd0c0 setup;
        preparePlay(&setup, kSetupSize, track, key, kPlayExternal, mode, last, part);
        setup.request = index;
        FUN_00edbff0(&track->player, track->player.owner, &setup, 0);
        return 0;
    }
    case kCommandUnsupported:
        return FUN_00ee0540(-8, 0, 1801, D_15c36c6, command);
    case kSfxPlayTone: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 bank = FUN_00ee0620(track, 0);
        const s32 sound = FUN_00ee0620(track, 0);
        const s32 note = FUN_00ee0620(track, 0);
        const s32 velocity = FUN_00ee0620(track, 0x1000);
        const s32 mode = FUN_00ee0620(track, 0);
        const s32 last = FUN_00ee0620(track, 0);
        Range00ee0d50 range;
        const Range00ee0d50 *part = readRange(track, &range);
        TRACK_TRACE(track, D_15c36e2, key, bank, sound, note, velocity, mode, last);
        playSound(track, key, bank, sound, note, velocity << 2, mode, last, part);
        return 0;
    }
    case kSfxStop: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 all = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c35c3, key, all);
        return setPlayersState(track, key, kStateStop, all);
    }
    case kSfxRelease: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 all = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c35df, key, all);
        return setPlayersState(track, key, kStateRelease, all);
    }
    case kSfxBreak: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 all = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c3712, key, all);
        return setPlayersState(track, key, kStateBreak, all);
    }
    case kSfxSync: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 all = FUN_00ee0620(track, 0);
        const s32 fading = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c35fe, key, all, fading);
        waitForPlayers(track, key, all, fading, elapsed, at);
        return 0;
    }
    case kSfxSetParam:
    case kSfxSetParamTimed: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 type = FUN_00ee0620(track, 0);
        const s32 third = FUN_00ee0620(track, 0);
        const s32 fourth = FUN_00ee0620(track, 0);
        const s32 value = command == kSfxSetParam ? third : fourth;
        const s32 time = command == kSfxSetParam ? fourth : third;
        const s32 first = FUN_00ee0620(track, 0);
        const s32 second = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c372f, key, type, value, time, first, second);
        return FUN_00ee5c10(track, key, type, value, time, (first ? 1 : 0) | chosenPlayers(second));
    }
    case kSfxSetMyParam:
    case kSfxSetMyParamTimed: {
        const u32 type = FUN_00ee0620(track, 0);
        const s32 third = FUN_00ee0620(track, 0);
        const s32 fourth = FUN_00ee0620(track, 0);
        const s32 value = command == kSfxSetMyParam ? third : fourth;
        const u32 time = command == kSfxSetMyParam ? fourth : third;
        const s32 add = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c375c, type, value, time, add);
        return setOwnParameter(track, type, value, time, add ? 1 : 0);
    }
    case kSfxAdsr: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 attack = FUN_00ee0620(track, 0);
        const s32 attackMode = FUN_00ee0620(track, 0);
        const s32 attackRate = FUN_00ee0620(track, 0);
        const s32 decayRate = FUN_00ee0620(track, 0);
        const s32 sustainLevel = FUN_00ee0620(track, 0);
        const s32 sustainMode = FUN_00ee0620(track, 0);
        const s32 sustainRate = FUN_00ee0620(track, 0);
        const s32 releaseMode = FUN_00ee0620(track, 0);
        const s32 releaseRate = FUN_00ee0620(track, 0);
        const s32 all = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c37a5, key, attack, attackMode, attackRate, decayRate, sustainLevel,
                    sustainMode, sustainRate, releaseMode, releaseRate, all);
        const u32 flags = chosenPlayers(all);
        const u32 value = adsrValue(attackMode, attackRate, decayRate, sustainLevel, sustainMode,
                                    sustainRate, releaseMode, releaseRate);
        setPlayersEnvelope(track, key, kEnvelopeAdsr, value, flags);
        return 0;
    }
    case kSfxEnvelope: {
        const s32 key = FUN_00ee0620(track, 0);
        const s32 attackMode = FUN_00ee0620(track, 0);
        const s32 attackRate = FUN_00ee0620(track, 0);
        const s32 level = FUN_00ee0620(track, 0);
        const s32 time = FUN_00ee0620(track, 0);
        const s32 all = FUN_00ee0620(track, 0);
        TRACK_TRACE(track, D_15c37d9, key, attackMode, attackRate, level, time, all);
        const u32 flags = chosenPlayers(all);
        const u32 value = envelopeValue(attackMode, attackRate, level, time);
        setPlayersEnvelope(track, key, kEnvelopeTimed, value, flags);
        return 0;
    }
    default:
        TRACK_TRACE(track, D_15c3805);
        return FUN_00ee0540(-8, 0, 1923, D_15c381e, command);
    }
}

extern const char D_15c3253[]; /* "$%x,$%p,$%p:MIDI_NOTE $%02x,$%02x,$%02x\n" */

static const s32 kControlVolume = 4; /* derived name */
static const s32 kControlPan = 10;   /* derived name */
static const u32 kBanks = 4;         /* derived name */
static const u32 kNotePlayers =
    32; /* derived name: the most a note makes (rbp-0x130 to rbp-0x30) */

/* derived names: the setup of a player that plays a sound by its key, 0x30 bytes in
 * FUN_00ee4c50's frame (rbp-0x170 to rbp-0x140) */
struct NoteSetup00ee4c50 : PlayerSetupHead00edbff0 { /* derived name */
    SoundKey00ee5950 key;                            /* +0x28 */
};

static const u32 kChannelPlayers = 0x20000000; /* derived name: the players of a channel */

/* derived names: a channel's settings as the controls they are sent as: the volume by the
 * expression (0xee4eb7, 0xee5251, 0xee52b6, 0xee53b7), the pan (0xee4ef2, 0xee5299, 0xee53fc) and
 * the bend (0xee4f08, 0xee544a) */
static inline float channelVolume(const Channel00ee5650 *state)
{
    return float(state->volume) / 128.0f * (float(state->expression) / 128.0f);
}

static inline float channelPan(const Channel00ee5650 *state)
{
    return float(state->pan << 4) / 4096.0f;
}

static inline float channelBend(const Channel00ee5650 *state)
{
    return float(state->pitchBend) / 16384.0f;
}

/* derived name: a state set on a channel's players (0xee4d8e, 0xee5132, 0xee549a, 0xee550a) */
static inline void setChannelState(Track00ee5770 *track, u32 channel, int state)
{
    SndxStateChange00ede020 change;
    change.state = state;
    FUN_00edd7f0(&track->player, channel, FUN_00edd740, &change, kChannelPlayers);
}

/* derived name: a control set on a channel's players (0xee52ef, 0xee53cd, 0xee5418, 0xee5466) */
static inline void setChannelControl(Track00ee5770 *track, u32 channel, s32 parameter, float value)
{
    Control00ee5c10 control = {parameter, 0.0f, value, 0.0f};
    FUN_00edd7f0(&track->player, channel, FUN_00eddac0, &control, kChannelPlayers);
}

/* derived name: a channel made as a MIDI reset leaves it, by the low four bits of a message's
 * first byte (0xee5324; each turn of FUN_00ee0d50's two loops) */
static inline void resetChannel(Track00ee5770 *track, u8 status)
{
    const u64 channel = status & 0xf;
    const u16 mask = ~(1 << channel);
    track->midi.masks.mono &= mask;
    track->midi.masks.held &= mask;
    track->midi.channels[channel].program = 0;
    track->midi.channels[channel].bank = 0;
    track->midi.channels[channel].soundBank = 0;
    track->midi.channels[channel].data = 0;
    track->midi.channels[channel].volume = 0x7f;
    track->midi.channels[channel].expression = 0x7f;
    track->midi.channels[channel].pan = 0;
    track->midi.channels[channel].pitchBend = 0;
}

/* derived name: a control of a player set at once (0xee4f0d, 0xee4f68, 0xee4fa3) */
static inline void setControl(Player00edd500 *player, s32 parameter, float value)
{
    Control00ee5c10 control = {parameter, 0.0f, value, 0.0f};
    FUN_00eddac0(player, &control, 0);
}

/* derived name: a note message of a track, on or off (a velocity of 0 is off too): the key's
 * players released, unless the channel holds them, or the sound of the channel's bank and program
 * played with the channel's volume, pan and bend; a channel that sounds one note stops its players
 * first */
void FUN_00ee4c50(Track00ee5770 *track, const u8 *message, bool on) /* derived name */
{
    u8 status;
    u8 note;
    u8 velocity;
    u32 channel;
    bool silent;
    u32 bit;
    bool off;
    u32 held;
    u32 key;
    status = message[0];
    note = message[1];
    velocity = message[2];
    channel = status & 0xf;
    TRACK_TRACE(track, D_15c3253, status, note, velocity);
    silent = !velocity;
    bit = 1 << channel;
    off = !on || silent;
    held = track->midi.masks.held & bit;
    if (off && held)
        return;
    key = channel << 24 | note;
    if (off) {
        setPlayersState(track, key, kStateRelease, 0);
    } else {
        Player00edd500 *players[kNotePlayers];
        NoteSetup00ee4c50 setup;
        const Channel00ee5650 *state;
        u32 bank;
        u16 soundBank;
        u16 level;
        s32 id;
        s32 count;
        s32 i;
        if (track->midi.masks.mono & bit)
            setChannelState(track, channel, kStateStop);
        state = &track->midi.channels[channel];
        bank = state->bank;
        if (bank >= kBanks)
            return;
        soundBank = state->soundBank;
        level = velocity << 7;
        id = track->player.owner->bankIds[bank];
        if (id < 0)
            id = track->player.id;
        setup.size = sizeof(setup);
        setup.id = id;
        setup.unknown10 = key;
        setup.unknown14 = channel;
        setup.kind = kPlaySound;
        setup.flags = 0;
        setup.unknown18 = 0;
        setup.range = 0;
        setup.fade = track->fade;
        setup.key.unknown0 = soundBank;
        setup.key.first = state->program;
        setup.key.note = note;
        setup.key.velocity = level;
        count = FUN_00edbff0(&track->player, track->player.owner, &setup, players);
        for (i = 0; i < count; ++i) {
            Player00edd500 *player;
            float volume;
            float pan;
            float bend;
            player = players[i];
            volume = channelVolume(state);
            pan = channelPan(state);
            bend = channelBend(state);
            setControl(player, kControlVolume, volume);
            setControl(player, kControlPan, pan);
            setControl(player, kControlPitchBend, bend);
        }
    }
}

extern const char D_15c3220[]; /* "$%x,$%p,$%p:MIDI_CONTROL_CHANGE $%02x,$%02x,$%02x\n" */

static const u32 kStatusControlChange =
    0xb0;                                  /* derived name: the message's first byte (0xee1328) */
static const u32 kNotifyController = 0x21; /* derived name */
static const u32 kNotifyData = 0x23;       /* derived name */

/* derived names: the controllers a track takes, by their numbers in the MIDI standard */
enum MidiController00ee5010 {
    kControllerBank = 0,        /* derived name */
    kControllerData = 6,        /* derived name */
    kControllerVolume = 7,      /* derived name */
    kControllerPan = 10,        /* derived name */
    kControllerExpression = 11, /* derived name */
    kControllerSoundBank = 32,  /* derived name */
    kControllerHold = 64,       /* derived name */
    kControllerDataUp = 96,     /* derived name */
    kControllerDataDown = 97,   /* derived name */
    kControllerCommand = 99,    /* derived name */
    kControllerSoundOff = 120,  /* derived name */
    kControllerReset = 121,     /* derived name */
    kControllerNotesOff = 123,  /* derived name */
    kControllerMono = 126,      /* derived name */
    kControllerPoly = 127       /* derived name */
};

/* derived names: what controller 99 asks a track for */
enum MidiCommand00ee5010 {
    kMidiLoopBegin = 20, /* derived name: the data its turns (0xee5570) */
    kMidiNotify = 22,    /* derived name: the data told to the owner (0xee51f9) */
    kMidiLoopEnd = 30    /* derived name (0xee553a) */
};

/* derived name: a control change message of a track: told to the owner where it asks for the
 * controller, then kept in the channel and sent on to its players */
// NONMATCHING: unit alone, not linked: 1610 bytes against 1588, 361
// instructions against 353 (nops apart), 340 of them the base's.
// With the trace function's unit beside it and the link's standard passes run (a diagnostic, not the
// link) it has the base's 1588 bytes and 353 instructions, 350 of them the base's: the owner's id and
// context are read ahead of the data there, the base reads them behind it (0xee521b to 0xee522d).
int FUN_00ee5010(Track00ee5770 *track, const u8 *message) /* derived name */
{
    u8 status;
    u8 controller;
    u8 value;
    u32 channel;
    const Owner00edd500 *owner;
    const Channel00ee5650 *state;
    status = message[0];
    controller = message[1];
    value = message[2];
    TRACK_TRACE(track, D_15c3220, status, controller, value);
    channel = status & 0xf;
    owner = track->player.owner;
    if (((owner->firstController <= controller) & (controller <= owner->lastController)) &&
        owner->notify)
        owner->notify(owner->id, kNotifyController,
                      controller << 8 | (kStatusControlChange | channel) << 16 | value, 0, 0,
                      owner->notifyContext);
    switch (controller) {
    case kControllerBank:
        track->midi.channels[channel].bank = value;
        break;
    case kControllerSoundBank:
        track->midi.channels[channel].soundBank = value;
        break;
    case kControllerData:
        track->midi.channels[channel].data = value;
        break;
    case kControllerVolume:
        track->midi.channels[channel].volume = value;
        setChannelControl(track, channel, kControlVolume,
                          channelVolume(&track->midi.channels[channel]));
        break;
    case kControllerPan:
        track->midi.channels[channel].pan = value - 64;
        setChannelControl(track, channel, kControlPan, channelPan(&track->midi.channels[channel]));
        break;
    case kControllerExpression:
        track->midi.channels[channel].expression = value;
        setChannelControl(track, channel, kControlVolume,
                          channelVolume(&track->midi.channels[channel]));
        break;
    case kControllerHold:
        if (value >= 64) {
            track->midi.masks.held |= 1 << channel;
        } else {
            setChannelState(track, channel, kStateRelease);
            track->midi.masks.held &= ~(1 << channel);
        }
        break;
    case kControllerDataUp:
        ++track->midi.channels[channel].data;
        break;
    case kControllerDataDown:
        --track->midi.channels[channel].data;
        break;
    case kControllerCommand:
        switch (value) {
        case kMidiLoopBegin:
            return pushLoop(track, track->midi.channels[channel].data, 0, 0);
        case kMidiNotify:
            owner = track->player.owner;
            if (owner->notify)
                owner->notify(owner->id, kNotifyData, track->midi.channels[channel].data, 0, 0,
                              owner->notifyContext);
            break;
        case kMidiLoopEnd:
            return FUN_00ee0190(track, 0);
        }
        break;
    case kControllerSoundOff:
        setChannelState(track, channel, kStateStop);
        break;
    case kControllerReset:
        state = &track->midi.channels[channel];
        resetChannel(track, status);
        setChannelControl(track, channel, kControlVolume, channelVolume(state));
        setChannelControl(track, channel, kControlPan, channelPan(state));
        setChannelControl(track, channel, kControlPitchBend, channelBend(state));
        break;
    case kControllerNotesOff:
        setChannelState(track, channel, kStateRelease);
        break;
    case kControllerMono:
        track->midi.masks.mono |= 1 << channel;
        break;
    case kControllerPoly:
        track->midi.masks.mono &= ~(1 << channel);
        break;
    }
    return 0;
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

/* derived name: the track's channels made as a MIDI reset leaves them */
static inline void resetChannels(Track00ee5770 *track)
{
    for (u32 i = 0; i < kChannels; ++i)
        resetChannel(track, i);
}

/* derived name: a track made ready for what it is started with: nothing of
 * its own for MIDI messages sent to it, or the sequence at an index of its
 * object: a MIDI sequence's division and tick, a stream's markers (lines
 * 260 and 265 report a marker out of range and a range out of the
 * sequence); line 216 reports a missing sequence */
// NONMATCHING: 919 bytes against 885, 204 instructions against 199, 142 of them the base's; the
// blocks and tests are in the base's order. (1) The channel loops' mask is in ebx in the base (rbx
// saved for it), here in a scratch register; (2) the stream's word at +0x30 is stored through the
// cleared block's address in the base (`mov dword [rax+0x30], 0`, 0xee0fb4), here from the track;
// (3) the base tests `range` inside the block loop on every pass (0xee0fe4), here the loop is
// copied on it; (4) the base reads the block's count (0xee0fe9) ahead of the range's ends.
int FUN_00ee0d50(Track00ee5770 *track, const PlayerSetup00edd0c0 *start) /* derived name */
{
    const Range00ee0d50 *range = start->range;
    track->ended = 0;
    track->unknown3f2 = 0;
    track->stepping = 1;
    track->wait = 0;
    track->loopTop = -1;
    track->returnTop = -1;
    track->fade = start->fade;
    switch (start->sequence.kind) {
    case 0: {
        const u32 index = start->sequence.index;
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
            clearMemory(track->stream.levels, sizeof track->stream.levels);
            track->stream.valuesSet = 0;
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
                            const s32 count = table->count;
                            const s32 first = range->first;
                            const s32 last = range->last;
                            if (count <= first || count <= last)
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
            track->midi.status = 0;
            const u16 division = sequence->unknown6;
            track->midi.division = division;
            track->midi.tick = 500000.0f / float(division);
            track->midi.masks = ChannelMasks00ee0d50();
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
        track->midi.status = 0;
        track->midi.division = 0;
        track->midi.tick = 0.0f;
        track->midi.masks = ChannelMasks00ee0d50();
        resetChannels(track);
        track->start = 0;
        track->length = 0;
        track->position = 0;
        track->address = 0;
        break;
    }
    return 0;
}

extern const char D_15c30a8[]; /* "Infinity loop !!\n" */
extern const char D_15c30ba[]; /* "$%x,$%p,$%p:MIDI_DELTA %d,%d\n" */
extern const char D_15c30d8[]; /* "$%x,$%p,$%p:MIDI_KEY_PRESSURE $%02x,$%02x,$%02x\n" */
extern const char D_15c3109[]; /* "$%x,$%p,$%p:MIDI_PROGRAM_CHANGE $%02x,$%02x\n" */
extern const char D_15c3136[]; /* "$%x,$%p,$%p:MIDI_CHANNEL_PRESSURE $%02x,$%02x\n" */
extern const char D_15c3165[]; /* "$%x,$%p,$%p:MIDI_LOOP_BEGIN \"%s\"\n" */
extern const char D_15c3187[]; /* "$%x,$%p,$%p:MIDI_LOOP_END \"%s\"\n" */
extern const char D_15c31a7[]; /* "$%x,$%p,$%p:MIDI_END\n" */
extern const char D_15c31bd[]; /* "$%x,$%p,$%p:MIDI_BPM %d\n" */
extern const char D_15c31d6[]; /* "Unknown MIDI message %02X\n" */

void FUN_00ed1a40(void *buffer, const void *data, u64 size); /* derived name (leaf_00ed1a40.cpp) */
int FUN_00edc860(Player00edd500 *player);                    /* derived name (leaf_00edd500.cpp) */

/* derived names: the messages of a MIDI sequence, the high half of the status */
enum MidiMessage00ee10d0 {
    kMidiNoteOff = 0x80,         /* derived name */
    kMidiNoteOn = 0x90,          /* derived name */
    kMidiKeyPressure = 0xa0,     /* named by its trace (0xee1571) */
    kMidiControlChange = 0xb0,   /* derived name */
    kMidiProgramChange = 0xc0,   /* named by its trace (0xee149e) */
    kMidiChannelPressure = 0xd0, /* named by its trace (0xee1400) */
    kMidiPitchBend = 0xe0,       /* named by its trace (FUN_00ee5650) */
    kMidiMeta = 0xf0             /* derived name: a kind and a length follow */
};

/* derived names: the kinds of a meta event a track knows */
enum MidiMeta00ee10d0 {
    kMetaMarker = 0x06, /* derived name: "[" at its end begins a loop, "]" at its start ends one */
    kMetaEnd = 0x2f,    /* named by its trace (0xee1cb7) */
    kMetaTempo = 0x51   /* named by its trace (0xee1d44) */
};

static const u8 kStatePaused = 0x2;     /* derived name: a player's state (0xee10fc) */
static const u8 kStateReleased = 0x8;   /* derived name: a player's state (0xee1140) */
static const u8 kStateStopped = 0x40;   /* derived name: a player's state (0xee111f) */
static const u32 kNotifyMessage = 0x20; /* derived name (0xee18da) */
static const u32 kTurns = 0x4001;       /* derived name: the commands one call goes through */
static const u8 kKindSent = 0x80;       /* derived name: a track of messages sent to its owner */

/* derived name: a key pressure message of a track: its trace (0xee1521, 0xee19fc) */
static inline void keyPressure(Track00ee5770 *track, const u8 *message) /* derived name */
{
    TRACK_TRACE(track, D_15c30d8, message[0], message[1], message[2]);
}

/* derived name: a channel pressure message of a track: its trace (0xee13cb, 0xee1b34) */
static inline void channelPressure(Track00ee5770 *track, const u8 *message) /* derived name */
{
    TRACK_TRACE(track, D_15c3136, message[0], message[1]);
}

/* derived name: a program change message of a track: the channel's sound kept (0xee1455,
 * 0xee1967) */
static inline void programChange(Track00ee5770 *track, const u8 *message) /* derived name */
{
    const u8 status = message[0];
    const u32 channel = status & 0xf;
    const u8 program = message[1];
    TRACK_TRACE(track, D_15c3109, status, program);
    track->midi.channels[channel].program = program;
}

/* derived name: the next byte of a track's sequence */
static inline u8 readByte(Track00ee5770 *track) /* derived name */
{
    return reinterpret_cast<const u8 *>(track->address)[track->position++];
}

/* derived name: a number of a MIDI sequence, seven bits a byte, the top bit set on all but the
 * last (0xee1760, 0xee1c30, 0xee1ec0) */
static inline u32 readVariable(Track00ee5770 *track) /* derived name */
{
    u32 value = 0;
    u8 byte;
    do {
        byte = readByte(track);
        value = value << 7 | (byte & 0x7f);
    } while (byte & 0x80);
    return value;
}

/* derived name: the wait to a MIDI sequence's next message (0xee1754, 0xee1e9b) */
static inline void readDelta(Track00ee5770 *track) /* derived name */
{
    const u32 ticks = readVariable(track);
    const s32 wait = ticks * track->midi.tick;
    track->wait += wait;
    TRACK_TRACE(track, D_15c30ba, ticks, wait);
}

/* derived name: a tempo's three bytes: microseconds a beat (0xee1d36, 0xee1e4f) */
static inline s32 midiTempo(const u8 *data) /* derived name */
{
    return data[0] << 16 | data[1] << 8 | data[2];
}

/* derived name: a track told the rate of its time (its kind's place at +0x50 of the table at
 * 0x57ad7b0, called by FUN_00ede020): the messages sent to its owner, or its sequence's commands
 * up to that time; a track with nothing left to play and no player under it is given back */
/* derived name: whether a player is in a state (0xee10fc, 0xee111f, 0xee1140, 0xee2192,
 * 0xee21a0) */
static inline bool isInState(const Player00edd500 *player, u8 state)
{
    return player->parameters.unknown28 & state;
}

/* derived name: whether a track has nothing left to play (0xee1118 to 0xee1142, 0xee2184 to
 * 0xee21a2) */
static inline bool isOver(const Track00ee5770 *track)
{
    return track->ended || isInState(&track->player, kStateStopped) ||
           (!track->unknown3f2 && isInState(&track->player, kStateReleased));
}

// NONMATCHING: unit alone, not linked: 4625 bytes against 4362, 1035 instructions against 969 (nops
// apart), 626 of them the base's. The stream's state shares its place in the frame with the lock's
// count of tries in the base (0xee1267, 0xee12d5), not here; the byte's count is not known there
// (0xee12e9); a meta event's kinds are compared in another order (0xee1c63, 0xee1c79, 0xee1d97);
// bit 8 of the state is tested ahead of +0x3f2 (0xee1136, 0xee2196).
int FUN_00ee10d0(Track00ee5770 *track, f32 rate) /* derived name */
{
    s32 i;
    s32 elapsed;
    s32 result;
    s32 tempo;
    u32 turns;
    u32 count;
    u32 length;
    u64 size;
    f32 seconds;
    bool playing;
    u32 kind;
    u8 status;
    u8 type;
    u8 message[3];
    const Return00ee5770 *place;
    const u8 *data;
    const u8 *text;
    const char *name;
    Owner00edd500 *owner;
    Object00f00860 *messages;
    if (!isInState(&track->player, kStatePaused) || track->stepping) {
        track->stepping = 0;
        if (!isOver(track)) {
            for (i = 0; i <= track->loopTop; ++i)
                track->loops[i].unknown10 = 0;
            seconds =
                (track->player.parameters.isSet(21) ? track->player.parameters.unknown7c : 1.0f) *
                rate * track->player.unknown2d0;
            track->address =
                track->start ? track->start + reinterpret_cast<s64>(track->player.object->base) : 0;
            elapsed = seconds * 1000000.0f;
            playing = true;
            switch (track->kind) {
            case 0:
                track->restarted = 0;
                for (turns = 0; track->wait <= 0 && !track->restarted; ++turns) {
                    if (turns >= kTurns) {
                        track->ended = 1;
                        FUN_00ee0540(-8, 0, 1947, D_15c30a8);
                        playing = false;
                        break;
                    }
                    if (FUN_00ee22d0(track, rate) < 0 || track->ended ||
                        (track->length <= u64(track->position) && track->returnTop < 0)) {
                        track->ended = 1;
                        playing = false;
                        break;
                    }
                    if (track->length <= u64(track->position)) {
                        place = &track->returns[track->returnTop];
                        track->start = place->start;
                        track->position = place->position;
                        track->length = place->length;
                        track->address =
                            track->start
                                ? track->start + reinterpret_cast<s64>(track->player.object->base)
                                : 0;
                        --track->returnTop;
                    }
                    if (track->wait > 0 && track->fade > 0.0f) {
                        seconds = track->wait * 0.000001f;
                        if (track->fade > seconds) {
                            track->fade -= seconds;
                            track->wait = 0;
                        } else {
                            track->fade = 0.0f;
                        }
                    }
                }
                if (playing)
                    track->wait -= elapsed;
                break;
            case 1:
                if (track->position == 0)
                    readDelta(track);
                track->restarted = 0;
                for (turns = 0; track->wait <= 0 && !track->restarted; ++turns) {
                    if (turns >= kTurns) {
                        track->ended = 1;
                        FUN_00ee0540(-8, 0, 2584, D_15c30a8);
                        playing = false;
                        break;
                    }
                    if (reinterpret_cast<const u8 *>(track->address)[track->position] & 0x80) {
                        status = readByte(track);
                        track->midi.status = status;
                    } else {
                        status = track->midi.status;
                    }
                    message[0] = status;
                    owner = track->player.owner;
                    if (owner->firstStatus && owner->lastStatus &&
                        (owner->firstStatus & 0xf0) <= (status & 0xf0) &&
                        (status & 0xf0) <= (owner->lastStatus & 0xf0) &&
                        (owner->firstStatus & 0xf) <= (status & 0xf) &&
                        (status & 0xf) <= (owner->lastStatus & 0xf) && owner->notify) {
                        data = reinterpret_cast<const u8 *>(track->address) + track->position;
                        owner->notify(owner->id, kNotifyMessage,
                                      status << 16 | data[0] << 8 | data[1], 0, 0,
                                      owner->notifyContext);
                    }
                    result = 0;
                    switch (status & 0xf0) {
                    case kMidiNoteOff:
                        message[1] = readByte(track);
                        message[2] = readByte(track);
                        FUN_00ee4c50(track, message, false);
                        break;
                    case kMidiNoteOn:
                        message[1] = readByte(track);
                        message[2] = readByte(track);
                        FUN_00ee4c50(track, message, true);
                        break;
                    case kMidiKeyPressure:
                        message[1] = readByte(track);
                        message[2] = readByte(track);
                        keyPressure(track, message);
                        break;
                    case kMidiControlChange:
                        message[1] = readByte(track);
                        message[2] = readByte(track);
                        result = FUN_00ee5010(track, message);
                        break;
                    case kMidiProgramChange:
                        message[1] = readByte(track);
                        programChange(track, message);
                        break;
                    case kMidiChannelPressure:
                        message[1] = readByte(track);
                        channelPressure(track, message);
                        break;
                    case kMidiPitchBend:
                        message[1] = readByte(track);
                        message[2] = readByte(track);
                        FUN_00ee5650(track, message);
                        break;
                    case kMidiMeta:
                        type = readByte(track);
                        length = readVariable(track);
                        data = reinterpret_cast<const u8 *>(track->address) + track->position;
                        track->position += length;
                        switch (type) {
                        case kMetaMarker:
                            if (length && data[length - 1] == '[') {
                                name = 0;
                                count = 0;
                                if (data[0] == '?') {
                                    name = reinterpret_cast<const char *>(data + 1);
                                    length -= 2;
                                } else {
                                    for (text = data; isDigit(*text); ++text)
                                        count = count * 10 + (*text - '0');
                                    length = 0;
                                }
                                TRACK_TRACE(track, D_15c3165, data);
                                result = pushLoop(track, count, name, length);
                            } else if (data[0] == ']') {
                                TRACK_TRACE(track, D_15c3187, data);
                                result = FUN_00ee0190(track, 0);
                            } else if (track->player.owner->notify) {
                                owner = track->player.owner;
                                owner->notify(owner->id, kNotifyData, 0, 0,
                                              reinterpret_cast<const char *>(data),
                                              owner->notifyContext);
                            }
                            break;
                        case kMetaEnd:
                            TRACK_TRACE(track, D_15c31a7);
                            track->ended = 1;
                            break;
                        case kMetaTempo:
                            TRACK_TRACE(track, D_15c31bd, midiTempo(data));
                            tempo = midiTempo(data);
                            track->midi.tick = f32(tempo) / track->midi.division;
                            break;
                        }
                        break;
                    default:
                        ++track->position;
                        result = FUN_00ee0540(-8, 0, 2555, D_15c31d6, status);
                        break;
                    }
                    if (result < 0 || track->ended || track->length <= u64(track->position)) {
                        track->ended = 1;
                        playing = false;
                        break;
                    }
                    readDelta(track);
                }
                if (playing)
                    track->wait -= elapsed;
                break;
            case kKindSent:
                messages = track->player.owner->messages;
                if (!messages)
                    break;
                FUN_00f00ae0(messages, &size);
                while (size != 0) {
                    State00f00ae0 state;
                    SNDX_SPIN_LOCK(&messages->lock);
                    FUN_00f01b30(messages, 0, &state);
                    count = smaller(state.room, 1);
                    if (count)
                        FUN_00ed1a40(message, state.data, count);
                    sndxSpinUnlock(&messages->lock);
                    kind = message[0] & 0xf0;
                    if (kind == kMidiNoteOff) {
                        if (size < 3)
                            break;
                        FUN_00f00e10(messages, message, 3);
                        FUN_00ee4c50(track, message, false);
                    } else if (kind == kMidiNoteOn) {
                        if (size < 3)
                            break;
                        FUN_00f00e10(messages, message, 3);
                        FUN_00ee4c50(track, message, true);
                    } else if (kind == kMidiKeyPressure) {
                        if (size < 3)
                            break;
                        FUN_00f00e10(messages, message, 3);
                        keyPressure(track, message);
                    } else if (kind == kMidiControlChange) {
                        if (size < 3)
                            break;
                        FUN_00f00e10(messages, message, 3);
                        if (FUN_00ee5010(track, message) < 0) {
                            track->ended = 1;
                            playing = false;
                            break;
                        }
                    } else if (kind == kMidiProgramChange) {
                        if (size < 2)
                            break;
                        FUN_00f00e10(messages, message, 2);
                        programChange(track, message);
                    } else if (kind == kMidiChannelPressure) {
                        if (size < 2)
                            break;
                        FUN_00f00e10(messages, message, 2);
                        channelPressure(track, message);
                    } else if (kind == kMidiPitchBend) {
                        if (size < 3)
                            break;
                        FUN_00f00e10(messages, message, 3);
                        FUN_00ee5650(track, message);
                    } else {
                        FUN_00f00cf0(messages, 1);
                    }
                    FUN_00f00ae0(messages, &size);
                }
                if (playing && messages->queued == 0 && messages->markCount == 0 &&
                    messages->unknown3a)
                    track->ended = 1;
                break;
            }
            track->address = 0;
        }
        if (!track->player.parent) {
            track->player.owner->time += rate;
            track->player.owner->unknown480 += rate;
        }
    }
    if (isOver(track) && !track->player.children.prev->player)
        FUN_00edc860(&track->player);
    return 0;
}
