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

/* a value of an item with its name, 8 bytes */
struct ItemValue00efac60 { /* derived name */
    s32 nameOffset;        /* +0x0: its name, an offset from this field (0: no name) */
    f32 value;             /* +0x4: stored as it is (FUN_00f0ab60) */
};

/* the named values of an item (FUN_00f0ab60 finds a value by its name,
 * FUN_00f0b180 hands them over) */
struct ItemValues00efac60 { /* derived name */
    u8 unknown0[0x4];
    u32 count;                  /* +0x4 */
    ItemValue00efac60 values[]; /* +0x8 */
};

/* an item of an object's group, 0x20 bytes: a variable of the resource
 * (sndx_variable.c), its value read and written as a float (FUN_00f0ab60
 * keeps a written one between its +0x18 and +0x1c) */
struct Item00efac60 {   /* derived name */
    u32 flags;          /* +0x0: bit 1 (2) set on one FUN_00efce70 does not count among the shown */
    u32 key;            /* +0x4: what FUN_00efac60 finds it by */
    s32 nameOffset;     /* +0x8: its name, an offset from this field (0: no name) */
    s32 unknowncOffset; /* +0xc: a second text, placed as the name */
    s32 valuesOffset;   /* +0x10: its named values, an offset from this field (0: none) */
    f32 unknown14;      /* +0x14: the value read where none was written (FUN_00f0b180) */
    f32 unknown18;      /* +0x18: the least value written (FUN_00f0ab60) */
    f32 unknown1c;      /* +0x1c: the greatest */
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
    /* +0x14: sndxObjectAcquire's. volatile: other threads change it, and FUN_00edf320 loads it
     * before it compares it (0xedf553), as it does its file's state */
    volatile s32 users;
    s32 readers; /* +0x18: sndxReadLock's */
    u8 unknown1c[0x4];
    const u8 *base; /* +0x20: its data, what a place in the resource is counted from */
    u8 unknown28[0x18];
    /* its requests' names (in the order of their hashes, as a group's; FUN_00efb180
     * finds a request's place by name) */
    void *requestNames;   /* +0x40 */
    u32 requestNameCount; /* +0x48 */
    u8 unknown4c[0x4];
    s32 *requests;    /* +0x50: each request's place, an offset from its own slot (0: none) */
    u32 requestCount; /* +0x58 */
    u8 unknown5c[0x14];
    s32 *sequences;    /* +0x70: each sequence's place, an offset from its own slot (0: none) */
    u32 sequenceCount; /* +0x78 */
    u8 unknown7c[0x4];
    s32 *transitions;    /* +0x80: each transition's place, an offset from its own slot (0: none) */
    u32 transitionCount; /* +0x88 */
    u8 unknown8c[0x24];
    Section00efb8e0 *section; /* +0xb0: named entries FUN_00efb8e0 finds by name */
    /* its items in two groups: each group's names (FUN_00eff460 finds an
     * item's place by name) and its items in the order of their keys */
    void *groupNames[2];         /* +0xb8 */
    u32 groupNameCount[2];       /* +0xc8 */
    Item00efac60 *groupItems[2]; /* +0xd0 */
    s32 groupItemCount[2];       /* +0xe0 */
    /* +0xe8: how many of each group's items are shown (flag 2 clear: FUN_00efce70
     * walks the group for the shown ones when the two counts differ, 0xefd07b) */
    u32 groupShownCount[2];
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
    u8 unknown134[0x4];
    /* its name: sceSndxResourceGetDebugInfo (FUN_00efc440) tells the name and its
     * length only while this is 2 (0xefc520), "" and 0 else */
    s32 nameState; /* +0x138 */
    u8 unknown13c[0x4];
    char name[0x100]; /* +0x140 */
    u64 nameLength;   /* +0x240 */
    u8 unknown248[0x10];
};

/* a place in a ring of entries; the ring's own head has no entry */
struct Link05a8e0d8 {     /* derived name */
    Link05a8e0d8 *next;   /* +0x0 */
    Link05a8e0d8 *prev;   /* +0x8 */
    Entry05a8e0d8 *entry; /* +0x10 */
};

struct Entry05a8e0d8 { /* derived name */
    /* +0x0: -1 while free. volatile: the lookup walks the table while the
     * runtime's other threads take and free its places (0xeff329: `mov eax,
     * [r10]; cmp eax, r9d`, never folded into the compare) */
    volatile u32 id;
    s32 lock;  /* +0x4 */
    u32 index; /* +0x8: its place in the table */
    /* +0xc: its users, the top bit set while it is free or let go
     * (sndxResourceAcquire takes a place while the count is not negative;
     * sndxResourceRelease gives it back) */
    s32 users;
    Link05a8e0d8 link; /* +0x10 */
    /* +0x28: where its data came from: bit 1 (2) the 0x40 bytes at +0x30,
     * bit 2 (4) the record at +0x70, bit 3 (8) the int at +0x80
     * (sceSndxResourceGetDebugInfo, 0xefc562 to 0xefc5b3) */
    u32 flags;
    s32 state; /* +0x2c: 1 once it is registered (FUN_00eff2a0's "unregistering handle") */
    u8 unknown30[0x40];
    u8 unknown70[0x10];
    s32 unknown80; /* +0x80 */
    u8 unknown84[0x4];
    /* +0x88: sceSndxResourceSetUserData's; a number: its store leaves the entry's own
     * pointer known (0xedf5fc is the one read of it, 0xedf60d and 0xedf614 use it) */
    void *userData;
    u8 unknown90[0x10];
    Object00efb0a0 *object; /* +0xa0: what the resource holds once it is registered */
    Object00efb0a0 own;     /* +0xa8: its own object (the one at +0xa0 may be another's) */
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

/* derived name: the object's request at `index`, null when it has none
 * there */
static inline const u8 *requestAt(Object00efb0a0 *object, u32 index) /* derived name */
{
    if (!object || index >= object->requestCount)
        return 0;
    const s32 *slot = &object->requests[index];
    if (!*slot)
        return 0;
    return reinterpret_cast<const u8 *>(*slot + reinterpret_cast<s64>(slot));
}

/* derived name: what FUN_00eff690 tells of a resource's data */
struct Info00eff690 {     /* derived name */
    const void *unknown0; /* +0x0: the data past its first 0x20 bytes */
    u64 size;             /* +0x8 */
    u64 unknown10;        /* +0x10: the data's +0xc */
    u32 unknown18;        /* +0x18: the "REQD" chunk's +0x4, 0 with none */
    u32 unknown1c;        /* +0x1c: the "BSFX" chunk's +0x14, 0 with none */
    u32 unknown20;        /* +0x20: the "BSFX" chunk's +0x4, 0 with none */
};

/* derived names: what sceSndxResourceGetDebugInfo (FUN_00efc440; the name is the
 * one it reports an invalid handle under, "GetDebugInfo" at 0x15c3ec6) tells of a
 * resource, 0x68 bytes (its callers' frames: 0x88 below the frame pointer to
 * the canary; cleared whole at 0xefc46f) */
struct ResourceInfo00efc440 { /* derived name */
    const u8 *base;           /* +0x0: the object's */
    const char *name;         /* +0x8: "" when the object has none */
    u64 nameLength;           /* +0x10 */
    u32 flags;                /* +0x18: the entry's */
    s32 users;                /* +0x1c: the object's, as read */
    Info00eff690 data;        /* +0x20 */
    const void *unknown48;    /* +0x48: the entry's record at +0x70 */
    /* +0x50: the id of the resource that the held object belongs to, -1
     * when that is this one (it has no buss FX patch of its own) */
    s32 unknown50;
    s32 unknown54; /* +0x54: the id of the held object's second resource, -1 for its own */
    /* +0x58: which of the entry's sources its data came from (2, 4 or 8:
     * the entry's flags), and at +0x60 that source: the bytes at the
     * entry's +0x30, its record at +0x70, or the int at its +0x80 */
    u32 source;
    /* +0x5c: not read or written but by the clear. The record holds an
     * array somewhere: its callers' frames keep it next to the canary, above
     * their scalars (0xebfcfb: the lock's slots at -0x8c / -0x90 below the
     * record at -0x88), the place of a local with an array under the stack
     * protector; these unknown bytes are the only ones left for it */
    u8 unknown5c[0x4];

    union {
        const void *memory; /* +0x60: sources 2 and 4 */
        s32 unknown80;      /* +0x60: source 8 */
    };
};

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
