/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_instance.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_variable.h"
#include "tlg_types.h"

/* derived names: functions of the runtime's variables (sndx_variable.c,
 * named by the file's report FUN_00f0b0a0): a variable is an item of group 0
 * (a resource's own) or 1 (a global one) of a resource's object. */
extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it (leaf_00eeac70.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c47ec[]; /* the source file's path (sndx_variable.c) */
extern const char
    D_15c46fd[]; /* "The variable (ID=%d) is not defined in the resource (handle=%d)\n" */
extern const char D_15c473e[]; /* "Unknown global variable name (%s)\n" */
extern const char D_15c4761[]; /* "Unknown global variable ID (%d)\n" */
extern const char D_15c4824[]; /* "Empty variable value (%d)\n" */
extern const char D_15c483f[]; /* "Unknown variable constant name (%s)\n" */
extern const char D_15c4864[]; /* "Invalid variable value (%s)\n" */
extern const char D_15251ec[]; /* "" */

void FUN_00ef9960(u32 channel, u32 mask, int code, const char *file, int line, const char *format,
                  va_list args); /* derived name */

/* derived name: the error report of the file (the shape of
 * leaf_00eeac70.cpp's FUN_00eeadf0); its second parameter is not read (the
 * callers leave rsi unset) */
int FUN_00f0b0a0(int code, int, int line, const char *format, ...) /* derived name */
{
    if ((D_179efa0 & 1) || D_5a8e0b0 != 0) {
        va_list args;
        va_start(args, format);
        FUN_00ef9960(0, 1, code, D_15c47ec, line, format, args);
        va_end(args);
    }
    return code;
}

int FUN_00efb0a0(Object00efb0a0 *object); /* derived name */
int FUN_00efac60(u32 group, u32 key, const char *name, Object00efb0a0 **object,
                 Item00efac60 **item); /* derived name */
int FUN_00f0ab60(Scope00f0ab60 *scope, u32 handle, Item00efac60 *item, const char *text,
                 float value); /* derived name */
void FUN_00f0b180(Scope00f0ab60 *scope, u32 handle, Item00efac60 *item,
                  float *value); /* derived name */

static const u32 kNoHandle = 0xffffffff; /* derived name */

/* derived name: a variable of a resource written in a scope: the
 * resource's own item of the id, or else the first resource's that has it
 * (line 543 reports that none has); -7 without a resource */
// NONMATCHING: 146/150, same size: one place, the value's reload before the
// first FUN_00f0ab60 call (`vmovss xmm0, [rbp - 0x4c]`) is the last of the
// call's four argument moves in the base and the first in the build (a spill
// reload's place; not chased). FUN_00f0a510, the same body with no float, is equal.
int FUN_00f0a310(Scope00f0ab60 *scope, Object00efb0a0 *object, u32 id, const char *text,
                 float value) /* derived name */
{
    int result = -7;
    if (object) {
        FUN_00efb0a0(object);
        Object00efb0a0 *held;
        Item00efac60 *item = itemByKey(object, 0, id);
        if (item) {
            result = FUN_00f0ab60(scope, object->handle->id, item, text, value);
        } else if (FUN_00efac60(0, id, 0, &held, &item) >= 0) {
            result = FUN_00f0ab60(scope, held ? held->handle->id : kNoHandle, item, text, value);
            sndxObjectReadUnlock(held);
            sndxObjectRelease(held);
        } else {
            result = FUN_00f0b0a0(-11, 0, 543, D_15c46fd, id, object->handle->id);
        }
        sndxObjectReadUnlock(object);
    }
    return result;
}

/* derived name: a variable of a resource read in a scope (0 through `value`
 * first), found as FUN_00f0a310 finds it (line 581) */
void FUN_00f0a510(Scope00f0ab60 *scope, Object00efb0a0 *object, u32 id,
                  float *value) /* derived name */
{
    if (value)
        *value = 0.0f;
    if (object) {
        FUN_00efb0a0(object);
        Object00efb0a0 *held;
        Item00efac60 *item = itemByKey(object, 0, id);
        if (item) {
            FUN_00f0b180(scope, object->handle->id, item, value);
        } else if (FUN_00efac60(0, id, 0, &held, &item) >= 0) {
            FUN_00f0b180(scope, held ? held->handle->id : kNoHandle, item, value);
            sndxObjectReadUnlock(held);
            sndxObjectRelease(held);
        } else {
            FUN_00f0b0a0(-11, 0, 581, D_15c46fd, id, object->handle->id);
        }
        sndxObjectReadUnlock(object);
    }
}

/* derived name: a global variable written, by its name or else its id, in
 * no scope: the first resource's that has it in group 1, then in group 0
 * (lines 704 and 706 report that none has) */
int FUN_00f0a6f0(u32 id, const char *name, const char *text, float value) /* derived name */
{
    Object00efb0a0 *held;
    Item00efac60 *item;
    int result;
    if (FUN_00efac60(1, id, name, &held, &item) >= 0 ||
        FUN_00efac60(0, id, name, &held, &item) >= 0) {
        result = FUN_00f0ab60(0, kNoHandle, item, text, value);
        sndxObjectReadUnlock(held);
        sndxObjectRelease(held);
    } else if (name) {
        result = FUN_00f0b0a0(-11, 0, 704, D_15c473e, name);
    } else {
        result = FUN_00f0b0a0(-11, 0, 706, D_15c4761, id);
    }
    return result;
}

/* derived name: a global variable read by its id in no scope (0 through
 * `value` first), found as FUN_00f0a6f0 finds it (line 735) */
void FUN_00f0a840(u32 id, float *value) /* derived name */
{
    if (value)
        *value = 0.0f;
    Object00efb0a0 *held;
    Item00efac60 *item;
    if (FUN_00efac60(1, id, 0, &held, &item) < 0 && FUN_00efac60(0, id, 0, &held, &item) < 0) {
        FUN_00f0b0a0(-11, 0, 735, D_15c4761, id);
        return;
    }
    FUN_00f0b180(0, kNoHandle, item, value);
    sndxObjectReadUnlock(held);
    sndxObjectRelease(held);
}

/* derived name: a scope's values held by a writer: the readers' count
 * exchanged from 0 to -1, backing off while it is not 0 (the count of
 * tries volatile as sndxReadLock's) */
static inline void writeLock(s32 *readers) /* derived name */
{
    /* volatile: the count of tries (tlg_sndx_lock.h) */
    volatile u32 tries = 0;
    for (;;) {
        if (*readers != 0) {
            sndxBackOff(tries);
            ++tries;
        } else if (sndxCompareAndSwap(readers, 0, -1) == 0) {
            break;
        }
    }
}

/* derived name: the writer's hold given back */
static inline void writeUnlock(s32 *readers) /* derived name */
{
    while (sndxCompareAndSwap(readers, -1, 0) != -1) {}
}

/* derived name: whether a character is a decimal digit */
static inline bool isDigit(char c) /* derived name */
{
    return c >= '0' && c <= '9';
}

/* derived name: whether a text is a number: a sign, digits and a fraction */
static inline bool isNumber(const char *text) /* derived name */
{
    if (!*text)
        return false;
    if (*text == '-' || *text == '+')
        ++text;
    while (*text) {
        if (*text == '.') {
            for (++text; *text; ++text) {
                if (!isDigit(*text))
                    return false;
            }
            return true;
        }
        if (!isDigit(*text))
            return false;
        ++text;
    }
    return true;
}

/* derived name: the number the text starts with (blanks skipped, a sign,
 * digits and a fraction; leaf_00ec3630.cpp's) */
static inline f32 parseNumber(const char *text) /* derived name */
{
    int c;
    do
        c = *text++;
    while (c == ' ' || c == '\t');
    f32 sign = 1.0f;
    if (c != '+') {
        if (c == '-')
            sign = -1.0f;
        else
            --text;
    }
    f32 value = 0.0f;
    for (; isDigit(*text); ++text)
        value = value * 10.0f + (*text - '0');
    if (*text == '.') {
        ++text;
        f32 scale = 0.1f;
        for (; isDigit(*text); ++text) {
            value += scale * (*text - '0');
            scale *= 0.1f;
        }
    }
    return sign * value;
}

/* derived name: whether two strings are the same (leaf_00ed3380.cpp's) */
static inline bool sameString(const char *a, const char *b) /* derived name */
{
    while (*a && *a == *b && *b) {
        ++a;
        ++b;
    }
    return *a == *b;
}

/* derived name: a variable written in a scope (in the block's own without
 * one): its value in the scope taken from the block's free ones when it has
 * none yet (-4 when none is free, line 215); the value given, or the
 * number the text is, kept between the item's least and greatest, or the
 * item's value the text names (-7 for an item with none, line 252; -11 for
 * a name it does not have, line 248) */
// NONMATCHING: 107/381 in its mini, 329 of 376 by an aligned diff (round 2086S, 3 compiles), 1367
// bytes for 1335; the locks, the lookup, the fill, the clamps, the number's test and parse and the
// named values are the base's blocks in order. Left: (1) the frame: the base spills `value` at -0x54
// and the scope at -0x50 with -0x38 unused (here -0x4c and -0x58); (2) the free list's tail: the base
// gives the block's spin lock back once and then tests the variable (`test rcx, rcx; je` at
// 0xf0ad3b); here the unlock is copied into the no-free-variable path (0x270 of the build); (3) the
// fraction's digit test in the number's check (`cmp esi, 9; jbe` at 0xf0ae33, here `cmp esi, 0xa;
// jb`: the branch's sense, the base's `c - '0' > 9` unnegated) and the named values' walk from the
// list's +8 (the base adds 8 once, `add r10, 8`); (4) the clamp's loads (the base reads the least and
// the greatest before `value`'s reload).
int FUN_00f0ab60(Scope00f0ab60 *scope, u32 handle, Item00efac60 *item, const char *text,
                 float value) /* derived name */
{
    u32 key = item->key;
    if (scope)
        key = (handle << 16) | (key & 0xffff);
    else
        scope = &D_5aa21e0->scope;
    writeLock(&scope->readers);
    Variable05aa21e0 *variable = scope->variables;
    while (variable && variable->key != key)
        variable = variable->next;
    if (!variable) {
        sndxSpinLock(&D_5aa21e0->lock);
        variable = D_5aa21e0->free;
        if (variable) {
            ++D_5aa21e0->used;
            D_5aa21e0->free = variable->next;
            variable->next = 0;
        }
        sndxSpinUnlock(&D_5aa21e0->lock);
        if (!variable) {
            writeUnlock(&scope->readers);
            return FUN_00f0b0a0(-4, 0, 215, D_15c4824, key);
        }
        variable->handle = handle;
        variable->key = key;
        variable->flags = item->flags;
        variable->value = 0.0f;
        variable->next = scope->variables;
        scope->variables = variable;
    }
    if (!text) {
        variable->value = clampValue(value, item->unknown18, item->unknown1c);
    } else if (isNumber(text)) {
        variable->value = clampValue(parseNumber(text), item->unknown18, item->unknown1c);
    } else {
        ItemValues00efac60 *values =
            item->valuesOffset
                ? reinterpret_cast<ItemValues00efac60 *>(item->valuesOffset +
                                                         reinterpret_cast<s64>(&item->valuesOffset))
                : 0;
        if (!values) {
            writeUnlock(&scope->readers);
            return FUN_00f0b0a0(-7, 0, 252, D_15c4864, text);
        }
        u32 i;
        for (i = 0; i < values->count; ++i) {
            ItemValue00efac60 *named = &values->values[i];
            const char *name =
                named->nameOffset
                    ? reinterpret_cast<const char *>(named->nameOffset +
                                                     reinterpret_cast<s64>(&named->nameOffset))
                    : D_15251ec;
            if (sameString(name, text)) {
                variable->value = named->value;
                break;
            }
        }
        if (i >= values->count) {
            writeUnlock(&scope->readers);
            return FUN_00f0b0a0(-11, 0, 248, D_15c483f, text);
        }
    }
    writeUnlock(&scope->readers);
    return 0;
}

/* derived names: the variables from 0x8000 to 0x8100 are the runtime's
 * own: 0x8000 to 0x8009 read the scope's values, 0x8100 counts the
 * instances playing what the scope's instance plays (FUN_00ed8280's filter
 * 0x10) */
static const u32 kFirstOwnVariable = 0x8000; /* derived name */
static const u32 kLastOwnVariable = 0x8100;  /* derived name */
static const u32 kScopeValues = 10;          /* derived name */
static const u32 kInstancesPlaying = 0x8100; /* derived name */

/* derived name: the value of a variable written in the scope, else the
 * scope's own of the variables from 0x8000; false when it has neither */
static inline bool scopeValue(Scope00f0ab60 *scope, u32 key, Item00efac60 *item,
                              float *value) /* derived name */
{
    sndxReadLock(&scope->readers);
    Variable05aa21e0 *variable = scope->variables;
    while (variable && variable->key != key)
        variable = variable->next;
    if (variable) {
        *value = variable->value;
        sndxReadUnlock(&scope->readers);
        return true;
    }
    sndxReadUnlock(&scope->readers);
    const u32 id = item->key;
    if (id < kFirstOwnVariable || id > kLastOwnVariable)
        return false;
    const u32 own = id - kFirstOwnVariable;
    if (own < kScopeValues) {
        *value = scope->hasValues ? scope->values[own] : 0.0f;
        return true;
    }
    if (id == kInstancesPlaying) {
        float count = 0.0f;
        SndxInstance05a8e008 *instance;
        if (FUN_00ed88e0(scope->handle, true, 0, &instance) >= 0) {
            Filter00ed8280 filter;
            filter.flags = 0x10;
            filter.unknown4 = instance->unknown34;
            filter.unknown14 = instance->unknownF3;
            filter.unknown18 = instance->unknown100;
            const int playing = FUN_00ed8280(0, 0, &filter, true);
            sndxInstanceRelease(instance);
            count = playing;
        }
        *value = count;
        return true;
    }
    return false;
}

/* derived name: a variable's value read in a scope (in none without one):
 * the scope's, else the one written in no scope, else the block's
 * function's answer (its named values on the stack), else the item's own;
 * through `value` when it is not 0 */
// NONMATCHING: 247/318 in its mini (round 2088S), 1097 bytes for 1102; the frame and every block
// and test are the base's (the frame since the filter's padding is no array). Left: the names'
// loop (0xf0b525..0xf0b577): the base loads the count twice, once for the alloca and once more
// before the loop (`mov r11d, [rdx + 4]`), and counts an index up to it (`cmp rcx, r11`); here the
// count is loaded once and the loop counts down (`dec rdx; jne`); the registers of the query's
// stores before it follow. The count leaves the loop only when the values' pointer is a GEP over
// the item (BasicAA: the item, an argument, against the alloca); the second load means the alloca
// clobbered it in GVN's MemDep (MemoryDependenceAnalysis: an alloca that may alias the read).
void FUN_00f0b180(Scope00f0ab60 *scope, u32 handle, Item00efac60 *item,
                  float *value) /* derived name */
{
    float found = item->unknown14;
    /* the item's key in a scope: the resource's handle above it */
    const u32 scoped = (handle << 16) | (item->key & 0xffff);
    if (!scope || !scopeValue(scope, scoped, item, &found)) {
        const u32 key = item->key;
        Scope00f0ab60 *global = &D_5aa21e0->scope;
        sndxReadLock(&global->readers);
        Variable05aa21e0 *variable = D_5aa21e0->scope.variables;
        while (variable && variable->key != key)
            variable = variable->next;
        if (variable) {
            found = variable->value;
            sndxReadUnlock(&global->readers);
        } else {
            sndxReadUnlock(&global->readers);
            const VariableFunction05aa21e0 function = D_5aa21e0->function;
            if (function) {
                Query05aa21e0 query;
                query.handle = handle;
                query.scope = global->handle;
                query.key = item->key;
                query.name = item->nameOffset
                                 ? reinterpret_cast<const char *>(
                                       item->nameOffset + reinterpret_cast<s64>(&item->nameOffset))
                                 : 0;
                ItemValues00efac60 *values =
                    item->valuesOffset
                        ? reinterpret_cast<ItemValues00efac60 *>(
                              reinterpret_cast<char *>(&item->valuesOffset) + item->valuesOffset)
                        : 0;
                if (values) {
                    NamedValue05aa21e0 *names = static_cast<NamedValue05aa21e0 *>(
                        alloca(values->count * sizeof(NamedValue05aa21e0)));
                    for (u32 i = 0; i < values->count; ++i) {
                        ItemValue00efac60 *named = &values->values[i];
                        names[i].name =
                            named->nameOffset
                                ? reinterpret_cast<const char *>(
                                      named->nameOffset + reinterpret_cast<s64>(&named->nameOffset))
                                : 0;
                        names[i].value = named->value;
                    }
                    query.names = names;
                } else {
                    query.names = 0;
                }
                query.unknown20 = 0;
                function(D_5aa21e0->context, &query, &found);
            }
        }
    }
    if (value)
        *value = found;
}
