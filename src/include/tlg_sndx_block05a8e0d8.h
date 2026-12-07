/* src/include/tlg_sndx_block05a8e0d8.h: the sound runtime's block at
 * 0x5a8e0d8 (game region, the sndx runtime at 0xec18b0 to 0xf15220;
 * docs/TARGETS.md): the resources of the runtime ("maxResources" of them),
 * a list of entries read under a count of readers; the pointer itself is
 * a static of the unit that holds its functions (leaf_00efa740.cpp). Every
 * name here is derived. */
#ifndef TLG_SNDX_BLOCK05A8E0D8_H
#define TLG_SNDX_BLOCK05A8E0D8_H

#include "tlg_sndx_lock.h"
#include "tlg_types.h"

struct Entry05a8e0d8;

/* an item of an object's group, 0x20 bytes */
struct Item00efac60 { /* derived name */
    u8 unknown0[0x4];
    u32 key; /* +0x4: what FUN_00efac60 finds it by */
    u8 unknown8[0x18];
};

/* a request an object takes from another resource, 0x20 bytes */
struct External00efbf40 { /* derived name */
    u8 unknown0[0x4];
    s32 nameOffset; /* +0x4: its name, an offset from this field (0: no name) */
    u8 unknown8[0x18];
};

/* derived names: the object a registered resource holds (an entry's +0xa0;
 * an instance points to it at +0x38: FUN_00ed8280 passes it to FUN_00efb0a0
 * at 0xed838f, then reads its +0x20), held by a count of users at +0x14 and
 * read under a count of readers at +0x18 */
/* derived names: a part of an object's resource that holds named entries,
 * 0x30 bytes each: their count and the first one's place, an offset from its
 * own field (0: none); an entry's name is placed the same way. What the
 * entries are is not traced. */
struct SectionEntry00efb8e0 { /* derived name */
    u8 unknown0[0x4];
    s32 nameOffset; /* +0x4: its name, an offset from this field (0: no name) */
    u8 unknown8[0x28];
};

struct Section00efb8e0 { /* derived name */
    u8 unknown0[0x14];
    u32 count;       /* +0x14 */
    s32 firstOffset; /* +0x18 */
};

struct Object00efb0a0 { /* derived name */
    /* +0x0: a second resource's entry (FUN_00f0d490 reads its state as the
     * handle's) */
    const Entry05a8e0d8 *unknown0;
    /* +0x8: the resource's entry; its id is the handle the reports of
     * sndx_variable.c name */
    const Entry05a8e0d8 *handle;
    u8 hasRequests; /* +0x10: FUN_00efbf40 asks it for a request only when set */
    u8 unknown11[0x3];
    s32 users;   /* +0x14: sndxObjectAcquire's */
    s32 readers; /* +0x18: sndxReadLock's */
    u8 unknown1c[0x4];
    s64 base; /* +0x20: what a place in the resource is counted from */
    u8 unknown28[0x18];
    /* its requests' names (in the order of their hashes, as a group's; FUN_00efb180
     * finds a request's place by name) */
    void *requestNames;   /* +0x40 */
    u32 requestNameCount; /* +0x48 */
    u8 unknown4c[0x4];
    s32 *requests;    /* +0x50: each request's place, an offset from its own slot (0: none) */
    u32 requestCount; /* +0x58 */
    u8 unknown5c[0x54];
    Section00efb8e0 *section; /* +0xb0: named entries FUN_00efb8e0 finds by name */
    /* its items in two groups: each group's names (FUN_00eff460 finds an
     * item's place by name) and its items in the order of their keys */
    void *groupNames[2];         /* +0xb8 */
    u32 groupNameCount[2];       /* +0xc8 */
    Item00efac60 *groupItems[2]; /* +0xd0 */
    s32 groupItemCount[2];       /* +0xe0 */
    u8 unknowne8[0x8];
    /* its crossfades in two groups, as its items: each group's names and its
     * crossfades' places in the order of their keys, each an offset from its
     * own slot (0: none) */
    void *xfadeNames[2];   /* +0xf0 */
    u32 xfadeNameCount[2]; /* +0x100 */
    s32 *xfades[2];        /* +0x108 */
    s32 xfadeCount[2];     /* +0x118 */
    u8 unknown120[0x8];
    External00efbf40 *externals; /* +0x128: the requests it takes from other resources */
    u32 externalCount;           /* +0x130 */
};

/* a place in a ring of entries; the ring's own head has no entry */
struct Link05a8e0d8 {     /* derived name */
    Link05a8e0d8 *next;   /* +0x0 */
    Link05a8e0d8 *prev;   /* +0x8 */
    Entry05a8e0d8 *entry; /* +0x10 */
};

struct Entry05a8e0d8 { /* derived name */
    u32 id;            /* +0x0: -1 while free */
    s32 lock;          /* +0x4 */
    u32 index;         /* +0x8: its place in the table */
    /* +0xc: its users, the top bit set while it is free or let go
     * (sndxResourceAcquire takes a place while the count is not negative;
     * sndxResourceRelease gives it back) */
    s32 users;
    Link05a8e0d8 link; /* +0x10 */
    u8 unknown28[0x4];
    s32 state; /* +0x2c: 1 once it is registered (FUN_00eff2a0's "unregistering handle") */
    u8 unknown30[0x70];
    Object00efb0a0 *object; /* +0xa0: what the resource holds once it is registered */
    u8 unknowna8[0x258];
};

/* derived name: a resource's entry is being unregistered */
inline bool entryUnregistering(const Entry05a8e0d8 *entry) /* derived name */
{
    return entry && entry->state == 2;
}

/* 0x60 bytes, taken zeroed from a linear allocator by FUN_00efa740 */
struct Block05a8e0d8 { /* derived name */
    u8 unknown0[0x8];
    s32 readers; /* +0x8: sndxReadLock's */
    u8 unknownc[0x4];
    Link05a8e0d8 used;      /* +0x10 */
    Link05a8e0d8 free;      /* +0x28 */
    u32 firstId;            /* +0x40 */
    u32 endId;              /* +0x44: firstId and the capacity */
    u32 indexMask;          /* +0x48 */
    u32 indexBits;          /* +0x4c */
    Entry05a8e0d8 *entries; /* +0x50 */
    u32 capacity;           /* +0x58: the most entries it holds */
    u8 unknown5c[0x4];
};

/* one user more of `entry`, false when it is free or let go (the count
 * negative); the value read and the one written are volatile as in
 * sndxStepCallers (0xeff300) */
inline bool sndxResourceAcquire(Entry05a8e0d8 *entry) /* derived name */
{
    /* volatile: the count other threads change, as read (see above) */
    volatile s32 current;
    /* volatile: the value to exchange it for (see above) */
    volatile s32 next;
    do {
        const s32 count = entry->users;
        current = count;
        if (count < 0)
            return false;
        next = current + 1;
    } while (sndxCompareAndSwap(&entry->users, current, next) != current);
    return true;
}

/* one user less of `entry`, its top bit kept; volatile as above (one load
 * per mention: 0xeff380, 0xeff400) */
inline void sndxResourceRelease(Entry05a8e0d8 *entry) /* derived name */
{
    /* volatile: the count other threads change, as read (see above) */
    volatile s32 current;
    /* volatile: the value to exchange it for (see above) */
    volatile s32 next;
    do {
        current = entry->users;
        next = (current & 0x80000000) | ((current & 0x7fffffff) - 1);
    } while (sndxCompareAndSwap(&entry->users, current, next) != current);
}

/* one user more of `object`; volatile as above (0xefabc0) */
inline void sndxObjectAcquire(Object00efb0a0 *object) /* derived name */
{
    /* volatile: the count other threads change, as read (see above) */
    volatile s32 current;
    /* volatile: the value to exchange it for (see above) */
    volatile s32 next;
    do {
        current = object->users;
        next = current + 1;
    } while (sndxCompareAndSwap(&object->users, current, next) != current);
}

/* one reader less of `object`, when there is one (FUN_00efb0a0's reverse,
 * inline at every site: 0xefadc3, 0xefc911) */
inline void sndxObjectReadUnlock(Object00efb0a0 *object) /* derived name */
{
    if (object)
        sndxReadUnlock(&object->readers);
}

/* one user less of `object`, when there is one (0xefadf7, 0xefc140) */
inline void sndxObjectRelease(Object00efb0a0 *object) /* derived name */
{
    if (object)
        sndxReadUnlock(&object->users);
}

/* derived name: the item of the object's group with the key */
static inline Item00efac60 *itemByKey(Object00efb0a0 *object, u32 group, u32 key) /* derived name */
{
    int high = object->groupItemCount[group] - 1;
    int low = 0;
    while (low <= high) {
        const int middle = (low + high) >> 1;
        Item00efac60 *item = &object->groupItems[group][middle];
        if (item->key > key)
            high = middle - 1;
        else if (item->key < key)
            low = middle + 1;
        else
            return item;
    }
    return 0;
}

#endif
