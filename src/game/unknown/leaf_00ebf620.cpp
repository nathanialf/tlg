/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_memory.h"
#include "tlg_libc.h"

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

/* derived names: the 0x350-byte record the pointer at 0x5a8df90 holds; its
 * ints at +0x0 and +0x1a8 start at -1; two lists of racks at +0x8 and +0x1b0
 * and a block at +0x198 the release hook at 0x57ad998 frees. */
struct Record05a8df90 { /* derived name */
    int unknown0;       /* +0x0 */
    u8 unknown4[0x4];
    Racks00ebf6b0 *racks8; /* +0x8 */
    u8 unknown10[0x188];
    void *block198; /* +0x198 */
    u8 unknown1a0[0x8];
    int unknown1a8; /* +0x1a8 */
    u8 unknown1ac[0x4];
    Racks00ebf6b0 *racks1b0; /* +0x1b0 */
    u8 unknown1b8[0x350 - 0x1b8];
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
