/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_memory.h"
#include "tlg_libc.h"
#include "tlg_sndx_lock.h"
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

struct Ngs2Handle00ecc780; /* derived name: opaque (leaf_00ecc780.cpp's) */

/* derived names: what sceNgs2RackDestroy reports of the rack's memory, 0x40
 * bytes: the buffer it was given and its size */
struct Ngs2BufferInfo00ebf6b0 { /* derived name */
    void *buffer;               /* +0x0 */
    unsigned long size;         /* +0x8 */
    u8 unknown10[0x30];
};

extern "C" int sceNgs2RackDestroy(Ngs2Handle00ecc780 *rack, Ngs2BufferInfo00ebf6b0 *info);

/* derived names: a rack of the sound runtime, 0x250 bytes, its handle first */
struct Rack00ebf6b0 {           /* derived name */
    Ngs2Handle00ecc780 *handle; /* +0x0 */
    u8 unknown8[0x248];
};

/* derived names: the racks of one kind and their count */
struct Racks00ebf6b0 {   /* derived name */
    Rack00ebf6b0 *racks; /* +0x0 */
    unsigned count;      /* +0x8 */

    /* derived name: every rack destroyed and its memory zeroed */
    void destroy()
    {
        for (unsigned i = 0; i < count; ++i) {
            Ngs2BufferInfo00ebf6b0 info;
            if (sceNgs2RackDestroy(racks[i].handle, &info) >= 0)
                clearMemory(info.buffer, info.size);
        }
    }
};

/* derived names: a buss FX slot of the record, 0xb0 bytes: two names of 64
 * characters, each emptied by its first and its last byte (FUN_00ebff80's
 * stores at +0x0, +0x3f, +0x70, +0xaf) */
struct BussFxSlot00ebff80 { /* derived name */
    char name0[0x40];       /* derived name */
    u8 unknown40[0x30];
    char name70[0x40]; /* +0x70: derived name */

    /* derived name: both names emptied */
    void clear()
    {
        name0[sizeof(name0) - 1] = 0;
        name0[0] = 0;
        name70[sizeof(name70) - 1] = 0;
        name70[0] = 0;
    }
};

/* derived names: the 0x350-byte record the pointer at 0x5a8df90 holds; its
 * ints at +0x0 and +0x1a8 start at -1; two lists of racks at +0x8 and +0x1b0
 * and a block at +0x198 the release hook at 0x57ad998 frees. */
struct Record05a8df90 { /* derived name */
    int unknown0;       /* +0x0 */
    u8 unknown4[0x4];
    Racks00ebf6b0 *racks8; /* +0x8 */
    u8 unknown10[0x18];
    BussFxSlot00ebff80 slots28[2]; /* +0x28 */
    u8 unknown188[0x10];
    void *block198; /* +0x198 */
    u8 unknown1a0[0x8];
    int unknown1a8; /* +0x1a8 */
    u8 unknown1ac[0x4];
    Racks00ebf6b0 *racks1b0; /* +0x1b0 */
    u8 unknown1b8[0x18];
    BussFxSlot00ebff80 slots1d0[2]; /* +0x1d0 */
    u8 unknown330[0x20];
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
        record->unknown1a8 = -1;
        record->unknown0 = -1;
    }
    return 0;
}

/* derived names: the sound runtime's state, the object the pointer at
 * 0x5a8dfa0 holds, as far as this unit reads it */
struct Runtime00ebf6b0 { /* derived name */
    u8 unknown0[0x4ce8];
    void *unknown4ce8; /* +0x4ce8 */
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
        D_5a8dfa0->unknown4ce8 = 0;
        if (record->racks8)
            record->racks8->destroy();
        if (record->block198)
            D_57ad998(record->block198);
        if (D_5a8df90->racks1b0)
            D_5a8df90->racks1b0->destroy();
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

int FUN_00efc440(int id, ResourceInfo00efc440 *info);        /* derived name */
int FUN_00ec0c60(int unknown0, u32 patch, const char *name); /* derived name */
int FUN_00ec0f00(u32 patch, const char *name);               /* derived name */

static const u32 kTraceBussFx = 0x2000; /* derived name */

/* volatile: no code of the executable stores to it (as leaf_00ed7980.cpp's D_5a8e0c4) */
extern volatile s32 D_5a8e0c8; /* derived name */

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
    const int id = D_5a8df90->unknown0;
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
    const int id = D_5a8df90->unknown0;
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

int FUN_00ec09f0(int unknown0, u32 slot); /* derived name */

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
    const int id = D_5a8df90->unknown0;
    if (id == -1) {
        done = FUN_00ec09f0(1, slot);
        D_5a8df90->slots1d0[slot].clear();
    } else {
        ResourceInfo00efc440 info;
        FUN_00efc440(id, &info);
        if (info.unknown50 == -1) {
            D_5a8df90->slots1d0[slot].clear();
            done = 0;
        } else {
            done = FUN_00ec09f0(0, slot);
            D_5a8df90->slots28[slot].clear();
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
