/* src/include/tlg_sndxs_file.h: the open sound files of the sndxs_file layer
 * (game region; the log of 0xf19900 names sndxs_file_instance.c). Every name
 * here is derived. */
#ifndef TLG_SNDXS_FILE_H
#define TLG_SNDXS_FILE_H

#include "tlg_sce_kernel.h"
#include "tlg_sndx_lock.h"
#include "tlg_types.h"

/* derived names: a link of the files' lists: the next and previous links */
struct SndxsFileLink {   /* derived name */
    SndxsFileLink *next; /* +0x0 */
    SndxsFileLink *prev; /* +0x8 */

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
    s32 users;          /* +0xc */
    SndxsFileLink link; /* +0x10: on the free files' list once closed (FUN_00f19dd0) */
    u8 unknown20[0x8];
    s32 lock; /* +0x28: a spin lock over the byte counts at +0x4a0 */
    u8 unknown2c[0x41c];
    u8 open; /* +0x448 */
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

SndxsFile00f199e0 *FUN_00f199e0(u32 handle, const char *function); /* derived name */

#endif
