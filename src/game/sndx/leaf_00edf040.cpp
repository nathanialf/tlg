/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_sce_kernel.h"
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_stream.h"

/* derived names: what a stream is opened from: a source (+0x28) or, with
 * none, the two words at +0x30 under the owner's id; 16 bytes to keep
 * (+0x20, none for 0) and a float (+0xc) */
struct Request00edf040 { /* derived name */
    u8 unknown0[0xc];
    f32 fade; /* +0xc */
    u8 unknown10[0x10];
    const Range00ee0d50 *range; /* +0x20 */
    void *source;               /* +0x28 */
    Words00edf040 words;        /* +0x30 */
};

/* the release hook (leaf_00ed1a20.cpp) */
extern void (*D_57ad998)(void *pointer);

int FUN_00efe640(u32 id, int now); /* derived name */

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
    self->resource = -1;
    self->range = 0;
    self->fade = request->fade;
    if (request->range) {
        self->rangeBuffer = *request->range;
        self->range = &self->rangeBuffer;
    }
    const u32 flag = (self->player.owner->flags >> 15) & 1;
    int result;
    u8 kind;
    if (request->source) {
        Words00edf040 none = {0, 0};
        result = FUN_00f16b10(request->source, -1, 0, none, flag, &self->file);
        kind = 2;
    } else {
        result = FUN_00f16b10(0, 0, self->player.owner->id, request->words, flag, &self->file);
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
    if (Object00efb0a0 *object = self->player.owner->object) {
        sndxReadUnlock(&object->users);
        self->player.owner->object = 0;
    }
    if (self->resource >= 0) {
        FUN_00efe640(self->resource, 0);
        self->resource = -1;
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
