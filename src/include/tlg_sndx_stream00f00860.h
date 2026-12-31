#ifndef TLG_SNDX_STREAM00F00860_H
#define TLG_SNDX_STREAM00F00860_H

#include "tlg_sndx_settings05a8e0e0.h"
#include "tlg_sndx_slot.h"
#include "tlg_types.h"

/* A stream of the sound runtime (leaf_00f00860.cpp): a program writes bytes into it, a player
 * reads them (FUN_00ee10d0 a track's MIDI messages). */

/* derived names: an entry of a stream's ring of requests (FUN_00f01a70's
 * Request00f01a70), 32 bytes: how many times it is to be played and its size */
struct Request00f01cb0 { /* derived name */
    u8 repeats;          /* +0x0 */
    u64 size;            /* +0x8 */
    u64 unknown10;       /* +0x10 */
    u64 unknown18;       /* +0x18 */
};

/* derived names: an entry of a stream's ring of marks, 48 bytes, filled in
 * by FUN_00f00950: set, then the values it is given */
struct Mark00f01930 { /* derived name */
    u8 set;           /* +0x0: 1 once filled in */
    u8 unknown1;      /* +0x1 */
    u64 unknown8;     /* +0x8 */
    u64 unknown10;    /* +0x10 */
    u64 unknown18;    /* +0x18: the place it marks */
    u64 unknown20;    /* +0x20 */
    u64 unknown28;    /* +0x28 */
};

/* derived names: the callbacks a stream is given, each called with the
 * stream's id and its two words at +0xd0 and +0xd8 (FUN_00f00600) */
struct Callbacks00f00600 { /* derived name */
    u8 unknown0[0x8];
    void (*close)(int id, void *unknownd0, void *unknownd8); /* +0x8 */
    u8 unknown10[0x10];
    void (*stop)(int id, void *unknownd0, void *unknownd8); /* +0x20 */
};

/* derived names: what a stream holds at +0x30, its count of readers at +0x14 */
struct Owner00f00600 { /* derived name */
    u8 unknown0[0x14];
    s32 readers; /* +0x14 */
};

/* derived names: a stream with a lock word at +0x18 (sndxSpinLock's): a ring
 * of blocks written at one place and read at another, and a ring of
 * requests; a link of the runtime's ring of streams first */
struct Object00f00860 { /* derived name */
    Link05a8e0e0 link;  /* +0x0 */
    s32 lock;           /* +0x18 */
    u8 unknown1c[0x4];
    u64 unknown20; /* +0x20 */
    int id;        /* +0x28: what the callbacks are given */
    u8 unknown2c[0x4];
    Owner00f00600 *owner; /* +0x30 */
    u8 written;           /* +0x38: set once bytes have been written */
    u8 stopped;           /* +0x39: set once the stop callback has run */
    u8 unknown3a;         /* +0x3a */
    u8 unknown3b;
    s32 result;           /* +0x3c: negative once it has failed (0xef6736) */
    u64 alignment;        /* +0x40: of a block's bytes (0xef6a60) */
    u64 unknown48;        /* +0x48 */
    Slot00f004c0 *blocks; /* +0x50 */
    u8 blockCount;        /* +0x58 */
    u8 writeBlock;        /* +0x59 */
    u8 readBlock;         /* +0x5a */
    u8 unknown5b[0x5];
    u64 writeOffset;           /* +0x60: in the block written */
    u64 readOffset;            /* +0x68: in the block read */
    u64 queued;                /* +0x70 */
    u64 capacity;              /* +0x78 */
    u64 unknown80;             /* +0x80 */
    u64 unknown88;             /* +0x88 */
    u64 unknown90;             /* +0x90 */
    u64 limit;                 /* +0x98: the most it queues */
    Request00f01cb0 *requests; /* +0xa0 */
    u8 requestCount;           /* +0xa8 */
    u8 requestPlayed;          /* +0xa9: the times the request read has been played */
    u8 requestWrite;           /* +0xaa: derived name: the request filled in next (0xf01b12) */
    u8 requestRead;            /* +0xab: the request read */
    u32 requestOffset;         /* +0xac: the place in the request read */
    Mark00f01930 *marks;       /* +0xb0 */
    u8 markCount;              /* +0xb8: the marks held */
    u8 unknownb9;
    u8 markWrite; /* +0xba: the mark filled in next */
    u8 mark;      /* +0xbb: the mark FUN_00f01930 compares */
    u8 unknownbc[0x4];
    u64 unknownc0; /* +0xc0 */
    int unknownc8; /* +0xc8: while it is set a stream given back waits for its data */
    u8 unknowncc[0x4];
    void *unknownd0; /* +0xd0 */
    void *unknownd8; /* +0xd8 */
    u8 unknowne0[0x8];
    Callbacks00f00600 *callbacks; /* +0xe8 */

    /* derived name: the request held last, when there is one (0xf01a87 to 0xf01a9f) */
    Request00f01cb0 *lastRequest() /* derived name */
    {
        if (requestCount == 0)
            return 0;
        return &requests[(requestWrite + D_5a8e0e0->ringSize - 1) % D_5a8e0e0->ringSize];
    }

    /* derived name: the request read, when there is one */
    Request00f01cb0 *request() /* derived name */
    {
        return requestCount ? &requests[requestRead] : 0;
    }
};

/* derived name: what FUN_00f01b30 fills in (0x40 bytes): the stream as its
 * reader finds it some bytes ahead of the read place */
struct State00f00ae0 { /* derived name */
    u8 drained;        /* +0x0: nothing queued, the stream idle and its +0x3a set */
    u8 ended;          /* +0x1: nothing to read, the stream idle and its +0x3a set */
    u8 unknown2[0x6];  /* +0x2 */
    u8 *data;          /* +0x8: the place read */
    u64 queued;        /* +0x10: what is queued past the place */
    u64 room;          /* +0x18: the bytes readable in one run there */
    u32 requestOffset; /* +0x20: the place in the request read */
    u64 requestSize;   /* +0x28: the request read's size */
    u64 unknown30;     /* +0x30: the request's +0x10 */
    u64 unknown38;     /* +0x38: the request's +0x18 */
};

/* derived name: the smaller of two counts */
static inline u32 smaller(u32 a, u32 b)
{
    return a < b ? a : b;
}

void FUN_00f01b30(Object00f00860 *object, u32 ahead, State00f00ae0 *state); /* derived name */
int FUN_00f00ae0(Object00f00860 *object, u64 *value);                       /* derived name */
void FUN_00f00cf0(Object00f00860 *object, u64 count);                       /* derived name */
void FUN_00f00e10(Object00f00860 *object, u8 *destination, u64 count);      /* derived name */
void peekStream(Object00f00860 *object, u8 *destination, u64 count);        /* derived name */

/* derived name: a request of `size` bytes held by the stream (0xef6d53, 0xf0154c, 0xf017ab) */
void FUN_00f01a70(Object00f00860 *object, u64 size, u64 unknown10,
                  u64 unknown18); /* derived name */

#endif
