/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_sce_kernel.h"
#include "tlg_sndx_lock.h"

/* derived names: two words passed by value (in rcx and r8) */
struct Words00edf040 { /* derived name */
    u64 word0;
    u64 word8;
};

/* derived names: what a stream is opened from: a source (+0x28) or, with
 * none, the two words at +0x30 under the owner's id; 16 bytes to keep
 * (+0x20, none for 0) and an int (+0xc) */
struct Request00edf040 { /* derived name */
    u8 unknown0[0xc];
    int unknownc; /* +0xc */
    u8 unknown10[0x10];
    const Words00edf040 *extra; /* +0x20 */
    void *source;               /* +0x28 */
    Words00edf040 words;        /* +0x30 */
};

/* derived names: what the owner shares while a stream is open: a count of
 * readers at +0x14 (sndxReadLock), one given back when the stream closes */
struct Shared00edf120 { /* derived name */
    u8 unknown0[0x14];
    s32 readers; /* +0x14 */
};

struct Owner00edf040 { /* derived name */
    u32 id;
    u8 unknown4[0x34];
    Shared00edf120 *shared; /* +0x38: emptied when the stream closes */
    u8 unknown40[0x90];
    u32 flags; /* +0xd0: bit 15 passed on */
};

/* derived names: a link of the worker's lists, pointing at itself when in
 * none */
struct Link00edf120 {   /* derived name */
    Link00edf120 *next; /* +0x0 */
    Link00edf120 *prev; /* +0x8 */
};

/* derived names: what the open writes to the stream (+0x3f0): a file whose
 * state (+0x40) reaches 3 once its reads are done, with a buffer at +0x20
 * the release hook frees, kept in the worker's lists by the link at +0x28 */
struct File00edf120 { /* derived name */
    u8 unknown0[0x20];
    void *buffer;      /* +0x20 */
    Link00edf120 link; /* +0x28 */
    u8 unknown38[0x8];
    /* volatile: the file's thread moves it on while the closer polls it */
    volatile u32 state; /* +0x40: 3 and up once the file is idle */
};

/* derived names: the runtime's worker (0x5ace488, leaf_00f16450.cpp): the
 * list of free files at +0x0 and the lock word of its lists at +0x48 */
struct Worker05ace488 {     /* derived name */
    Link00edf120 freeFiles; /* +0x0 */
    u8 unknown10[0x38];
    s32 lock; /* +0x48 */
};

extern Worker05ace488 *D_5ace488;

/* the release hook (leaf_00ed1a20.cpp) */
extern void (*D_57ad998)(void *pointer);

int FUN_00efe640(u32 id, int now); /* derived name */

struct Stream00edf040 { /* derived name */
    Owner00edf040 *owner;
    u8 unknown8[0x3e8];
    File00edf120 *file;  /* +0x3f0: what the open writes */
    Words00edf040 words; /* +0x3f8 */
    u8 kind;             /* +0x408: 1 opened from the words, 2 from the source */
    u8 unknown409[3];
    int unknown40c;            /* +0x40c */
    Words00edf040 *extra;      /* +0x410: points at extraBuffer, or 0 */
    Words00edf040 extraBuffer; /* +0x418 */
    int unknown428;            /* +0x428 */
};

int FUN_00f16b10(void *source, s64 unknown1, u32 id, Words00edf040 words, u32 flag,
                 File00edf120 **file); /* derived name; not traced */

/* derived name: sets the stream up from the request and opens it (from the
 * source when the request has one, else from its words); the open's error,
 * else 0 with the kind set */
int FUN_00edf040(Stream00edf040 *self, const Request00edf040 *request) /* derived name */
{
    self->file = 0;
    self->words = request->words;
    self->kind = 0;
    self->unknown40c = -1;
    self->extra = 0;
    self->unknown428 = request->unknownc;
    if (request->extra) {
        self->extraBuffer = *request->extra;
        self->extra = &self->extraBuffer;
    }
    const u32 flag = (self->owner->flags >> 15) & 1;
    int result;
    u8 kind;
    if (request->source) {
        Words00edf040 none = {0, 0};
        result = FUN_00f16b10(request->source, -1, 0, none, flag, &self->file);
        kind = 2;
    } else {
        result = FUN_00f16b10(0, 0, self->owner->id, request->words, flag, &self->file);
        kind = 1;
    }
    if (result < 0)
        return result;
    self->kind = kind;
    return 0;
}

/* derived name: closes the stream: the owner's shared count given back,
 * the resource in use let go, and the file, once idle, freed of its buffer
 * and moved to the worker's free files under the lists' lock; returns 0 */
// NONMATCHING: single-unit 96/128, size equal (502): everything is the base's up to the list's insert; the base
// addresses the link's prev through its own register made on both paths (`lea r12, [r12+0x30]` after the
// unlink, `add r12, 0x30` on the other), the build through the file (`[r12+0x30]`), so the unlink's branch is 7
// bytes longer in the base (round 1138B)
// written through ringRemove / ringInsert over Link00edf120 pointers (leaf_00f02010.cpp's) it compiles to the same
// 96/128 (round 1144B)
int FUN_00edf120(Stream00edf040 *self) /* derived name */
{
    if (Shared00edf120 *shared = self->owner->shared) {
        sndxReadUnlock(&shared->readers);
        self->owner->shared = 0;
    }
    if (self->unknown40c >= 0) {
        FUN_00efe640(self->unknown40c, 0);
        self->unknown40c = -1;
    }
    if (File00edf120 *file = self->file) {
        while (file->state < 3)
            sceKernelUsleep(1000);
        if (file->buffer) {
            D_57ad998(file->buffer);
            file->buffer = 0;
        }
        sndxSpinLock(&D_5ace488->lock);
        Link00edf120 &link = file->link;
        Link00edf120 *next = link.next;
        if (next != &link) {
            next->prev = link.prev;
            link.prev->next = next;
            link.prev = &link;
            link.next = &link;
        }
        Worker05ace488 *worker = D_5ace488;
        link.next = worker->freeFiles.next;
        link.prev = &worker->freeFiles;
        link.next->prev = &link;
        link.prev->next = &link;
        sndxSpinUnlock(&worker->lock);
        self->file = 0;
    }
    return 0;
}
