/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_player.h"
#include "tlg_sndx_stream.h"
#include "tlg_types.h"

extern const char D_15c2f3e[]; /* "Failed to load dynamic stream resource (%d)" */
extern const char D_15c2f6a[]; /* "Failed to register dynamic stream resource (%d)" */

void FUN_00edf760(int code, int, int line, const char *format, ...); /* derived name */
int FUN_00efd2a0(void *data, const char *name, u64 unknown2);        /* derived name */
int FUN_00efab60(u32 id, Object00efb0a0 **object);                   /* derived name */
int FUN_00edc860(Player00edd500 *player);                            /* derived name */
int FUN_00edbff0(Player00edd500 *parent, Owner00edd500 *owner, const PlayerSetupHead00edbff0 *setup,
                 Player00edd500 **out); /* derived name */
int sceSndxResourceSetUserData(u32 handle, void *userData);

/* derived name: a step of the stream: once its file is read the resource is
 * registered and played by a player of its own, the stream's child; the
 * stream stops once that player and the resource's other users are gone.
 * Returns 0 */
// NONMATCHING: in the module of src/game/sndx/ 265 of 268 instructions, 107 in place, 202 aligned, 1059 of 1074 bytes
// (round 2816E). Left: the base keeps the resource's entry (0xedf5e8, rbp-0x40) apart from the setup (0xedf6c0,
// rbp-0x78), the build lays one over the other; the base loads the object's users before it compares them (0xedf553);
// the base sets the resource call's -3 once ahead of both loops (0xedf5a2), the build inside each
int FUN_00edf320(Stream00edf040 *self) /* derived name */
{
    if (self->player.parameters.unknown28 & 0x40) {
        if (File00edf120 *file = self->file) {
            sndxSpinLock(&D_5ace488->lock);
            if (file->state == 1) {
                linkRemove(&file->link);
                linkInsert(&D_5ace488->freeFiles, &file->link);
                file->state = 3;
            }
            sndxSpinUnlock(&D_5ace488->lock);
        }
        self->kind = 3;
    }
    switch (self->kind) {
    case 1:
        if (self->file && self->file->state < 3)
            break;
        self->kind = 2;
    case 2: {
        Object00efb0a0 *object = 0;
        int result = -6;
        if (self->file->state >= 3)
            result = self->file->result;
        if (result < 0) {
            FUN_00edf760(result, 0, 265, D_15c2f3e, result);
        } else {
            result = FUN_00efd2a0(self->file->data, self->words.name,
                                  self->file->unknown50 + self->words.word8);
            self->resource = result;
            if (result < 0) {
                FUN_00edf760(result, 0, 277, D_15c2f6a, result);
            } else {
                if (FUN_00efab60(result, &object) >= 0)
                    self->player.owner->object = object;
                sceSndxResourceSetUserData(self->resource, self->player.owner->userData);
                RequestSetup00edf320 setup;
                setup.size = sizeof(setup);
                setup.id = self->resource;
                setup.unknown10 = 0xffffffff;
                setup.unknown14 = self->player.unknownb0;
                setup.kind = 0x80;
                setup.flags = self->player.flags;
                setup.unknown18 = 0;
                setup.range = self->range;
                setup.fade = self->fade;
                setup.request = 0;
                FUN_00edbff0(&self->player, self->player.owner, &setup, 0);
                if (Player00edd500 *child = self->player.children.prev->player)
                    child->parameters.unknown28 = self->player.parameters.unknown28;
            }
        }
        self->kind = 3;
    }
    case 3:
        if (!self->player.children.prev->player && (!self->file || self->file->state >= 3)) {
            Object00efb0a0 *object = self->player.owner->object;
            if (!object || object->users <= 1)
                FUN_00edc860(&self->player);
        }
        break;
    }
    return 0;
}
