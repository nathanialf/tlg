/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_memory.h"
#include "tlg_libc.h"
#include "tlg_sndx_busnode00eccf50.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_player.h"
#include "tlg_sndx_racks00ebf6b0.h"
#include "tlg_sndx_record05a8e170.h"
#include "tlg_sndx_trace.h"

/* derived names: an arena that lays out blocks in two passes: with no
 * cursor at +0x8 it only adds each block's size, aligned to 8, to the total
 * at +0x10; with one it also hands out the block, cleared, at the cursor
 * aligned to 8; the alignment at +0x18 is raised to at least 8. */
struct Arena00ebf620 { /* derived name */
    u8 unknown0[0x8];
    char *cursor;            /* +0x8 */
    unsigned long size;      /* +0x10 */
    unsigned long alignment; /* +0x18 */
};

/* derived names: a buss FX slot of the record, 0xb0 bytes: two names of 64
 * characters, each emptied by its first and its last byte (FUN_00ebff80's
 * stores at +0x0, +0x3f, +0x70, +0xaf) */
struct BussFxSlot00ebff80 {  /* derived name */
    char name0[0x40];        /* derived name */
    const char **rackNames;  /* +0x40: the names of the scope's buss FX (FUN_00ec0170) */
    u32 unknown48;           /* +0x48 */
    u32 rackNameCount;       /* +0x4c */
    Xfader00f0d330 *xfaders; /* +0x50: the scope's variables (FUN_00ec09f0 lets each go) */
    u32 xfaderCount;         /* +0x58: set when the scope's variables are kept (FUN_00ec0170) */
    u8 unknown5c[0xc];
    int unknown68;     /* +0x68 */
    int unknown6c;     /* +0x6c */
    char name70[0x40]; /* +0x70: derived name */

    /* derived name: both names emptied */
    void clear()
    {
        name0[sizeof(name0) - 1] = 0;
        name0[0] = 0;
        clearName70();
    }

    /* derived name: the second name emptied */
    void clearName70()
    {
        name70[sizeof(name70) - 1] = 0;
        name70[0] = 0;
    }

    /* derived name: the first name and the slot's state cleared, the second
     * name kept (FUN_00ebf860) */
    void reset()
    {
        name0[0] = 0;
        name0[sizeof(name0) - 1] = 0;
        rackNames = 0;
        unknown48 = 0;
        rackNameCount = 0;
        xfaderCount = 0;
        unknown68 = 0;
        unknown6c = 0;
    }
};

/* derived names: one half of the record at 0x5a8df90, 0x1a8 bytes (FUN_00ebf860
 * indexes the halves by `imul 0x1a8`): an id that starts at -1, a list of
 * racks, two buss FX slots, a flag that selects the hook FUN_00ec3870, the
 * time it was last chosen, and a block the release hook at 0x57ad998 frees */
struct RecordHalf05a8df90 { /* derived name */
    int id;                 /* +0x0 */
    u8 unknown4[0x4];
    Racks00ebf6b0 *racks; /* +0x8 */
    u8 unknown10[0x8];
    int unknown18; /* +0x18 */
    int unknown1c; /* +0x1c */
    u8 unknown20[0x8];
    BussFxSlot00ebff80 slots[2]; /* +0x28 */
    int hooked;                  /* +0x188 */
    int unknown18c;              /* +0x18c */
    u64 chosen;                  /* +0x190: sceKernelReadTsc when chosen */
    void *block;                 /* +0x198 */
    void *unknown1a0;            /* +0x1a0 */

    /* derived name: the half emptied (FUN_00ebf860), its block and time kept
     * until then */
    void reset()
    {
        id = -1;
        racks = 0;
        unknown18 = 0;
        unknown1c = 1;
        slots[0].reset();
        slots[1].reset();
        hooked = 0;
        unknown18c = 0;
        block = 0;
        unknown1a0 = 0;
    }
};

/* derived names: the 0x350-byte record the pointer at 0x5a8df90 holds, two
 * halves */
struct Record05a8df90 { /* derived name */
    RecordHalf05a8df90 halves[2];
};

extern Record05a8df90 *D_5a8df90;

/* derived names: an entry of the table its address sits in at 0x57ada38:
 * places the record at 0x5a8df90 in the arena it is given (nothing for no
 * arena) and returns 0. */
int FUN_00ebf620(Arena00ebf620 *arena) /* derived name */
{
    if (!arena)
        return 0;
    char *cursor = arena->cursor;
    unsigned long size = arena->size;
    Record05a8df90 *record = 0;
    if (cursor) {
        char *aligned =
            reinterpret_cast<char *>((reinterpret_cast<unsigned long>(cursor) + 7) & ~7ul);
        arena->cursor = aligned + sizeof(Record05a8df90);
        memset(aligned, 0, sizeof(Record05a8df90));
        record = reinterpret_cast<Record05a8df90 *>(aligned);
    }
    arena->size = (size + sizeof(Record05a8df90) + 7) & ~7ul;
    if (arena->alignment < 8)
        arena->alignment = 8;
    if (record) {
        D_5a8df90 = record;
        record->halves[1].id = -1;
        record->halves[0].id = -1;
    }
    return 0;
}

/* derived names: the sound runtime's state, the object the pointer at
 * 0x5a8dfa0 holds, as far as this unit reads it */
struct Runtime00ebf6b0 { /* derived name */
    u8 unknown0[0xa8];
    Node00eccf50 nodes[128]; /* +0xa8 */
    Racks00ebf6b0 *group;    /* +0x4ca8: the first slot's racks (FUN_00ecccc0) */
    u8 unknown4cb0[0x38];
    void (*hook4ce8)(); /* +0x4ce8: FUN_00ec3870 or none */
};

extern Runtime00ebf6b0 *D_5a8dfa0;
extern void (*D_57ad998)(void *pointer);

/* derived name: FUN_00ebf620's counterpart in the table at 0x57ada38: with a
 * record, its racks destroyed, its block freed, the record zeroed and the
 * pointer cleared; returns 0. */
int FUN_00ebf6b0() /* derived name */
{
    Record05a8df90 *record = D_5a8df90;
    if (record) {
        D_5a8dfa0->hook4ce8 = 0;
        if (record->halves[0].racks)
            record->halves[0].racks->destroy();
        if (record->halves[0].block)
            D_57ad998(record->halves[0].block);
        if (D_5a8df90->halves[1].racks)
            D_5a8df90->halves[1].racks->destroy();
        clearMemory(D_5a8df90, sizeof(Record05a8df90));
        D_5a8df90 = 0;
    }
    return 0;
}

/* derived names: what FUN_00efc440 reads of a resource, 0x68 bytes (the
 * callers' frames: 0x88 below the frame pointer to the canary), -1 at +0x50
 * when it has no buss FX patch of its own */
struct ResourceInfo00efc440 { /* derived name */
    u8 unknown0[0x50];
    s32 unknown50; /* +0x50 */
    u8 unknown54[0x68 - 0x54];
};

void FUN_00efc440(int id, ResourceInfo00efc440 *info);       /* derived name */
int FUN_00ec0c60(int unknown0, u32 patch, const char *name); /* derived name */
int FUN_00ec0f00(u32 patch, const char *name);               /* derived name */

static const u32 kTraceBussFx = 0x2000; /* derived name */

/* volatile: no code of the executable stores to it (as leaf_00ed7980.cpp's D_5a8e0c4) */
extern volatile s32 D_5a8e0c8; /* derived name */

int FUN_00ec09f0(u32 half, u32 slot); /* derived name */
void FUN_00ec3870();                  /* derived name: not traced */
extern "C" u64 sceKernelReadTsc();

/* derived name: the half whose racks are live (the first's before the second's)
 * stamped with the time, and the runtime's hook set to FUN_00ec3870 when that
 * half asks for it; no hook when neither half has racks */
static inline void sndxChooseHalf() /* derived name */
{
    Record05a8df90 *record = D_5a8df90;
    int index;
    if (record->halves[0].racks) {
        index = 0;
    } else if (record->halves[1].racks) {
        index = 1;
    } else {
        D_5a8dfa0->hook4ce8 = 0;
        return;
    }
    RecordHalf05a8df90 &half = record->halves[index];
    half.chosen = sceKernelReadTsc();
    D_5a8dfa0->hook4ce8 = half.hooked && half.racks ? FUN_00ec3870 : 0;
}

int FUN_00ec1170(int code, int, int line, const char *format, ...); /* derived name */
void FUN_00ed1140();                                                /* derived name */

static const u32 kNodes = 128;   /* derived name */
static const u32 kSlots = 2;     /* derived name */
static const int kBadStage = -7; /* derived name */
extern const char D_15c1bf3[];   /* "Invalid Buss/FX stage (%d)\n" */

/* derived name: the buss FX of slot `slot` of half `half` taken off: its
 * variables let go, the record's racks of the half given back their voices
 * of that kind (for the first slot after every node of the runtime is
 * emptied and before the runtime's racks are forgotten), then a half chosen
 * again; an error report for a slot other than 0 and 1, -3 without a record */
// NONMATCHING: 568 bytes for 623, two compiles; every block in the base's order. Left: (1) the
// nodes' loop: the base loads D_5a8dfa0 once before it and again after each node's references
// store (the volatile store the only clobber: the pointer is not aliased by the stores through it,
// GlobalsAA on a variable local to the link, as FUN_00ebf860's note), and stores the levels as one
// ymm and children 4 to 7 as qwords; here one load per node and the levels as two xmm. (2)
// sndxChooseHalf's class (FUN_00ebf860's (c)): the base loads the chosen half's racks through a
// pointer (`lea r15, [rbx + 0x8]` or `+ 0x1b0`) before the hooked test and selects twice; `racks &&
// hooked` tests racks first (compiled). (3) Module-only: FUN_00ec1170's dead second argument, the
// hook's address by `lea`, the half's zero-extension copy before its `imul`
int FUN_00ec09f0(u32 half, u32 slot) /* derived name */
{
    Record05a8df90 *record = D_5a8df90;
    if (!record)
        return -3;
    if (slot >= kSlots)
        return FUN_00ec1170(kBadStage, 0, 1104, D_15c1bf3, slot);
    D_5a8e170->lock28.lock();
    BussFxSlot00ebff80 &fx = record->halves[half].slots[slot];
    const u32 count = fx.xfaderCount;
    Xfader00f0d330 *xfaders = fx.xfaders;
    for (u32 i = 0; i < count; ++i)
        FUN_00f0d330(&xfaders[i]);
    fx.xfaderCount = 0;
    fx.unknown68 = 0;
    if (Racks00ebf6b0 *racks = record->halves[half].racks) {
        if (slot != 0) {
            FUN_00ed1140();
            FUN_00ed1740(racks, slot);
        } else {
            for (u32 i = 0; i < kNodes; ++i)
                D_5a8dfa0->nodes[i].reset();
            FUN_00ed1140();
            FUN_00ed1740(racks, 0);
            D_5a8dfa0->group = 0;
        }
    }
    fx.rackNameCount = 0;
    sndxChooseHalf();
    D_5a8e170->lock28.unlock();
    return 0;
}

extern const char D_15c1a86[]; /* "sceSndxBussFxCleanup" */
extern const char D_15c1a9b[]; /* "&P &S" */

/* derived name: sceSndxBussFxCleanup's work under the API lock (-3 when the
 * runtime is not running, or stopped while it ran, or has no record) */
static inline int sndxBussFxCleanupLocked(void **block) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    if (block)
        *block = 0;
    int done = -3;
    Record05a8df90 *record = D_5a8df90;
    if (record) {
        D_5a8e170->lock28.lock();
        const int id = D_5a8df90->halves[0].id;
        if (id != -1) {
            ResourceInfo00efc440 info;
            FUN_00efc440(id, &info);
        }
        RecordHalf05a8df90 &second = record->halves[1];
        if (second.racks) {
            FUN_00ec09f0(1, 0);
            FUN_00ec09f0(1, 1);
            if (block)
                *block = second.block;
            Racks00ebf6b0 *racks = second.racks;
            second.reset();
            sndxChooseHalf();
            if (racks)
                racks->destroy();
        }
        for (u32 slot = 0; slot < 2; ++slot) {
            if (D_5a8df90->halves[0].racks && D_5a8df90->halves[0].id != -1) {
                FUN_00ec09f0(1, slot);
                FUN_00ec0c60(0, 0, D_5a8df90->halves[0].slots[slot].name70);
            } else {
                D_5a8df90->halves[0].slots[slot].clearName70();
            }
            D_5a8df90->halves[1].slots[slot].clearName70();
        }
        D_5a8e170->lock28.unlock();
        done = 0;
    }
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

// NONMATCHING: 54/233 in the 8-unit mini with D_5a8df90 local (probe LOCAL=), 1091 bytes for 1107,
// three compiles. (a) The base keeps D_5a8df90 and the first half's racks in registers across the
// slots' byte stores and reloads them only after a call: the pointer was local to the link (GlobalsAA
// on a variable whose address is not taken); external, every store reloads it (69 diff lines left
// against 88). (b) The second half's reset merges otherwise: the base has a qword at +0x330, two
// qwords at +0x340 and +0x348 and slot 1's 16 bytes at +0x2c0 (here two dwords, one 16-byte store at
// +0x340 and slot 1's at +0x2bf). (c) sndxChooseHalf: the base keeps the address of the chosen
// half's racks in r15 (one `lea` per branch) and selects on it after testing the flag; here an
// indexed reload and a branch on each (a loop over the halves gives the same).
/* sceSndxBussFxCleanup (the name it traces): the second half of the record
 * emptied and its racks destroyed, its block handed back in `block` (to be
 * freed by the caller), and the patches of the slots applied again */
int FUN_00ebf860(void **block) /* derived name */
{
    const int result = sndxBussFxCleanupLocked(block);
    if ((D_179efa0 & kTraceBussFx) || D_5a8e0c8 != 0)
        FUN_00ef9ba0(0, kTraceBussFx, __builtin_return_address(1), result, D_15c1a86, D_15c1a9b,
                     block, nullptr);
    return result;
}

extern const char D_15c1aa1[]; /* "sceSndxBussFxPatch" */
extern const char D_15c1ab4[]; /* "U" */

/* derived name: sceSndxBussFxPatch's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxBussFxPatchLocked(u32 patch) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    int done;
    const int id = D_5a8df90->halves[0].id;
    if (id == -1) {
        done = FUN_00ec0c60(1, patch, 0);
    } else {
        ResourceInfo00efc440 info;
        FUN_00efc440(id, &info);
        if (info.unknown50 == -1)
            done = FUN_00ec0f00(patch, 0);
        else
            done = FUN_00ec0c60(0, patch, 0);
    }
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxBussFxPatch (the name it traces): buss FX patch `patch` applied,
 * through FUN_00ec0f00 when the record's resource has no patch of its own */
void FUN_00ebfcc0(u32 patch) /* derived name */
{
    const int result = sndxBussFxPatchLocked(patch);
    if ((D_179efa0 & kTraceBussFx) || D_5a8e0c8 != 0)
        FUN_00ef9ba0(0, kTraceBussFx, __builtin_return_address(1), result, D_15c1aa1, D_15c1ab4,
                     patch);
}

extern const char D_15c1ab6[]; /* "sceSndxBussFxPatchByName" */
extern const char D_15c4365[]; /* "T" */

/* derived name: sceSndxBussFxPatchByName's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxBussFxPatchByNameLocked(const char *name) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    int done;
    const int id = D_5a8df90->halves[0].id;
    if (id == -1) {
        done = FUN_00ec0c60(1, -1, name);
    } else {
        ResourceInfo00efc440 info;
        FUN_00efc440(id, &info);
        if (info.unknown50 == -1)
            done = FUN_00ec0f00(0, name);
        else
            done = FUN_00ec0c60(0, -1, name);
    }
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxBussFxPatchByName (the name it traces): FUN_00ebfcc0 by the
 * patch's name */
void FUN_00ebfe20(const char *name) /* derived name */
{
    const int result = sndxBussFxPatchByNameLocked(name);
    if ((D_179efa0 & kTraceBussFx) || D_5a8e0c8 != 0)
        FUN_00ef9ba0(0, kTraceBussFx, __builtin_return_address(1), result, D_15c1ab6, D_15c4365,
                     name);
}

extern const char D_15c1acf[]; /* "sceSndxBussFxUnpatch" */

/* derived name: sceSndxBussFxUnpatch's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxBussFxUnpatchLocked(u32 slot) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    int done;
    const int id = D_5a8df90->halves[0].id;
    if (id == -1) {
        done = FUN_00ec09f0(1, slot);
        D_5a8df90->halves[1].slots[slot].clear();
    } else {
        ResourceInfo00efc440 info;
        FUN_00efc440(id, &info);
        if (info.unknown50 == -1) {
            D_5a8df90->halves[1].slots[slot].clear();
            done = 0;
        } else {
            done = FUN_00ec09f0(0, slot);
            D_5a8df90->halves[0].slots[slot].clear();
        }
    }
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxBussFxUnpatch (the name it traces): the buss FX patch of `slot`
 * taken off, its slot's names emptied (the second half's when the record's
 * resource has no patch of its own) */
// NONMATCHING: registers only (106 instructions, 488 bytes = base): in the block of a resource with
// no patch of its own the base holds the record in rax and the slot's offset in rcx, here the reverse
// (the two other paths agree); the inner test's order changes nothing (compile 2)
void FUN_00ebff80(u32 slot) /* derived name */
{
    const int result = sndxBussFxUnpatchLocked(slot);
    if ((D_179efa0 & kTraceBussFx) || D_5a8e0c8 != 0)
        FUN_00ef9ba0(0, kTraceBussFx, __builtin_return_address(1), result, D_15c1acf, D_15c1ab4,
                     slot);
}

/* derived name: the runtime's tokenizer (leaf_00ec3c00.cpp) */
const char *FUN_00ed2db0(const char *string, char *token, size_t size, const char *delimiters,
                         const char *whitespace);
/* derived name: the variable `name` of the scope's buss FX `index` set to `value` */
int FUN_00ec1250(RecordHalf05a8df90 *half, u32 scope, u32 index, const char *name,
                 f32 value);                                           /* derived name */
void FUN_00ed2c10(char *buffer, size_t size, const char *format, ...); /* derived name */
void FUN_00ecf7f0(Rack00ebf6b0 *rack, const char *setting);            /* derived name */

extern const char D_15c2248[5];  /* "; \t\n" */
extern const char D_14b4213[2];  /* "." */
extern const char D_15c1b73[15]; /* "sndx_finalizer" */
extern const char D_15c1b82[12]; /* "sndx_premix" */
extern const char D_15c1b8e[12]; /* "sndx_master" */
extern const char D_15c1b9a[24]; /* "Invalid rack name (%s)\n" */
extern const char D_14ccdc0[2];  /* "=" */
extern const char D_15251ec[1];  /* "" */
extern const char D_15c2269[6];  /* "%s=%s" */
extern const char D_15c1b53[32]; /* "Invalid Buss/FX configure (%s)\n" */
extern const char D_15c1ae4[23]; /* "sceSndxBussFxConfigure" */

/* derived name: the runtime's inline string compare (as leaf_00ec3c00.cpp's) */
static inline int sndxStrCmp(const char *a, const char *b) /* derived name */
{
    while (*a && *a == *b && *b) {
        ++a;
        ++b;
    }
    return static_cast<u8>(*a) - static_cast<u8>(*b);
}

/* derived name: the number the text starts with (blanks skipped, a sign, digits and a fraction) */
static inline f32 sndxParseFloat(const char *text) /* derived name */
{
    while (*text == ' ' || *text == '\t')
        ++text;
    f32 sign = 1.0f;
    if (*text == '-') {
        sign = -1.0f;
        ++text;
    } else if (*text == '+') {
        ++text;
    }
    f32 value = 0.0f;
    for (; *text >= '0' && *text <= '9'; ++text)
        value = value * 10.0f + (*text - '0');
    if (*text == '.') {
        ++text;
        f32 scale = 0.1f;
        for (; *text >= '0' && *text <= '9'; ++text) {
            value += scale * (*text - '0');
            scale *= 0.1f;
        }
    }
    return sign * value;
}

/* derived name: sceSndxBussFxConfigure's work under the API lock (-3 when the runtime is not
 * running, or stopped while it ran). Each setting of the list ("rack.fx.name=value" or
 * "fx.name=value", the rack sndx_finalizer, sndx_premix or sndx_master) set on its scope's
 * variable, or on its rack when the scope keeps none or the variable is refused */
static inline int sndxBussFxConfigureLocked(const char *settings) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    int done;
    if (!settings) {
        done = FUN_00ec1170(-7, 0, 1159, D_15c1b53, settings);
    } else {
        D_5a8e170->lock28.lock();
        Record05a8df90 *record = D_5a8df90;
        char setting[0x80];
        for (const char *rest = FUN_00ed2db0(settings, setting, sizeof(setting), D_15c2248, 0);
             *rest || setting[0];
             rest = FUN_00ed2db0(rest, setting, sizeof(setting), D_15c2248, 0)) {
            char fx[0x20];
            const char *p = FUN_00ed2db0(setting, fx, sizeof(fx), D_14b4213, 0);
            u32 index = 0;
            u32 scope;
            u32 last;
            if (sndxStrCmp(fx, D_15c1b73) == 0) {
                scope = 2;
                goto found;
            }
            if (sndxStrCmp(fx, D_15c1b82) == 0) {
                p = FUN_00ed2db0(p, fx, sizeof(fx), D_14b4213, 0);
                scope = 0;
                last = 0;
            } else if (sndxStrCmp(fx, D_15c1b8e) == 0) {
                p = FUN_00ed2db0(p, fx, sizeof(fx), D_14b4213, 0);
                scope = 1;
                last = 1;
            } else {
                scope = 0;
                last = 1;
            }
            for (; scope <= last; ++scope) {
                const BussFxSlot00ebff80 &slot = record->halves[1].slots[scope];
                for (index = 0; index < slot.rackNameCount; ++index) {
                    if (sndxStrCmp(slot.rackNames[index], fx) == 0)
                        goto found;
                }
            }
            {
                bool ownPatch = false;
                const int id = D_5a8df90->halves[0].id;
                if (id != -1) {
                    ResourceInfo00efc440 info;
                    FUN_00efc440(id, &info);
                    ownPatch = info.unknown50 != -1;
                }
                if (!ownPatch)
                    FUN_00ec1170(-7, 0, 1228, D_15c1b9a, fx);
            }
            continue;
        found:
            char name[0x20];
            char value[0x20];
            p = FUN_00ed2db0(p, name, sizeof(name), D_14ccdc0, 0);
            FUN_00ed2db0(p, value, sizeof(value), D_15251ec, 0);
            if (record->halves[1].slots[scope].xfaderCount &&
                FUN_00ec1250(&record->halves[1], scope, index, name, sndxParseFloat(value)) >= 0)
                continue;
            Racks00ebf6b0 *racks = record->halves[1].racks;
            if (!racks)
                continue;
            const u32 entry = index + racks->firstEntries[scope];
            if (entry >= racks->entryCount || !racks->entries)
                continue;
            const u32 rack = racks->entries[entry].rack;
            char text[0x40];
            FUN_00ed2c10(text, sizeof(text), D_15c2269, name, value);
            FUN_00ecf7f0(&racks->racks[rack], text);
        }
        D_5a8e170->lock28.unlock();
        done = 0;
    }
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxBussFxConfigure (the name it traces): the buss FX settings of the list `settings`
 * applied, a setting per token of "; \t\n" */
// NONMATCHING: 1710 bytes for 1726, all but the number's parse equal in the mini with
// leaf_00ec0830.cpp and leaf_00ef9ba0.cpp (FUN_00ec1170's and the trace's dead arguments go at the
// link), four compiles. Left in sndxParseFloat: the base loads 10.0 with 0.1 in the blank loop
// (here hoisted before it), its digit loop has no guard of its own (the preheader jumps to the
// latch's compare; here a `cmp 9; ja` guard), and the operands of the digit loop's add, the
// fraction's multiply and add and the sign's multiply are commuted (source order changes nothing)
void FUN_00ec0170(const char *settings) /* derived name */
{
    const int result = sndxBussFxConfigureLocked(settings);
    if ((D_179efa0 & kTraceBussFx) || D_5a8e0c8 != 0)
        FUN_00ef9ba0(0, kTraceBussFx, __builtin_return_address(1), result, D_15c1ae4, D_15c4365,
                     settings);
}

int FUN_00efab60(u32 id, Object00efb0a0 **object);          /* derived name */
int FUN_00efb0a0(Object00efb0a0 *object);                   /* derived name */
int FUN_00efb8e0(Object00efb0a0 *object, const char *name); /* derived name */

/* derived names: what FUN_00efba20 writes of a resource's buss FX patch
 * (its first 0x58 bytes zeroed first): the scope it is for and its name */
struct Patch00efba20 { /* derived name */
    u32 scope;         /* +0x0 */
    u8 unknown4[0x4];
    const char *name; /* +0x8 */
};

/* derived name: the patch `index` of the object written into `patch`, its
 * size through `size` when given (leaf_00efa740.cpp's file) */
int FUN_00efba20(Object00efb0a0 *object, u32 index, Patch00efba20 *patch, size_t *size);

extern const char D_15251ec[];   /* "" */
extern const char D_15c1afb[33]; /* "Unknown Buss/FX patch name (%s)\n" */

/* derived name: at most size - 1 characters of `from`, the copy ended by a
 * terminator (the last byte one in any case); the characters' test first,
 * the room's after each copy */
static inline void copyName(char *to, const char *from, size_t size) /* derived name */
{
    to[size - 1] = 0;
    size_t n = size - 1;
    for (; *from; ++from) {
        *to++ = *from;
        if (--n == 0)
            break;
    }
    if (n)
        *to = 0;
}

/* derived names: the patch `patch` (or the one named `name`, line 858
 * reports an unknown name) of the second half's resource: its size asked,
 * the patch read into the stack, and its name given to both names of the
 * scope's slot; the resource's object let go */
// NONMATCHING: 163 lines for 168, four compiles (round 1500D): every block is the base's but the copies'
// counter and the registers. The base counts the copied characters apart from the pointer (two induction
// values, `mov rdi, rcx; lea rcx, [rdi+1]`) and tests the count again where both exits meet (`cmp rdi, 0x3e`
// at 0xec1028), so its terminator store is shared with the empty name's; here one counter and the count's exit
// jumps past the store. Next lead: copyName with its own counter beside the pointer (`if (copied++ == size - 2)
// break;` in the body, `if (copied != size - 1) *to = 0;` after). Registers: the result in ecx here, r9d in the
// base, and the guard, record and patch in a different rotation of r12 to r15; FUN_00ec1170's dead second
// argument is set single-unit (`mov esi, 0`), as in its other callers
int FUN_00ec0f00(u32 patch, const char *name) /* derived name */
{
    Record05a8df90 *record = D_5a8df90;
    if (!record)
        return -3;
    Object00efb0a0 *object;
    int result = FUN_00efab60(record->halves[1].id, &object);
    if (result < 0)
        return result;
    FUN_00efb0a0(object);
    if (name) {
        const int index = FUN_00efb8e0(object, name);
        if (index < 0) {
            result = FUN_00ec1170(index, 0, 858, D_15c1afb, name);
            goto release;
        }
        patch = index;
    }
    size_t size;
    result = FUN_00efba20(object, patch, 0, &size);
    if (result >= 0) {
        Patch00efba20 *info = static_cast<Patch00efba20 *>(alloca(size));
        result = FUN_00efba20(object, patch, info, 0);
        if (result >= 0) {
            BussFxSlot00ebff80 *slot = &record->halves[1].slots[info->scope];
            copyName(slot->name0, info->name ? info->name : D_15251ec, sizeof(slot->name0));
            slot = &record->halves[1].slots[info->scope];
            copyName(slot->name70, info->name ? info->name : D_15251ec, sizeof(slot->name70));
        }
    }
release:
    sndxObjectReadUnlock(object);
    sndxObjectRelease(object);
    return result;
}
