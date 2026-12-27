/* src/include/tlg_sndx_stream.h: a player of the sound runtime that plays a
 * resource read from a file while it runs (game region, the sndx runtime at
 * 0xec18b0 to 0xf15220; docs/TARGETS.md): FUN_00edf040 opens it, FUN_00edf320
 * steps it, FUN_00edf120 closes it. Every name here is derived. */
#ifndef TLG_SNDX_STREAM_H
#define TLG_SNDX_STREAM_H

#include "tlg_sndx_player.h"
#include "tlg_types.h"

/* derived names: where a stream's file is: its name, which FUN_00edf320
 * registers the resource by, and a word added to the file's own +0x50; passed
 * by value (in rcx and r8) */
struct Words00edf040 { /* derived name */
    const char *name;
    u64 word8;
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
    volatile u32 state; /* +0x40: 1 while it waits for the worker, 3 and up once it is idle */
    s32 result;         /* +0x44: negative when the reads failed */
    void *data;         /* +0x48: the resource read */
    u32 unknown50;      /* +0x50: added to the stream's second word */
};

/* derived names: the runtime's worker (0x5ace488, leaf_00f16450.cpp): the
 * list of free files at +0x0 and the lock word of its lists at +0x48 */
struct Worker05ace488 {     /* derived name */
    Link00edf120 freeFiles; /* +0x0 */
    u8 unknown10[0x38];
    s32 lock; /* +0x48 */
};

extern Worker05ace488 *D_5ace488;

/* derived names: the stream's own fields follow the player (FUN_00edf320
 * hands it to FUN_00edc860 and FUN_00edbff0) */
struct Stream00edf040 { /* derived name */
    Player00edd500 player;
    File00edf120 *file;  /* +0x3f0: what the open writes */
    Words00edf040 words; /* +0x3f8 */
    /* +0x408: 1 opened from the words (while its file is read), 2 from the source or with its file
     * read, 3 once its resource plays or cannot */
    u8 kind;
    u8 unknown409[3];
    int resource;               /* +0x40c: the resource's handle, -1 while there is none */
    const Range00ee0d50 *range; /* +0x410: points at rangeBuffer, or 0 */
    Range00ee0d50 rangeBuffer;  /* +0x418 */
    f32 fade;                   /* +0x428: what the resource's player is made with */
};

#endif
