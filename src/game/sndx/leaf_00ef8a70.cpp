/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_record05a8e170.h"

/* derived names: a voice's sample data, reached through its bank */
struct Bank00ef8a70 { /* derived name */
    u8 unknown0[0x20];
    u8 *data; /* +0x20 */
};

struct Voice00ef8a70 { /* derived name */
    u8 unknown0[0xa0];
    Bank00ef8a70 *bank; /* +0xa0 */
    u8 unknowna8[0x4fc];
    s32 rate; /* +0x5a4 */
    u8 unknown5a8[0x20];
    u32 start;  /* +0x5c8: the sample the voice started at */
    u32 length; /* +0x5cc */
    u8 unknown5d0[0x4];
    s32 loopStart; /* +0x5d4 */
    s32 loopEnd;   /* +0x5d8 */
    u8 unknown5dc[0x64];
    u64 offset;   /* +0x640: the sample data's offset in the bank, 0 for none */
    u16 channels; /* +0x648 */
};

/* derived names: what a stream request asks for */
struct Request00ef8a70 { /* derived name */
    void *buffer;        /* +0x0 */
    s32 size;            /* +0x8 */
    s32 frequency;       /* +0xc */
    u8 state[0x10];      /* +0x10 */
};

/* derived names: where the voice reads, handed to FUN_00ef3e20 */
struct Cursor00ef8a70 { /* derived name */
    u8 *data;           /* +0x0 */
    u32 channels;       /* +0x8 */
    u32 length;         /* +0xc */
    s32 loopStart;      /* +0x10 */
    s32 loopEnd;        /* +0x14 */
    s32 step;           /* +0x18 */
    u32 start;          /* +0x1c */
    u32 position;       /* +0x20 */
};

int FUN_00ef3e20(Cursor00ef8a70 *cursor, void *buffer, s32 size, u8 *state); /* derived name */

/* derived name: a voice's stream callback: for a read (event 1) the cursor
 * is built from the voice (the loop kept only when it is not empty, the
 * position from the runtime's sample count wrapped into the loop or held at
 * the end) and the samples are read into the request; other events do
 * nothing */
// NONMATCHING: the loop is rotated with its own guard (`cmp pos, end; jb`, then `jae` back) where
// the base tail-merges one `cmp end, pos; jbe` for both, and the registers from the sample count on
int FUN_00ef8a70(Voice00ef8a70 *voice, void *, void *, int event,
                 Request00ef8a70 *request) /* derived name */
{
    if (event != 1)
        return 0;

    Cursor00ef8a70 cursor;
    const u32 now = D_5a8e170->now;
    cursor.data = voice->offset ? voice->bank->data + voice->offset : 0;
    cursor.channels = voice->channels;
    cursor.length = voice->length;
    const s32 loopStart = voice->loopStart;
    const s32 loopEnd = voice->loopEnd;
    if (loopStart < loopEnd) {
        cursor.loopStart = loopStart;
        cursor.loopEnd = loopEnd;
    } else {
        cursor.loopStart = 0;
        cursor.loopEnd = 0;
    }
    cursor.step = request->frequency * voice->rate / 1000;
    cursor.start = voice->start;
    u32 position = now + voice->start;
    if (loopStart == loopEnd) {
        if (position >= voice->length)
            position = voice->length;
    } else {
        while (static_cast<u32>(loopEnd) <= position)
            position = position - loopEnd + loopStart;
    }
    cursor.position = position;
    return FUN_00ef3e20(&cursor, request->buffer, request->size, request->state);
}
