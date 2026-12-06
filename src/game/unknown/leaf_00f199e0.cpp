/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_sndx_lock.h"
#include "tlg_types.h"

/* derived names: an open sound file of the sndxs_file layer (the log of 0xf19900 names
 * sndxs_file_instance.c): 0x4d0 bytes, its handle first, a count of users at +0xc whose top
 * bit marks it closing, and a byte at +0x448 set while it is open */
struct SndxsFile00f199e0 { /* derived name */
    /* +0x0. volatile: a closed file's place is given to another handle by other threads, and
     * the value is read once into a register after the place is taken (0xf19a79) */
    volatile u32 handle;
    u8 unknown4[0x8];
    s32 users; /* +0xc */
    u8 unknown10[0x438];
    u8 open; /* +0x448 */
    u8 unknown449[0x87];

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

int FUN_00f19900(int code, const char *function, int line, const char *format, ...);

/* derived name: the open file of a handle with one user more, null when the handle names none
 * (logged for the API function `function`), when the file is closing or not open */
SndxsFile00f199e0 *FUN_00f199e0(u32 handle, const char *function) /* derived name */
{
    const int slot = D_5ace490.slotOf(handle);
    if (slot < 0) {
        if (function)
            FUN_00f19900(-9, function, 292, "sceSndxsFile%s() unknown handle (%d)\n", function,
                         handle);
        return 0;
    }
    SndxsFile00f199e0 *file = &D_5ace490.files[slot];
    if (!file->acquire())
        return 0;
    if (file->handle != handle) {
        file->release();
        return 0;
    }
    if (!file->open) {
        file->release();
        return 0;
    }
    return file;
}
