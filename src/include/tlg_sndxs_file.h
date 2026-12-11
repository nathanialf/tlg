/* src/include/tlg_sndxs_file.h: the open sound files of the sndxs_file layer
 * (game region; the log of 0xf19900 names sndxs_file_instance.c). Every name
 * here is derived. */
#ifndef TLG_SNDXS_FILE_H
#define TLG_SNDXS_FILE_H

#include "tlg_sce_kernel.h"
#include "tlg_sndx_lock.h"
#include "tlg_types.h"

/* derived names: a link of the files' lists: the next and previous links */
struct SndxsFile00f199e0;

struct SndxsFileLink {   /* derived name */
    SndxsFileLink *next; /* +0x0 */
    SndxsFileLink *prev; /* +0x8 */
    /* +0x10: the file the link is in, none for a list's own link (the walk of the open files
     * ends on it, 0xf196a6) */
    SndxsFile00f199e0 *file; /* derived name */

    /* taken out of its list, left linked to itself */
    void remove() /* derived name */
    {
        SndxsFileLink *following = next;
        if (following != this) {
            following->prev = prev;
            prev->next = following;
            prev = this;
            next = this;
        }
    }

    /* put first in the list of `head` */
    void insertAfter(SndxsFileLink *head) /* derived name */
    {
        next = head->next;
        prev = head;
        next->prev = this;
        prev->next = this;
    }
};

/* derived names: an open sound file: 0x4d0 bytes, its handle first, a count of users at +0xc
 * whose top bit marks it closing, and a byte at +0x448 set while it is open */
struct SndxsFile00f199e0 { /* derived name */
    /* +0x0. volatile: a closed file's place is given to another handle by other threads, and
     * the value is read once into a register after the place is taken (0xf19a79) */
    volatile u32 handle;
    u8 unknown4[0x8];
    s32 users;           /* +0xc */
    SndxsFileLink link;  /* +0x10: on the free files' list once closed (FUN_00f19dd0) */
    s32 lock;            /* +0x28: a spin lock over the byte counts at +0x4a0 */
    u8 unknown2c[0x404]; /* +0x2c: handed to the open request (FUN_00f19b50) */
    u8 unknown430[0x8];  /* +0x430: handed to the open request */
    u8 unknown438[0x8];  /* +0x438: handed to the open request */
    s32 unknown440;      /* +0x440: copied into the open request */
    u8 unknown444;
    u8 priority;   /* +0x445: which of a worker's three queues takes its requests */
    u8 worker;     /* +0x446: the worker that serves it */
    u8 unknown447; /* +0x447: copied into the open request */
    u8 open;       /* +0x448 */
    u8 unknown449[0x7];
    s32 requests; /* +0x450: the requests under way, the top bit as for users */
    s32 error;    /* +0x454: the last failed request's code */
    u8 unknown458[0x10];
    SceKernelEventFlag event; /* +0x468: set when a request ends */
    u8 unknown470[0x30];
    u64 done;    /* +0x4a0 */
    u64 read;    /* +0x4a8 */
    u64 pending; /* +0x4b0 */
    u8 unknown4b8[0x18];

    /* one user more, unless it is closing (the count negative) */
    bool acquire() /* derived name */
    {
        /* volatile: the count other threads change, as read (tlg_sndx_lock.h) */
        volatile s32 current;
        /* volatile: the value to exchange it for (tlg_sndx_lock.h) */
        volatile s32 next;
        do {
            const s32 count = users;
            current = count;
            if (count < 0)
                return false;
            next = current + 1;
        } while (sndxCompareAndSwap(&users, current, next) != current);
        return true;
    }

    /* the count of users as it is now: read again each time, the program waiting on the other
     * threads to lower it (0xf19eb4) */
    s32 currentUsers() const /* derived name */
    {
        /* volatile: other threads change the count while the closer waits on it */
        return *static_cast<const volatile s32 *>(&users);
    }

    /* the closing bit set, unless it was already (the count negative) */
    bool markClosing() /* derived name */
    {
        /* volatile: the count other threads change, as read (tlg_sndx_lock.h) */
        volatile s32 current;
        /* volatile: the value to exchange it for (tlg_sndx_lock.h) */
        volatile s32 next;
        do {
            const s32 count = users;
            current = count;
            if (count < 0)
                return false;
            next = current | 0x80000000;
        } while (sndxCompareAndSwap(&users, current, next) != current);
        return true;
    }

    /* one user less, the closing bit kept */
    void release() /* derived name */
    {
        /* volatile: the count other threads change, as read (tlg_sndx_lock.h) */
        volatile s32 current;
        /* volatile: the value to exchange it for (tlg_sndx_lock.h) */
        volatile s32 next;
        do {
            current = users;
            next = (current & 0x80000000) | ((current & 0x7fffffff) - 1);
        } while (sndxCompareAndSwap(&users, current, next) != current);
    }
};

/* derived names: a request of a sound file (sndxs_file_request.c), 0x50 bytes: its kind first
 * (3 a read; 1 and 8 end the file when bit 8 of the flags is set), the bytes it moves at +0x38;
 * the rest as FUN_00f19b50 fills it from the file */
struct Request00f19fc0 { /* derived name */
    u8 kind;             /* +0x0 */
    u8 unknown1;         /* +0x1 */
    u8 *unknown8;        /* +0x8 */
    s32 unknown10;       /* +0x10 */
    u32 flags;           /* +0x14: bit 8, the file ends with the request */
    u8 *unknown18;       /* +0x18 */
    u8 *unknown20;       /* +0x20 */
    u64 unknown28;       /* +0x28 */
    u64 unknown30;       /* +0x30 */
    u64 size;            /* +0x38 */
    u64 unknown40;       /* +0x40 */
    u8 *unknown48;       /* +0x48 */
};

/* derived names: a request in a worker's queue, 0x68 bytes: the file, a byte set to 1, the
 * request and what is called when it ends */
struct SndxsCommand00f19b50 { /* derived name */
    SndxsFile00f199e0 *file;  /* +0x0 */
    u8 state;                 /* +0x8 */
    Request00f19fc0 request;  /* +0x10 */
    void (*ended)(SndxsFile00f199e0 *file, const Request00f19fc0 *request, int result); /* +0x60 */
};

/* derived names: one of a worker's three queues: a ring of requests, where the next one goes,
 * how many wait, and the semaphore that counts its free places */
struct SndxsQueue00f19b50 {         /* derived name */
    SndxsCommand00f19b50 *commands; /* +0x0 */
    u32 write;                      /* +0x8 */
    u32 unknownc;
    u32 count; /* +0x10 */
    u32 unknown14;
    SceKernelSema places; /* +0x18 */
};

/* derived names: a worker of the file layer, 0xc8 bytes: the semaphore that wakes it, the mutex
 * over its queues, and the queues by priority */
struct SndxsWorker00f19b50 { /* derived name */
    u8 unknown0[0x50];
    SceKernelSema wake;    /* +0x50 */
    pthread_mutex_t mutex; /* +0x58 */
    u8 unknown60[0x8];
    SndxsQueue00f19b50 queues[3]; /* +0x68 */
};

/* a request of `file` ended with `result` (leaf_00f19fc0.cpp) */
void FUN_00f19fc0(SndxsFile00f199e0 *file, const Request00f19fc0 *request,
                  int result); /* derived name */

/* derived names: the workers, how many there are, the length of a queue's ring and a count of
 * the requests posted */
extern SndxsWorker00f19b50 *D_5ace4f8; /* derived name */
extern u32 D_5ace500;                  /* derived name */
extern u32 D_5ace504;                  /* derived name */
extern s32 D_5ace508;                  /* derived name */

/* derived names: the table of the open files at 0x5ace490: the handles' index bits and the
 * range of indices the table holds */
struct SndxsFiles05ace490 { /* derived name */
    u32 first;              /* +0x0 */
    u32 last;               /* +0x4 */
    u32 mask;               /* +0x8 */
    u8 unknownc[0x3c];
    SndxsFile00f199e0 *files; /* +0x48 */

    int slotOf(u32 handle) const /* derived name */
    {
        const u32 index = handle & mask;
        int slot = index - first;
        if (index > last)
            slot = -1;
        if (index < first)
            slot = -1;
        return slot;
    }
};

extern SndxsFiles05ace490 D_5ace490; /* derived name */

/* derived names: the lock word over the free files' list, and the list */
extern s32 D_5ace4a0;           /* derived name */
extern SndxsFileLink D_5ace4c0; /* derived name */

/* derived names: the open files' list (walked from its last link by FUN_00f195d0) and the
 * count of files there can be */
extern SndxsFileLink D_5ace4a8; /* derived name */
extern u32 D_5ace4e0;           /* derived name */

SndxsFile00f199e0 *FUN_00f199e0(u32 handle, const char *function); /* derived name */

#endif
