/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_sndx_arena.h"
#include "tlg_sndx_text.h"

/* derived names: a setting of a list read by FUN_00ec4540: linked at +0x0,
 * its key at +0x8, its value at +0x10 and how often it was read at +0x18 */
struct Setting00ed3380 {   /* derived name */
    Setting00ed3380 *next; /* +0x0 */
    const char *key;       /* +0x8 */
    const char *value;     /* +0x10 */
    int reads;             /* +0x18 */
};

struct Settings00ed3380 {   /* derived name */
    Setting00ed3380 *first; /* +0x0 */
};

/* derived name: the setting of the key, counted as read; null when there
 * is none */
static inline Setting00ed3380 *findSetting(Settings00ed3380 *settings,
                                           const char *key) /* derived name */
{
    if (!settings)
        return 0;
    for (Setting00ed3380 *setting = settings->first; setting; setting = setting->next) {
        if (sameString(setting->key, key)) {
            ++setting->reads;
            return setting;
        }
    }
    return 0;
}

/* derived name: whether a value is a decimal number (a sign, then digits
 * only, at least one character) */
static inline bool isDecimal(const char *value) /* derived name */
{
    if (!*value)
        return false;
    if (*value == '-' || *value == '+')
        ++value;
    while (*value && static_cast<unsigned char>(*value - '0') < 10)
        ++value;
    return !*value;
}

/* derived name: a value read as a number: blanks and tabs skipped, a sign,
 * then decimal digits or, after '$', hexadecimal ones */
static inline int readNumber(const char *value) /* derived name */
{
    while (*value == ' ' || *value == '\t')
        ++value;
    int sign = 1;
    if (*value == '-') {
        sign = -1;
        ++value;
    } else if (*value == '+') {
        ++value;
    }
    int number = 0;
    if (*value == '$') {
        for (++value; *value; ++value) {
            const char c = *value;
            number <<= 4;
            if (c >= '0' && c <= '9')
                number += c - '0';
            else if (c >= 'a' && c <= 'f')
                number += c - 'a' + 10;
            else if (c >= 'A' && c <= 'F')
                number += c - 'A' + 10;
            else
                break;
        }
    } else {
        for (; *value >= '0' && *value <= '9'; ++value)
            number = number * 10 + *value - '0';
    }
    return sign * number;
}

/* FUN_00ed2fa0 */
// NONMATCHING: 53/155, 487 bytes = base, three compiles; everything from the null test of `value`
// on is the base's (the blanks' switch, the sign, the hexadecimal and decimal loops). Residual: the
// decimal test's loop (isDecimal): the base keeps the NUL test and the digit test in two blocks
// (`mov dl, [rsi]; test dl; je; mov al, dl; inc rsi; add al, 0xd0; cmp 0xa; jb`, the exit testing
// dl before `value`); here SimplifyCFG folds them into one (`setne dl`). Lead: what keeps
// FoldBranchToCommonDest from merging the digit block (its bonus instructions; the step before the
// test in the base).
// Round 1697E (three minis with a throwaway second unit, none kept): (a) the digit test a function
// of another unit, this loop: the two tests apart and the end's test kept (`test dl, dl; sete`), but
// the loop rotated (the NUL test at its foot), 503 bytes; (b) the same with the loop as `do { c =
// *value; if (!c) break; ++value; } while (digit(c)); return !c;`: the base's loop (the load and the
// NUL test at the head, `inc rsi` and the digit test the latch), but the end's `test dl, dl; jne`
// (0xed3065) is threaded away, 455 bytes; (c) isDecimal whole in the other unit with (b)'s loop and
// the digit test in line: the same 455 bytes (the link's jump threading threads the end). So the
// base's loop is the latch-exiting form (not rotated) AND its end tests the character again without
// threading; no form found with both. The 3.3 line's compiler on this unit is far from the base
// (classifier only, e1697/log/c33_FUN_00ed2fa0.txt).
/* derived name: an int setting by key, counted as read: the default when
 * the list has none, left as it is when the value is not a decimal number */
void FUN_00ed2fa0(void *config, const char *key, int fallback, int *value) /* derived name */
{
    if (Setting00ed3380 *setting = findSetting(static_cast<Settings00ed3380 *>(config), key)) {
        if (isDecimal(setting->value) && value)
            *value = readNumber(setting->value);
    } else if (value) {
        *value = fallback;
    }
}

/* FUN_00ed3190 */
// NONMATCHING: the body of FUN_00ed2fa0, the same residual (53/155, 487 bytes)
/* derived name: the same for a u32 setting */
void FUN_00ed3190(void *config, const char *key, u32 fallback, u32 *value) /* derived name */
{
    if (Setting00ed3380 *setting = findSetting(static_cast<Settings00ed3380 *>(config), key)) {
        if (isDecimal(setting->value) && value)
            *value = readNumber(setting->value);
    } else if (value) {
        *value = fallback;
    }
}

/* derived name: the value of a key (the default when the list has none)
 * copied as a name of at most seven characters */
void FUN_00ed3380(Settings00ed3380 *settings, const char *key, const char *fallback,
                  char *name) /* derived name */
{
    if (Setting00ed3380 *setting = findSetting(settings, key))
        copyName(name, setting->value, 8);
    else
        copyName(name, fallback, 8);
}

/* derived name: a block cleared by its address's and size's alignment, as tlg_game_memory.h's
 * clearMemory does it (the base holds it in line at its user: 0xec3e35 in FUN_00ec3d00) */
void sndxClear(void *memory, u64 size) /* derived name */
{
    u64 alignment = reinterpret_cast<u64>(memory) | size;
    if ((alignment & 3) == 0) {
        u32 *words = static_cast<u32 *>(memory);
        for (u64 i = 0; i < size / 4; i++) {
            words[i] = 0;
        }
    } else if (alignment & 1) {
        u8 *bytes = static_cast<u8 *>(memory);
        for (u64 i = 0; i < size; i++) {
            bytes[i] = 0;
        }
    } else {
        u16 *halves = static_cast<u16 *>(memory);
        for (u64 i = 0; i < size / 2; i++) {
            halves[i] = 0;
        }
    }
}

/* derived name: `bytes` of the arena, zeroed: null while it only measures */
void *sndxArenaTake(SndxArena *arena, u64 bytes) /* derived name */
{
    void *block = 0;
    if (arena) {
        const u64 size = (arena->size + 7) & ~static_cast<u64>(7);
        if (arena->cursor) {
            const u64 at = (arena->cursor + 7) & ~static_cast<u64>(7);
            arena->cursor = at + bytes;
            block = reinterpret_cast<void *>(at);
            if (bytes)
                memset(block, 0, bytes);
        }
        arena->size = size + bytes;
        if (arena->alignment < 8)
            arena->alignment = 8;
    }
    return block;
}

/* derived name: a block of the arena at `align`, its bytes left as they are (the base holds it in
 * line at its users: 0xec3ee4 and 0xec40e8 in FUN_00ec3d00) */
void *takeBytes(SndxArena *arena, u64 bytes, u64 align) /* derived name */
{
    void *block = 0;
    if (arena) {
        const u64 size = (arena->size + align - 1) & ~(align - 1);
        if (arena->cursor) {
            const u64 at = (arena->cursor + align - 1) & ~(align - 1);
            arena->cursor = at + bytes;
            block = reinterpret_cast<void *>(at);
        }
        arena->size = size + bytes;
        if (arena->alignment < align)
            arena->alignment = align;
    }
    return block;
}
