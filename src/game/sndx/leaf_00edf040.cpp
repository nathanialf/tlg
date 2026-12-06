/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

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

struct Owner00edf040 { /* derived name */
    u32 id;
    u8 unknown4[0xcc];
    u32 flags; /* +0xd0: bit 15 passed on */
};

struct Stream00edf040 { /* derived name */
    Owner00edf040 *owner;
    u8 unknown8[0x3e8];
    u64 handle;          /* +0x3f0: what the open writes */
    Words00edf040 words; /* +0x3f8 */
    u8 kind;             /* +0x408: 1 opened from the words, 2 from the source */
    u8 unknown409[3];
    int unknown40c;            /* +0x40c */
    Words00edf040 *extra;      /* +0x410: points at extraBuffer, or 0 */
    Words00edf040 extraBuffer; /* +0x418 */
    int unknown428;            /* +0x428 */
};

int FUN_00f16b10(void *source, s64 unknown1, u32 id, Words00edf040 words, u32 flag,
                 u64 *handle); /* derived name; not traced */

/* derived name: sets the stream up from the request and opens it (from the
 * source when the request has one, else from its words); the open's error,
 * else 0 with the kind set */
int FUN_00edf040(Stream00edf040 *self, const Request00edf040 *request) /* derived name */
{
    self->handle = 0;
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
        result = FUN_00f16b10(request->source, -1, 0, none, flag, &self->handle);
        kind = 2;
    } else {
        result = FUN_00f16b10(0, 0, self->owner->id, request->words, flag, &self->handle);
        kind = 1;
    }
    if (result < 0)
        return result;
    self->kind = kind;
    return 0;
}
