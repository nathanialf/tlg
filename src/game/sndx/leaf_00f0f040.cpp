/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: one argument of a parsed command, 40 bytes: its kind at
 * +0x4 (2 and 3 are text, read as a number where one is wanted), its value
 * at +0x8 (a number, or a pair of them when the kind is 1) and its text at
 * +0x10 */
struct Pair00f0f040 { /* derived name */
    f32 low;
    f32 high;
};

/* derived name: two 16-bit numbers, passed and stored as one word */
struct Shorts00f0f040 { /* derived name */
    s16 low;
    s16 high;
};

struct Argument00f0f040 { /* derived name */
    u32 unknown0;
    u32 kind; /* +0x4 */

    union {
        f32 number;
        Pair00f0f040 pair;
    }; /* +0x8 */

    const char *text; /* +0x10 */
    char buffer[16];  /* +0x18: its text when it is a number asked for as one */

    bool isText() const
    {
        return kind == 2 || kind == 3;
    }
};

/* derived names: a list of arguments, the last one first */
struct ArgumentList00f0f040 { /* derived name */
    u32 count;
    Argument00f0f040 *arguments; /* +0x8 */
};

/* derived name: whether a character is a decimal digit */
static inline bool isDigit(char c) /* derived name */
{
    return c >= '0' && c <= '9';
}

/* derived name: the number a text starts with: blanks, a sign, digits and a
 * fraction */
static inline f32 parseNumber(const char *text) /* derived name */
{
    f32 sign = 1.0f;
    while (*text == ' ' || *text == '\t')
        ++text;
    if (*text == '+') {
        ++text;
    } else if (*text == '-') {
        sign = -1.0f;
        ++text;
    }
    f32 value = 0.0f;
    for (;;) {
        if (!isDigit(*text)) {
            if (*text == '.') {
                ++text;
                f32 scale = 0.1f;
                while (isDigit(*text)) {
                    value += scale * (*text - '0');
                    scale *= 0.1f;
                    ++text;
                }
            }
            break;
        }
        value = value * 10.0f + (*text - '0');
        ++text;
    }
    return sign * value;
}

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
                 void **unknown4);

/* derived name: an argument as a number, a text read as one */
static inline f32 argumentNumber(const Argument00f0f040 *argument) /* derived name */
{
    return argument->isText() ? parseNumber(argument->text) : argument->number;
}

/* derived name: the number `text` evaluates to for `owner`, `fallback` when
 * it gives none; without a text the fallback, and nothing through
 * `unknown3` */
void FUN_00f0f1a0(void *owner, const char *text, f32 *out, void **unknown3,
                  f32 fallback) /* derived name */
{
    if (text) {
        ParsedArguments00f0fe30 parsed;
        const int result = FUN_00f0fe30(owner, text, 0, &parsed, unknown3);
        if (out && result >= 0) {
            f32 value = fallback;
            if (parsed.count != 0)
                value = argumentNumber(parsed.top());
            *out = value;
        }
    } else {
        if (unknown3)
            *unknown3 = 0;
        if (out)
            *out = fallback;
    }
}

/* derived name: FUN_00f0f1a0 for a signed whole number */
void FUN_00f0f370(void *owner, const char *text, s32 fallback, s32 *out,
                  void **unknown4) /* derived name */
{
    if (text) {
        ParsedArguments00f0fe30 parsed;
        const int result = FUN_00f0fe30(owner, text, 0, &parsed, unknown4);
        if (out && result >= 0) {
            s32 value = fallback;
            if (parsed.count != 0)
                value = (s32)argumentNumber(parsed.top());
            *out = value;
        }
    } else {
        if (unknown4)
            *unknown4 = 0;
        if (out)
            *out = fallback;
    }
}

/* derived name: FUN_00f0f1a0 for an unsigned whole number */
void FUN_00f0f530(void *owner, const char *text, u32 fallback, u32 *out,
                  void **unknown4) /* derived name */
{
    if (text) {
        ParsedArguments00f0fe30 parsed;
        const int result = FUN_00f0fe30(owner, text, 0, &parsed, unknown4);
        if (out && result >= 0) {
            u32 value = fallback;
            if (parsed.count != 0)
                value = (u32)argumentNumber(parsed.top());
            *out = value;
        }
    } else {
        if (unknown4)
            *unknown4 = 0;
        if (out)
            *out = fallback;
    }
}

/* derived name: FUN_00f0f1a0 for a flag: whether the number is not zero */
void FUN_00f0f700(void *owner, const char *text, bool fallback, bool *out,
                  void **unknown4) /* derived name */
{
    if (text) {
        ParsedArguments00f0fe30 parsed;
        const int result = FUN_00f0fe30(owner, text, 0, &parsed, unknown4);
        if (out && result >= 0) {
            bool value = fallback;
            if (parsed.count != 0)
                value = argumentNumber(parsed.top()) != 0.0f;
            *out = value;
        }
    } else {
        if (unknown4)
            *unknown4 = 0;
        if (out)
            *out = fallback;
    }
}

/* derived name: the unsigned whole number `text` evaluates to for `owner`
 * (FUN_00f0fe30 with 1), 0 when it gives none or there is no text */
void FUN_00f0f8d0(void *owner, const char *text, u32 *out, void **unknown3) /* derived name */
{
    if (text) {
        ParsedArguments00f0fe30 parsed;
        const int result = FUN_00f0fe30(owner, text, 1, &parsed, unknown3);
        if (out && result >= 0) {
            u32 value = 0;
            if (parsed.count != 0)
                value = (u32)argumentNumber(parsed.top());
            *out = value;
        }
    } else {
        if (unknown3)
            *unknown3 = 0;
        if (out)
            *out = 0;
    }
}

/* derived name: the runtime's snprintf (leaf_00ed2c10.cpp) */
void FUN_00ed2c10(char *buffer, size_t size, const char *format, ...);

/* derived name: an argument as a text: its own, or its number (or pair of
 * numbers) printed into its buffer */
static inline const char *argumentText(Argument00f0f040 *argument) /* derived name */
{
    switch (argument->kind) {
    case 2:
    case 3:
        return argument->text;
    case 1:
        FUN_00ed2c10(argument->buffer, sizeof(argument->buffer), "%d~%d", (u32)argument->pair.low,
                     (u32)argument->pair.high);
        return argument->buffer;
    default:
        FUN_00ed2c10(argument->buffer, sizeof(argument->buffer), "%d", (u32)argument->number);
        return argument->buffer;
    }
}

/* derived name: a text copied into 16 bytes, cut to 15 characters */
static inline void copyText(char *to, const char *from) /* derived name */
{
    to[15] = 0;
    u64 length = 0;
    while (*from && length != 15) {
        *to++ = *from++;
        ++length;
    }
    if (length != 15)
        *to = 0;
}

/* derived name: FUN_00f0f1a0 for a text of up to 15 characters, empty when
 * the evaluation gives none or there is no text */
void FUN_00f0fa90(void *owner, const char *text, char *out, void **unknown3) /* derived name */
{
    if (text) {
        ParsedArguments00f0fe30 parsed;
        const int result = FUN_00f0fe30(owner, text, 0, &parsed, unknown3);
        if (out && result >= 0) {
            const char *value = "";
            if (parsed.count != 0)
                value = argumentText(parsed.top());
            copyText(out, value);
        }
    } else {
        if (unknown3)
            *unknown3 = 0;
        if (out)
            copyText(out, "");
    }
}

/* derived name: the argument pushed at `index` (0 the first) as a pair of
 * numbers, zeros when the stack holds no such argument */
static inline Pair00f0f040 parsedPair(ParsedArguments00f0fe30 *parsed, u32 index) /* derived name */
{
    const u32 depth = parsed->count - 1 - index;
    if (depth >= parsed->count) {
        Pair00f0f040 zero = {0.0f, 0.0f};
        return zero;
    }
    return argumentPair(parsed->at(depth));
}

/* derived name: up to 8 pairs of 16-bit numbers `text` evaluates to for
 * `owner`, and how many it evaluates to (not cut to 8); none without a
 * text */
// NONMATCHING: the loop, its two exits, the overflow form of the depth test and the count
// stored after it (0 from before the call when the stack is empty) are the base's; the
// index starts from its own `xor edi, edi` after the four constants, where the base's is
// rbx, the zero made before the call (one `xor ebx, ebx` for the index and the stored
// count), so the registers differ from there (rdi/r8 against rbx/rsi). Measured: the
// count's zero extension sits in the loop's preheader in the IR, CodeGenPrepare keeps
// that block, and the index's zero is not merged with the call argument's (MachineCSE
// merges a cheap instruction only into an immediate successor). A 64-bit bound read
// before the loop puts the extension in the guard's block but loses the stored count's
// zero (and swaps the two exits).
void FUN_00f0fbf0(void *owner, const char *text, Shorts00f0f040 *out, u32 *count,
                  void **unknown4) /* derived name */
{
    if (text) {
        ParsedArguments00f0fe30 parsed;
        const int result = FUN_00f0fe30(owner, text, 0, &parsed, unknown4);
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
        if (unknown4)
            *unknown4 = 0;
    }
}
