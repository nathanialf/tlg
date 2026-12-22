/* src/include/tlg_game_object00e5b7e0.h: the file system class whose vtable
 * is at 0x16bdb40 (game region; docs/TARGETS.md; its functions in
 * leaf_00e5b7e0.cpp). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00E5B7E0_H
#define TLG_GAME_OBJECT00E5B7E0_H

#include "tlg_game_mutex.h"
#include "tlg_libc.h"

union FileHandle00e5b7e0 /* derived name */
{
    FILE *file; /* the stream, while the handle is in use */
    u32 next;   /* the next free handle's index, while it is free */
};

/* derived names: the class's 32 handles and their free list under a
 * recursive lock (+0x8 to +0x128 of the object): the count in use, the first
 * free handle's index (0xffffffff with none), the handles, the lock. A handle
 * is given back by its index, the list's head stored in it (slot 4,
 * 0xe5bb40, and slot 3 when its file does not open). */
struct HandlePool00e5b7e0 /* derived name */
{
    /* the first free handle taken off the list, null with none (slot 3) */
    FileHandle00e5b7e0 *acquire()
    {
        lock.lock();
        if (firstFree == 0xffffffff) {
            lock.unlock();
            return 0;
        }
        const u32 index = firstFree;
        firstFree = handles[index].next;
        ++used;
        lock.unlock();
        return &handles[index];
    }

    /* the entry's address is formed before the list's head is read (slot 4: the
     * index's mask at 0xe5bb92, the head at 0xe5bb9c; slot 3: 0xe5bad9, 0xe5bae3) */
    void release(FileHandle00e5b7e0 *handle)
    {
        lock.lock();
        const u32 index = u32(handle - handles);
        FileHandle00e5b7e0 &entry = handles[index];
        entry.next = firstFree;
        firstFree = index;
        --used;
        lock.unlock();
    }

    int used;                       /* +0x0 */
    u32 firstFree;                  /* +0x4 */
    FileHandle00e5b7e0 handles[32]; /* +0x8 */
    Mutex013847e0 lock;             /* +0x108 */
};

/* derived names: 0x20 bytes slot 9 fills for a handle from fstat, cleared
 * by slot 9 and slot 12 when there is no status (one 32-byte store) */
struct Record00e5b7e0 {
    time_t changed;  /* +0x0: the status change time (st_ctim) */
    time_t accessed; /* +0x8: st_atim */
    time_t modified; /* +0x10: st_mtim */
    int access;      /* +0x18: 1 the owner may read, 2 write */
};

class Object00e5b7e0 /* derived name */
{
  public:
    virtual ~Object00e5b7e0();
    virtual void *slot2(const char *path, u32 *size);              /* derived name */
    virtual FileHandle00e5b7e0 *slot3(const char *path, int mode); /* derived name */
    virtual void slot4(FileHandle00e5b7e0 *handle);                /* derived name */
    virtual void slot5(const char *path);                          /* derived name */
    virtual void slot6();                                          /* derived name; not traced */
    virtual long slot7(FileHandle00e5b7e0 *handle);                /* derived name */
    virtual long slot8(const char *path);                          /* derived name */
    virtual int slot9(FileHandle00e5b7e0 *handle, Record00e5b7e0 *record); /* derived name */
    virtual int slot12(const char *path, Record00e5b7e0 *record);          /* derived name */
    virtual void slot13();                /* derived name; not traced */
    virtual int slot14(const char *path); /* derived name */
    /* the two entries between slot 14 and slot 15 (0xe5be50, 0xe5be70), not
     * traced as members: slot 12 is the vtable's entry at +0x50 (the call
     * at 0x8d5dcf) */
    virtual void slot14a(); /* derived name; not traced */
    virtual void slot14b(); /* derived name; not traced */
    virtual int slot15(FileHandle00e5b7e0 *handle, unsigned offset, void *buffer,
                       size_t size);                                 /* derived name */
    virtual void slot16();                                           /* derived name; not traced */
    virtual void slot17();                                           /* derived name; not traced */
    virtual void slot18();                                           /* derived name; not traced */
    virtual int slot19(const char *destination, const char *source); /* derived name */
    virtual void slot20();                                           /* derived name; not traced */
    virtual int slot21(const char *path, int flags);                 /* derived name */

  private:
    HandlePool00e5b7e0 handles; /* +0x8 */
};

#endif
