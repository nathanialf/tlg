/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_libc.h"
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_arena.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_player.h"
#include "tlg_sndx_bussfx05a8df90.h"
#include "tlg_sndx_text.h"
#include "tlg_sndx_xfade.h"

/* derived names: the 32-byte record the pointer at 0x5aa21e8 holds; its
 * fields are not traced */
struct Record05aa21e8 { /* derived name */
    u8 unknown0[0x20];
};

/* derived names: what the record is to FUN_00f0d330: its free steps
 * (tlg_sndx_player.h), their count in use and its lock word */
struct Steps05aa21e8 {   /* derived name */
    Step00f0d330 *free;  /* +0x0 */
    Step00f0d330 *steps; /* +0x8: all of them (FUN_00f0cf70) */
    u32 capacity;        /* +0x10 */
    /* +0x14. volatile: written under the lock and read without it by the game's statistics
     * (0xebce2b); behind its write the base reads other fields again (0xf0d417, 0xf0d41a) */
    volatile s32 used;
    s32 lock; /* +0x18 */
    u8 unknown1c[0x4];
};

extern Record05aa21e8 *D_5aa21e8;

extern const char D_15c48fd[]; /* "maxXfaderShortcuts" */

static const u32 kMaxXfaderShortcuts = 0xffff; /* derived name */

/* derived names: an entry of the setup table at 0x57ada08: the record at
 * 0x5aa21e8 and its steps from the arena, their count from the
 * configuration (256 by default, at least 1, at most 65535), every step put
 * on the free list, none used, the lock free; returns 0 */
// NONMATCHING: registers only, 98 of 109 in place, 378 bytes as the base. From 0xf0d086 to 0xf0d0af
// the base has the list's head in rcx, the last step in rdx, the walk in rsi and the count in rdi;
// here they are rdi, rcx, rdx and rsi.
int FUN_00f0cf70(SndxArena *arena, void *config) /* derived name */
{
    u32 count;
    FUN_00ed3190(config, D_15c48fd, 256, &count);
    count = count != 0 ? (count <= kMaxXfaderShortcuts ? count : kMaxXfaderShortcuts) : 1;
    Steps05aa21e8 *record =
        static_cast<Steps05aa21e8 *>(sndxArenaTake(arena, sizeof(Steps05aa21e8)));
    Step00f0d330 *steps =
        static_cast<Step00f0d330 *>(sndxArenaTake(arena, count * sizeof(Step00f0d330)));
    if (record) {
        if (count != 0) {
            Step00f0d330 *free = record->free;
            for (u32 i = 0; i < count; ++i) {
                steps[i].next = free;
                free = &steps[i];
            }
            record->free = free;
        }
        record->steps = steps;
        record->capacity = count;
        record->lock = 0;
        D_5aa21e8 = reinterpret_cast<Record05aa21e8 *>(record);
    }
    return 0;
}

/* derived name: the record released when there is one: zeroed and the
 * pointer cleared; returns 0 */
int FUN_00f0d0f0() /* derived name */
{
    if (D_5aa21e8 != 0) {
        sndxClear(D_5aa21e8, sizeof(Record05aa21e8));
        D_5aa21e8 = 0;
    }
    return 0;
}

/* derived name: the record as FUN_00f0d330 uses it */
static inline Steps05aa21e8 *xfaderSteps() /* derived name */
{
    return reinterpret_cast<Steps05aa21e8 *>(D_5aa21e8);
}

/* derived name: a crossfader let go of its object: its steps given back to
 * the record under the record's lock, the crossfader idle, the place in the
 * object's users given back */
void FUN_00f0d330(Xfader00f0d330 *xfader) /* derived name */
{
    Object00efb0a0 *object = xfader->object;
    if (!object)
        return;
    if (xfader->steps) {
        sndxSpinLock(&xfaderSteps()->lock);
        while (Step00f0d330 *step = xfader->steps) {
            xfader->steps = step->next;
            Steps05aa21e8 *steps = xfaderSteps();
            step->next = steps->free;
            steps->free = step;
            --steps->used;
        }
        sndxSpinUnlock(&xfaderSteps()->lock);
    }
    xfader->object = 0;
    xfader->xfade = 0;
    xfader->position = 0xffff;
    xfader->remaining = 0;
    sndxReadUnlock(&object->users);
}

extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it (leaf_00eeac70.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c495f[]; /* the source file's path (sndx_xfader.c) */
extern const char D_15c4910[]; /* "Unknown xfade name (%s)\n" */
extern const char D_15c4929[]; /* "Unknown xfade ID (%d)\n" */

void FUN_00ef9960(u32 channel, u32 mask, int code, const char *file, int line, const char *format,
                  va_list args); /* derived name */

/* derived name: the error report of the file (the shape of
 * leaf_00eeac70.cpp's FUN_00eeadf0); its second parameter is not read (the
 * callers leave rsi unset) */
int FUN_00f0dcc0(int code, int, int line, const char *format, ...) /* derived name */
{
    if ((D_179efa0 & 1) || D_5a8e0b0 != 0) {
        va_list args;
        va_start(args, format);
        FUN_00ef9960(0, 1, code, D_15c495f, line, format, args);
        va_end(args);
    }
    return code;
}

int FUN_00efab60(u32 id, Object00efb0a0 **object);                      /* derived name */
int FUN_00efb0a0(Object00efb0a0 *object);                               /* derived name */
int FUN_00eff460(void *names, int count, const char *name, u32 *index); /* derived name */

/* derived name: the crossfade a slot of an object's group places */
static inline Xfade00f0d120 *xfadeAt(s32 *slot) /* derived name */
{
    return *slot ? reinterpret_cast<Xfade00f0d120 *>(*slot + reinterpret_cast<s64>(slot)) : 0;
}

/* derived name: the crossfade of the object's group with the name */
static inline Xfade00f0d120 *xfadeByName(Object00efb0a0 *object, u32 group,
                                         const char *name) /* derived name */
{
    u32 index;
    if (FUN_00eff460(object->xfadeNames[group], object->xfadeNameCount[group], name, &index) < 0)
        return 0;
    return xfadeAt(&object->xfades[group][index]);
}

/* derived name: the crossfade of the object's group with the key (itemByKey
 * over the places) */
static inline Xfade00f0d120 *xfadeByKey(Object00efb0a0 *object, u32 group,
                                        u32 key) /* derived name */
{
    int high = object->xfadeCount[group] - 1;
    int low = 0;
    while (low <= high) {
        const int middle = (low + high) >> 1;
        Xfade00f0d120 *xfade = xfadeAt(&object->xfades[group][middle]);
        if (xfade->key > key)
            high = middle - 1;
        else if (xfade->key < key)
            low = middle + 1;
        else
            return xfade;
    }
    return 0;
}

/* derived name: a crossfader set on the crossfade of `name` (of `key` with
 * no name) in a group of the resource of `id`, a place in the object's users
 * kept; -7 with no crossfader, -11 reported at lines 155 and 156 when the
 * resource has no such crossfade */
// NONMATCHING: 508 bytes for 524, the blocks and their order equal, one class from instruction
// 9: the base keeps the name in the frame from the entry (`mov [rbp-0x48], r8`, back in r11 and
// in rbx across FUN_00eff460) and the crossfader in r12 until FUN_00efab60 returns (then
// [rbp-0x50]); the build keeps the name in r15 and the crossfader in the frame. One compile
int FUN_00f0d120(Xfader00f0d330 *xfader, u32 id, u32 group, u32 key,
                 const char *name) /* derived name */
{
    if (!xfader)
        return -7;
    FUN_00f0d330(xfader);
    Object00efb0a0 *object;
    const int result = FUN_00efab60(id, &object);
    if (result < 0)
        return result;
    FUN_00efb0a0(object);
    Xfade00f0d120 *found = name ? xfadeByName(object, group, name) : xfadeByKey(object, group, key);
    sndxObjectReadUnlock(object);
    if (found) {
        xfader->object = object;
        xfader->xfade = reinterpret_cast<s64>(found) - reinterpret_cast<s64>(object->base);
        xfader->position = 0xffff;
        xfader->remaining = 0;
        return 0;
    }
    sndxObjectRelease(object);
    if (name)
        return FUN_00f0dcc0(-11, 0, 155, D_15c4910, name);
    return FUN_00f0dcc0(-11, 0, 156, D_15c4929, key);
}

struct Scope00f0ab60; /* derived name: whose values a variable is read in (sndx_variable.c) */

void FUN_00f0a510(Scope00f0ab60 *scope, Object00efb0a0 *object, u32 id,
                  float *value);         /* derived name */
void FUN_00f0a840(u32 id, float *value); /* derived name */

/* derived name: a value of a crossfade: its own, a variable's of the
 * crossfader's resource in the scope (0 with no scope) or a global variable's */
static inline void xfadeValue(Xfader00f0d330 *xfader, Scope00f0ab60 *scope, u32 isVariable,
                              u32 isGlobal, const XfadeValue00f0d490 &source,
                              float *value) /* derived name */
{
    if (!isVariable) {
        *value = source.value;
    } else if (!isGlobal) {
        if (scope)
            FUN_00f0a510(scope, xfader->object, source.variable, value);
        else
            *value = 0.0f;
    } else {
        FUN_00f0a840(source.variable, value);
    }
}

/* derived name: a crossfader moved toward its crossfade's position for
 * `seconds` of time: the position in the range scaled to 32768, the move
 * limited by the crossfade's time; 1 while it moves (and once it is let go
 * because its resource is being unregistered), 0 at rest, -7 with no
 * crossfader, -1 with no crossfade */
// NONMATCHING: 879 bytes for 863, five compiles (131 of 244); the move's conversion is the
// base's since round 922D (`vminss; vcvttss2si; cmova` with the conversion written first and
// `if (step < 1.0f) move = 1` after it). Left: (1) the base reloads `seconds` once before the
// position's compare (`vmovss xmm2, [rbp-0x40]` at 0xf0d63b), the build in each branch; (2)
// the registers of the move's block (the base divides into xmm0 by the time already in xmm0
// and keeps the distance in ecx, comparing again, `cmp eax, esi`, for the move's sign)
int FUN_00f0d490(Xfader00f0d330 *xfader, Scope00f0ab60 *scope, float seconds) /* derived name */
{
    if (!xfader)
        return -7;
    Object00efb0a0 *object = xfader->object;
    if (!object)
        return 0;
    if (entryUnregistering(object->handle) || entryUnregistering(object->unknown0)) {
        FUN_00f0d330(xfader);
        return 1;
    }
    FUN_00efb0a0(object);
    int result = -1;
    float position;
    float low;
    float high;
    Xfade00f0d120 *xfade = xfaderXfade(xfader);
    if (xfade) {
        xfadeValue(xfader, scope, xfade->flags & kXfadePositionVariable,
                   xfade->flags & kXfadePositionGlobal, xfade->position, &position);
        xfadeValue(xfader, scope, xfade->flags & kXfadeRangeVariable,
                   xfade->flags & kXfadeRangeGlobal, xfade->low, &low);
        xfadeValue(xfader, scope, xfade->flags & kXfadeRangeVariable,
                   xfade->flags & kXfadeRangeGlobal, xfade->high, &high);
        u32 target = 0;
        if (low < high) {
            const float clamped = position < low ? low : (high < position ? high : position);
            target = static_cast<u32>((clamped - low) * 32768.0f / (high - low));
        }
        result = 1;
        if (target == xfader->position) {
            if (!(xfade->flags & kXfadeSmooth) || xfader->remaining == 0) {
                xfader->remaining = 0;
                result = 0;
            } else {
                const u32 remaining = xfader->remaining;
                const u32 step = static_cast<u32>(seconds * 32768.0f * 1000.0f /
                                                  static_cast<float>(xfade->timeDown));
                xfader->remaining =
                    remaining - (step == 0 ? 1 : (remaining < step ? remaining : step));
            }
        } else {
            if (xfader->position == 0xffff)
                xfader->position = target;
            const u32 flags = xfade->flags;
            u32 time;
            if ((flags & kXfadeTimeUp) && target > xfader->position)
                time = xfade->timeUp;
            else
                time = xfade->timeDown;
            if (time == 0) {
                xfader->position = target;
            } else if (flags & kXfadeSmooth) {
                xfader->position = target;
                xfader->remaining = 0x8000;
                for (Step00f0d330 *step = xfader->steps; step; step = step->next)
                    step->from = step->value;
            } else {
                const int distance = target - xfader->position;
                const int length = distance < 0 ? -distance : distance;
                u16 remaining = xfader->remaining;
                if (remaining < static_cast<u32>(length))
                    remaining = length;
                xfader->remaining = remaining;
                const float step = xfader->remaining * seconds * 1000.0f / static_cast<float>(time);
                int move = static_cast<int>(length < step ? length : step);
                if (step < 1.0f)
                    move = 1;
                if (distance < 0)
                    move = -move;
                xfader->position += move;
                if (xfader->position == target)
                    xfader->remaining = 0;
            }
        }
    }
    sndxObjectReadUnlock(xfader->object);
    return result;
}

extern u32 D_179ef94; /* derived name: the crossfaders of an instance */

/* derived name: the crossfaders whose bit is set in `set` moved on by `seconds`; 1 when
 * one of them tells that it moved (0xed64f7 to 0xed656b; FUN_00ede120 walks a player's
 * eight the same way) */
int sndxXfadersStep(Xfader00f0d330 *xfaders, u64 set, Scope00f0ab60 *scope,
                    f32 seconds) /* derived name */
{
    int result = 0;
    u32 i;
    if (set) {
        const u32 count = D_179ef94;
        for (i = 0; i < count; ++i) {
            if (set & (1ull << i)) {
                if (FUN_00f0d490(&xfaders[i], scope, seconds) == 1)
                    result = 1;
            }
        }
    }
    return result;
}

extern const char D_15251ec[1]; /* "" */

/* derived name: which parameter of the crossfade has the name `name`, -11 when none has. In line at the
 * link in FUN_00ec1250 (0xec145a to 0xec1515), its only site in the base */
int xfadeFindParameter(const Xfade00f0d120 *xfade, const char *name) /* derived name */
{
    if (!xfade)
        return -11;
    const s32 *const places = reinterpret_cast<const s32 *>(xfade + 1);
    for (u32 n = 0; n < xfade->parameterCount; ++n) {
        const s64 address = places[n] ? places[n] + reinterpret_cast<s64>(&places[n]) : 0;
        const Parameter00ec3c00 *parameter = reinterpret_cast<const Parameter00ec3c00 *>(address);
        if (parameter->flags & 6)
            continue;
        const char *parameterName =
            parameter->nameOffset
                ? reinterpret_cast<const char *>(parameter->nameOffset +
                                                 reinterpret_cast<s64>(&parameter->nameOffset))
                : D_15251ec;
        if (sameString(parameterName, name))
            return n;
    }
    return -11;
}
