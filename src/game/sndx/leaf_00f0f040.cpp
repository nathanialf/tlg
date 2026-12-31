/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_argument.h"
#include "tlg_sndx_text.h"
#include "tlg_types.h"

/* derived name: an argument as a pair of numbers; a text gives its number,
 * cut to 16 bits, twice */
static inline Pair00f0f040 argumentPair(const Argument00f0f040 *argument) /* derived name */
{
    Pair00f0f040 pair;
    if (argument->isText()) {
        const s16 number = (s16)(s32)parseNumber(argument->text);
        pair.low = number;
        pair.high = number;
    } else {
        pair = argument->pair;
    }
    return pair;
}

/* derived name: an argument as two 16-bit numbers */
static inline Shorts00f0f040 argumentShorts(const Argument00f0f040 *argument) /* derived name */
{
    const Pair00f0f040 pair = argumentPair(argument);
    Shorts00f0f040 shorts;
    shorts.low = (s16)pair.low;
    shorts.high = (s16)pair.high;
    return shorts;
}

/* derived names: the argument at `index` from the end as a whole number, `fallback` when the
 * list has no such argument: in line in FUN_00ee5d20 (0xee5d63; 0xee5ee4, 0xee604e) */
void argumentUnsigned(const ArgumentList00f0f040 *list, u32 index, u32 fallback,
                      u32 *out) /* derived name */
{
    if (index >= list->count) {
        *out = fallback;
        return;
    }
    *out = (u32)argumentNumber(&list->arguments[list->count - 1 - index]);
}

void argumentSigned(const ArgumentList00f0f040 *list, u32 index, s32 fallback,
                    s32 *out) /* derived name */
{
    if (index >= list->count) {
        *out = fallback;
        return;
    }
    *out = (s32)argumentNumber(&list->arguments[list->count - 1 - index]);
}

/* derived name: the argument at `index` from the end as two 16-bit numbers,
 * `fallback` when the list has no such argument */
void FUN_00f0f040(const ArgumentList00f0f040 *list, u32 index, Shorts00f0f040 fallback,
                  Shorts00f0f040 *out) /* derived name */
{
    if (index >= list->count) {
        *out = fallback;
        return;
    }
    *out = argumentShorts(&list->arguments[list->count - 1 - index]);
}

/* derived names: what FUN_00f0fe30 evaluates a text into: a stack of up to
 * 64 arguments that grows down from the end (the first one pushed is the
 * last of the array, the result the top) */
struct ParsedArguments00f0fe30 { /* derived name */
    u32 count;
    Argument00f0f040 arguments[64]; /* +0x8 */

    /* the argument `depth` below the top */
    Argument00f0f040 *at(u32 depth)
    {
        return &arguments[64 - count + depth];
    }

    Argument00f0f040 *top()
    {
        return &arguments[64 - count];
    }
};

/* derived name: parses `text` for `owner` into `parsed`; negative when it
 * fails (0xf0fe30, not traced) */
int FUN_00f0fe30(void *owner, const char *text, int unknown2, ParsedArguments00f0fe30 *parsed,
                 u64 *length);

/* derived name: the number `text` evaluates to for `owner`, `fallback` when
 * it gives none; without a text the fallback, and nothing through
 * `length` */
void FUN_00f0f1a0(void *owner, const char *text, f32 *out, u64 *length,
                  f32 fallback) /* derived name */
{
    if (text) {
        ParsedArguments00f0fe30 parsed;
        const int result = FUN_00f0fe30(owner, text, 0, &parsed, length);
        if (out && result >= 0) {
            f32 value = fallback;
            if (parsed.count != 0)
                value = argumentNumber(parsed.top());
            *out = value;
        }
    } else {
        if (length)
            *length = 0;
        if (out)
            *out = fallback;
    }
}

/* derived name: FUN_00f0f1a0 for a signed whole number */
void FUN_00f0f370(void *owner, const char *text, s32 fallback, s32 *out,
                  u64 *length) /* derived name */
{
    if (text) {
        ParsedArguments00f0fe30 parsed;
        const int result = FUN_00f0fe30(owner, text, 0, &parsed, length);
        if (out && result >= 0) {
            s32 value = fallback;
            if (parsed.count != 0)
                value = (s32)argumentNumber(parsed.top());
            *out = value;
        }
    } else {
        if (length)
            *length = 0;
        if (out)
            *out = fallback;
    }
}

/* derived name: FUN_00f0f1a0 for an unsigned whole number */
void FUN_00f0f530(void *owner, const char *text, u32 fallback, u32 *out,
                  u64 *length) /* derived name */
{
    if (text) {
        ParsedArguments00f0fe30 parsed;
        const int result = FUN_00f0fe30(owner, text, 0, &parsed, length);
        if (out && result >= 0) {
            u32 value = fallback;
            if (parsed.count != 0)
                value = (u32)argumentNumber(parsed.top());
            *out = value;
        }
    } else {
        if (length)
            *length = 0;
        if (out)
            *out = fallback;
    }
}

/* derived name: FUN_00f0f1a0 for a flag: whether the number is not zero */
void FUN_00f0f700(void *owner, const char *text, bool fallback, bool *out,
                  u64 *length) /* derived name */
{
    if (text) {
        ParsedArguments00f0fe30 parsed;
        const int result = FUN_00f0fe30(owner, text, 0, &parsed, length);
        if (out && result >= 0) {
            bool value = fallback;
            if (parsed.count != 0)
                value = argumentNumber(parsed.top()) != 0.0f;
            *out = value;
        }
    } else {
        if (length)
            *length = 0;
        if (out)
            *out = fallback;
    }
}

/* derived name: the unsigned whole number `text` evaluates to for `owner`
 * (FUN_00f0fe30 with 1), 0 when it gives none or there is no text */
void FUN_00f0f8d0(void *owner, const char *text, u32 *out, u64 *length) /* derived name */
{
    if (text) {
        ParsedArguments00f0fe30 parsed;
        const int result = FUN_00f0fe30(owner, text, 1, &parsed, length);
        if (out && result >= 0) {
            u32 value = 0;
            if (parsed.count != 0)
                value = (u32)argumentNumber(parsed.top());
            *out = value;
        }
    } else {
        if (length)
            *length = 0;
        if (out)
            *out = 0;
    }
}

/* derived name: FUN_00f0f1a0 for a text of up to 15 characters, empty when
 * the evaluation gives none or there is no text */
void FUN_00f0fa90(void *owner, const char *text, char *out, u64 *length) /* derived name */
{
    if (text) {
        ParsedArguments00f0fe30 parsed;
        const int result = FUN_00f0fe30(owner, text, 0, &parsed, length);
        if (out && result >= 0) {
            const char *value = "";
            if (parsed.count != 0)
                value = argumentText(parsed.top());
            copyName(out, value, 16);
        }
    } else {
        if (length)
            *length = 0;
        if (out)
            copyName(out, "", 16);
    }
}

/* derived name: the argument pushed at `index` (0 the first) as a pair of
 * numbers, zeros when the stack holds no such argument; a text is read by the
 * runtime's own parse (0xf0fcb0 to 0xf0fda7, as 0xec0570 to 0xec0678 in
 * FUN_00ec0170) */
static inline Pair00f0f040 parsedPair(ParsedArguments00f0fe30 *parsed, u32 index) /* derived name */
{
    const u32 depth = parsed->count - 1 - index;
    if (depth >= parsed->count) {
        Pair00f0f040 zero = {0.0f, 0.0f};
        return zero;
    }
    const Argument00f0f040 *argument = parsed->at(depth);
    if (!argument->isText())
        return argument->pair;
    const s16 number = (s16)(s32)sndxParseFloat(argument->text);
    Pair00f0f040 pair;
    pair.low = number;
    pair.high = number;
    return pair;
}

/* derived name: up to 8 pairs of 16-bit numbers `text` evaluates to for
 * `owner`, and how many it evaluates to (not cut to 8); none without a
 * text */
void FUN_00f0fbf0(void *owner, const char *text, Shorts00f0f040 *out, u32 *count,
                  u64 *length) /* derived name */
{
    if (text) {
        ParsedArguments00f0fe30 parsed;
        const int result = FUN_00f0fe30(owner, text, 0, &parsed, length);
        if (result >= 0) {
            for (u32 i = 0; i < parsed.count && i < 8; ++i) {
                const Pair00f0f040 pair = parsedPair(&parsed, i);
                out[i].low = (s16)pair.low;
                out[i].high = (s16)pair.high;
            }
            if (count)
                *count = parsed.count;
        }
    } else {
        if (count)
            *count = 0;
        if (length)
            *length = 0;
    }
}
