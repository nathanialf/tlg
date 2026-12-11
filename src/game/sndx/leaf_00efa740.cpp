/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_game_memory.h"
#include "tlg_game_parameter00f0e220.h"
#include "tlg_libc.h"
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_lock.h"
#include "tlg_types.h"

/* derived name: the runtime's resources, the block of this file (0x5a8e0d8) */
static Block05a8e0d8 *D_5a8e0d8;

/* derived names: the runtime's memory laid out in two passes: the first
 * with no memory only adds up the size, the second hands out blocks from
 * the cursor (each 8-byte aligned, zeroed) */
struct Arena00efa740 { /* derived name */
    u8 unknown0[0x8];
    u64 cursor;    /* +0x8: 0 while only measuring */
    u64 size;      /* +0x10 */
    u64 alignment; /* +0x18 */
};

/* derived name: the ids the runtime gives its resources */
struct Ids00efa740 { /* derived name */
    u32 indexBits;   /* +0x0 */
    u32 next;        /* +0x4: the first id not given to a table yet */
};

/* derived name: a setting of the runtime's configuration by name, the
 * default when it is not given */
void FUN_00ed3190(void *config, const char *name, u32 fallback, u32 *value); /* derived name */

extern const char D_15c3db7[]; /* "maxResources" */

static const u32 kMaxResources = 0x400; /* derived name */

/* derived name: a lock word made free (a store other threads see in order:
 * tlg_sndx_lock.h's words) */
static inline void lockRelease(s32 *lock) /* derived name */
{
    __atomic_store_n(lock, 0, __ATOMIC_RELEASE);
}

/* derived name: a ring with nothing in it */
static inline void ringReset(Link05a8e0d8 *ring) /* derived name */
{
    ring->next = ring;
    ring->prev = ring;
    ring->entry = 0;
}

/* derived name: a link put in a ring, after its head */
static inline void ringInsert(Link05a8e0d8 *ring, Link05a8e0d8 *link) /* derived name */
{
    link->next = ring->next;
    link->prev = ring;
    link->next->prev = link;
    link->prev->next = link;
}

/* derived name: `bytes` of the arena, zeroed: null while it only measures */
static inline void *arenaTake(Arena00efa740 *arena, u64 bytes) /* derived name */
{
    u64 at = 0;
    if (arena) {
        const u64 size = (arena->size + 7) & ~static_cast<u64>(7);
        if (arena->cursor) {
            at = (arena->cursor + 7) & ~static_cast<u64>(7);
            arena->cursor = at + bytes;
            if (bytes)
                memset(reinterpret_cast<void *>(at), 0, bytes);
        }
        arena->size = size + bytes;
        if (arena->alignment < 8)
            arena->alignment = 8;
    }
    return reinterpret_cast<void *>(at);
}

/* derived name: the runtime's resources: the block at 0x5a8e0d8 and its
 * table of entries from the arena, their count from the configuration (64
 * by default, at least 1, at most 1024), every entry free; the ids of the
 * table are taken from `ids`; returns 0 */
int FUN_00efa740(Arena00efa740 *arena, void *config, Ids00efa740 *ids) /* derived name */
{
    Block05a8e0d8 *block = static_cast<Block05a8e0d8 *>(arenaTake(arena, sizeof(Block05a8e0d8)));
    if (block)
        D_5a8e0d8 = block;

    u32 count;
    FUN_00ed3190(config, D_15c3db7, 64, &count);
    count = count != 0 ? (count <= kMaxResources ? count : kMaxResources) : 1;
    Entry05a8e0d8 *entries =
        static_cast<Entry05a8e0d8 *>(arenaTake(arena, count * sizeof(Entry05a8e0d8)));
    if (entries) {
        lockRelease(&D_5a8e0d8->readers);
        ringReset(&D_5a8e0d8->used);
        ringReset(&D_5a8e0d8->free);
        const u32 first = ids->next;
        const u32 end = first + count;
        D_5a8e0d8->firstId = first;
        D_5a8e0d8->endId = end;
        const u32 bits = ids->indexBits;
        D_5a8e0d8->indexMask = (1 << bits) - 1;
        D_5a8e0d8->indexBits = bits + 1;
        for (u32 i = 0; i < count; ++i) {
            Entry05a8e0d8 *entry = &entries[i];
            entry->id = 0xffffffff;
            lockRelease(&entry->lock);
            entry->index = i;
            entry->users = 0x80000000;
            entry->link.next = &entry->link;
            entry->link.entry = entry;
            ringInsert(&D_5a8e0d8->free, &entry->link);
        }
        D_5a8e0d8->entries = entries;
        D_5a8e0d8->capacity = count;
    }
    ids->next += count;
    return 0;
}

/* derived names: the function whose pointer is at 0x57ada70: when the pointer
 * at 0x5a8e0d8 holds a block (0x60 bytes, taken zeroed from a linear allocator
 * by FUN_00efa740), zeroes the block and clears the pointer; returns 0. */
int FUN_00efa990() /* derived name */
{
    if (D_5a8e0d8 != 0) {
        clearMemory(D_5a8e0d8, sizeof(Block05a8e0d8));
        D_5a8e0d8 = 0;
    }
    return 0;
}

/* derived name: the resource of an id let go; `now` when it is not to wait
 * for its users */
int FUN_00efe640(u32 id, int now); /* derived name */

/* derived name: every resource in use let go (FUN_00efe640), the list read
 * under the count of readers first */
void FUN_00efa9d0() /* derived name */
{
    const u32 capacity = D_5a8e0d8->capacity;
    Entry05a8e0d8 **entries =
        static_cast<Entry05a8e0d8 **>(alloca(capacity * sizeof(Entry05a8e0d8 *)));
    sndxReadLock(&D_5a8e0d8->readers);
    u32 count = 0;
    for (Entry05a8e0d8 *entry = D_5a8e0d8->used.prev->entry; entry;
         entry = entry->link.prev->entry) {
        if (count < capacity)
            entries[count] = entry;
        ++count;
    }
    sndxReadUnlock(&D_5a8e0d8->readers);
    for (u32 i = 0; i < count; ++i)
        FUN_00efe640(entries[i]->id, 0);
}

extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it (leaf_00eeac70.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c3f62[]; /* the source file's path */
extern const char D_15c3e95[]; /* "sceSndxResource%s() invalid handle (%d)\n" */
extern const char D_15c3f9a[]; /* "sceSndxResource%s() unknown handle (%d)\n" */
extern const char D_15c3fc3[]; /* "sceSndxResource%s() unregistering handle (%d)\n" */

void FUN_00ef9960(u32 channel, u32 mask, int code, const char *file, int line, const char *format,
                  va_list args);                                    /* derived name */
int FUN_00eff5b0(int code, int, int line, const char *format, ...); /* derived name */

int FUN_00eff2a0(u32 id, bool registered, const char *caller,
                 Entry05a8e0d8 **entry); /* derived name */

/* derived name: the object of the registered resource of `id` with a place
 * taken in its users, through `object`; -7 with no `object`, -9 when the
 * resource holds none */
int FUN_00efab60(u32 id, Object00efb0a0 **object) /* derived name */
{
    if (!object)
        return -7;
    Entry05a8e0d8 *entry;
    const int result = FUN_00eff2a0(id, true, 0, &entry);
    if (result < 0)
        return result;
    Object00efb0a0 *found = 0;
    if (entry->state == 1) {
        found = entry->object;
        sndxObjectAcquire(found);
    }
    *object = found;
    sndxResourceRelease(entry);
    return *object ? 0 : -9;
}

int FUN_00efae90(u32 *ids, u32 idCount);  /* derived name */
int FUN_00efb0a0(Object00efb0a0 *object); /* derived name */

extern const char D_15251ec[]; /* "" */
extern const char D_15c3dc4[]; /* "Resource name info. has broken (%s,%X)\n" */

/* derived name: the runtime's inline string compare (leaf_00ec3c00.cpp's) */
static inline int sndxStrCmp(const char *a, const char *b) /* derived name */
{
    while (*a && *a == *b && *b) {
        ++a;
        ++b;
    }
    return static_cast<u8>(*a) - static_cast<u8>(*b);
}

/* derived names: a name of a resource's group, 12 bytes: where the name is
 * (an offset from this field, 0 for none), its hash and the place it names;
 * a group's names are in the order of their hashes */
struct NameInfo00eff460 { /* derived name */
    s32 nameOffset;       /* +0x0 */
    u32 hash;             /* +0x4 */
    u32 index;            /* +0x8 */
};

/* derived name: the place of `name` among `count` names through `index`
 * (-1 when it is not there): the names of its hash are found by halving and
 * compared from the first of them on; -11 when no name has the hash, -1
 * after the report of line 2114 when none of them is `name` */
/* the walk back to the first name of the hash: the index guards it once and
 * the pointer alone is stepped and tested in it (the base tests the middle,
 * `test edx, edx`, and counts one 64-bit offset down, 0xeff4e7 to 0xeff508) */
int FUN_00eff460(void *names, int count, const char *name, u32 *index) /* derived name */
{
    u32 hash = 0;
    for (const char *c = name; *c; ++c)
        hash = hash * 131 + *c;
    *index = 0xffffffff;
    NameInfo00eff460 *infos = static_cast<NameInfo00eff460 *>(names);
    int low = 0;
    int high = count - 1;
    while (low <= high) {
        int middle = (low + high) >> 1;
        NameInfo00eff460 *info = &infos[middle];
        if (hash < info->hash) {
            high = middle - 1;
        } else if (info->hash < hash) {
            low = middle + 1;
        } else {
            if (middle != 0) {
                while (info[-1].hash == hash) {
                    --info;
                    if (info == infos)
                        break;
                }
            }
            do {
                const char *infoName =
                    info->nameOffset
                        ? reinterpret_cast<const char *>(info->nameOffset +
                                                         reinterpret_cast<s64>(&info->nameOffset))
                        : D_15251ec;
                if (sndxStrCmp(infoName, name) == 0) {
                    *index = info->index;
                    return 0;
                }
                ++info;
            } while (info->hash == hash);
            FUN_00eff5b0(-12, 0, 2114, D_15c3dc4, name, hash);
            return -1;
        }
    }
    return -11;
}

/* derived name: the item of the object's group with the name */
static inline Item00efac60 *itemByName(Object00efb0a0 *object, u32 group,
                                       const char *name) /* derived name */
{
    u32 index;
    if (FUN_00eff460(object->groupNames[group], object->groupNameCount[group], name, &index) < 0)
        return 0;
    return &object->groupItems[group][index];
}

/* derived name: the first resource whose object has the item of `name` (of
 * `key` with no name) in its group: the object, held and read-locked,
 * through `object` and the item through `item`; -11 when none has it */
// NONMATCHING: 705 bytes against 545: the build's unit stage copies the loop on `name` (D92's
// whole-invariant branch, the loop under the cost test), the base keeps one loop with
// `test rbx, rbx; je` in it and the name's item as an unthreaded choice (`mov ecx, 0; test eax,
// eax; js`). Two compiles (the two finds inline; one find function of the unit, inlined at the
// unit stage all the same). Lead: the find is a function of another unit taking both the name
// and the key, inlined by the link (no unswitch there); a single-unit compile cannot show it
int FUN_00efac60(u32 group, u32 key, const char *name, Object00efb0a0 **object,
                 Item00efac60 **item) /* derived name */
{
    const u32 capacity = D_5a8e0d8->capacity;
    u32 *ids = static_cast<u32 *>(alloca(capacity * sizeof(u32)));
    const int count = FUN_00efae90(ids, capacity);
    if (count < 0)
        return count;
    for (u32 i = 0; i < static_cast<u32>(count); ++i) {
        Object00efb0a0 *held;
        if (FUN_00efab60(ids[i], &held) < 0)
            continue;
        FUN_00efb0a0(held);
        Item00efac60 *found = name ? itemByName(held, group, name) : itemByKey(held, group, key);
        if (found) {
            if (object)
                *object = held;
            if (item)
                *item = found;
            return 0;
        }
        sndxObjectReadUnlock(held);
        sndxObjectRelease(held);
    }
    return -11;
}

/* derived name: the count of the entries of the block at 0x5a8e0d8, their ids through `ids`
 * (up to `idCount` of them, none when it is null), -3 when the runtime is
 * not running */
int FUN_00efae90(u32 *ids, u32 idCount) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    int result = -3;
    if (sndxEnter(current, next) == 0) {
        const u32 capacity = D_5a8e0d8->capacity;
        Entry05a8e0d8 **entries =
            static_cast<Entry05a8e0d8 **>(alloca(capacity * sizeof(Entry05a8e0d8 *)));
        sndxReadLock(&D_5a8e0d8->readers);
        u32 count = 0;
        for (Entry05a8e0d8 *entry = D_5a8e0d8->used.prev->entry; entry;
             entry = entry->link.prev->entry) {
            if (count < capacity)
                entries[count] = entry;
            ++count;
        }
        sndxReadUnlock(&D_5a8e0d8->readers);
        for (u32 i = 0; i < count; ++i) {
            if (ids && i < idCount)
                ids[i] = entries[i]->id;
        }
        if (sndxLeave(current, next) == 0)
            result = count;
    }
    return result;
}

extern const char D_15c3ed3[]; /* "Invalid request name (%p)\n" */

/* derived name: the object's request of the name, its place through `index`
 * (-1 first); 0 when it has none: FUN_00eff460's search over the object's
 * request names, written out, the report of line 1604 when the hash's names
 * do not hold `name` */
// NONMATCHING: 380 bytes against 382 (3 compiles): the walk back's middle-0 edge: the base goes on
// with the names' start itself (`test ecx, ecx; je` to 0xefb241, r8 unchanged), the build with
// `lea r8, [r8 + rax*4]` (FUN_00eff460's own form, 0xeff502); the hash then in ebx, the middle in
// r14 (base: eax, rbx; frame push rax). An index walk (`while (middle != 0 && ...) --middle`)
// is worse (a second induction). `while (info != infos && info[-1].hash == hash) --info;` gives
// the same bytes as this form (the pointer compare folds to the middle's test; the middle-0 edge
// still forms `lea r8, [r8 + rax*4]`).
void *FUN_00efb180(Object00efb0a0 *object, const char *name, u32 *index) /* derived name */
{
    if (index)
        *index = 0xffffffff;
    if (!object)
        return 0;
    u32 hash = 0;
    for (const char *c = name; *c; ++c)
        hash = hash * 131 + *c;
    NameInfo00eff460 *infos = static_cast<NameInfo00eff460 *>(object->requestNames);
    int low = 0;
    int high = object->requestNameCount - 1;
    while (low <= high) {
        int middle = (low + high) >> 1;
        NameInfo00eff460 *info = &infos[middle];
        if (hash < info->hash) {
            high = middle - 1;
        } else if (info->hash < hash) {
            low = middle + 1;
        } else {
            if (middle != 0) {
                while (info[-1].hash == hash) {
                    --info;
                    if (info == infos)
                        break;
                }
            }
            do {
                const char *infoName =
                    info->nameOffset
                        ? reinterpret_cast<const char *>(info->nameOffset +
                                                         reinterpret_cast<s64>(&info->nameOffset))
                        : D_15251ec;
                if (sndxStrCmp(infoName, name) == 0) {
                    if (index)
                        *index = info->index;
                    s32 *slot = &object->requests[info->index];
                    if (!*slot)
                        return 0;
                    return reinterpret_cast<void *>(*slot + reinterpret_cast<s64>(slot));
                }
                ++info;
            } while (info->hash == hash);
            FUN_00eff5b0(-12, 0, 1604, D_15c3dc4, name, hash);
            return 0;
        }
    }
    return 0;
}

static const u32 kEveryResource = 0xf; /* derived name */

/* derived name: the place of the request `name` in the resource of `id`, in
 * the last registered resource that has it when `id` is 15 (its id then
 * through `resource`, -1 when none has it); -7 with no name, -11 when it is
 * not found, -3 when the runtime is not running */
int FUN_00efc7a0(u32 id, const char *name, u32 *resource) /* derived name */
{
    if (resource)
        *resource = 0xffffffff;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    int result = -3;
    if (sndxEnter(current, next) == 0) {
        int found;
        if (!name) {
            found = FUN_00eff5b0(-7, 0, 2821, D_15c3ed3, name);
        } else if (id == kEveryResource) {
            const u32 capacity = D_5a8e0d8->capacity;
            u32 *ids = static_cast<u32 *>(alloca(capacity * sizeof(u32)));
            const u32 count = FUN_00efae90(ids, capacity);
            u32 at = 0;
            found = -11;
            for (u32 i = 0; i < count; ++i) {
                at = count - 1 - i;
                found = FUN_00efc7a0(ids[at], name, 0);
                if (found >= 0)
                    break;
                found = -11;
            }
            if (found >= 0 && resource)
                *resource = ids[at];
        } else {
            Object00efb0a0 *held;
            found = FUN_00efab60(id, &held);
            if (found >= 0) {
                FUN_00efb0a0(held);
                u32 index;
                if (FUN_00efb180(held, name, &index)) {
                    found = index;
                    if (resource)
                        *resource = id;
                } else {
                    found = -11;
                }
                sndxObjectReadUnlock(held);
                sndxObjectRelease(held);
            }
        }
        if (sndxLeave(current, next) == 0)
            result = found;
    }
    return result;
}

extern const char D_15c3dec[]; /* "Not found the external request (%s)" */

/* derived name: where the section places its entries (it has none while the
 * offset is 0) */
static inline SectionEntry00efb8e0 *sectionEntries(Section00efb8e0 *section) /* derived name */
{
    return reinterpret_cast<SectionEntry00efb8e0 *>(section->firstOffset +
                                                    reinterpret_cast<s64>(&section->firstOffset));
}

/* derived name: an entry's name, "" when it has none */
static inline const char *sectionEntryName(SectionEntry00efb8e0 *entry) /* derived name */
{
    return entry->nameOffset ? reinterpret_cast<const char *>(
                                   entry->nameOffset + reinterpret_cast<s64>(&entry->nameOffset))
                             : D_15251ec;
}

/* derived name: the index of the entry `name` in the object's section, read
 * under the object's readers' count; -11 when there is none, FUN_00efb0a0's
 * failure as it is */
int FUN_00efb8e0(Object00efb0a0 *object, const char *name) /* derived name */
{
    int result = FUN_00efb0a0(object);
    if (result < 0)
        return result;
    result = -11;
    Section00efb8e0 *section = object->section;
    if (section) {
        SectionEntry00efb8e0 *entry = sectionEntries(section);
        if (section->firstOffset && entry) {
            for (u32 i = 0; i < section->count; ++i, ++entry) {
                const char *entryName = sectionEntryName(entry);
                if (entryName && sndxStrCmp(entryName, name) == 0) {
                    result = i;
                    break;
                }
            }
        }
    }
    sndxObjectReadUnlock(object);
    return result;
}

/* derived name: the object's external request at `index`, null when it has
 * none there */
static inline External00efbf40 *externalAt(Object00efb0a0 *object, u32 index) /* derived name */
{
    if (!object || index >= object->externalCount)
        return 0;
    return &object->externals[index];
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

static const u8 kRequestExported = 0x20; /* derived name */

/* derived name: the resource that answers the object's external request at
 * `index`: the first registered one whose object has an exported request of
 * that name, its id through `resource` and the request's place through
 * `place`; -11 when the object has no such external request or none
 * answers */
int FUN_00efbf40(Object00efb0a0 *object, u32 index, u32 *resource, u32 *place) /* derived name */
{
    External00efbf40 *external = externalAt(object, index);
    if (!external)
        return -11;
    const char *name =
        external->nameOffset
            ? reinterpret_cast<const char *>(external->nameOffset +
                                             reinterpret_cast<s64>(&external->nameOffset))
            : D_15251ec;
    const u32 capacity = D_5a8e0d8->capacity;
    Entry05a8e0d8 **entries =
        static_cast<Entry05a8e0d8 **>(alloca(capacity * sizeof(Entry05a8e0d8 *)));
    sndxReadLock(&D_5a8e0d8->readers);
    u32 count = 0;
    for (Entry05a8e0d8 *entry = D_5a8e0d8->used.prev->entry; entry;
         entry = entry->link.prev->entry) {
        if (count < capacity)
            entries[count] = entry;
        ++count;
    }
    sndxReadUnlock(&D_5a8e0d8->readers);
    Object00efb0a0 *held;
    u32 id;
    u32 at;
    u32 i;
    for (i = 0; i < count; ++i) {
        id = entries[i]->id;
        if (FUN_00efab60(id, &held) < 0)
            continue;
        if (held->hasRequests) {
            FUN_00efb180(held, name, &at);
            const u8 *request = requestAt(held, at);
            if (request && (*request & kRequestExported))
                break;
        }
        sndxObjectRelease(held);
    }
    if (i < count) {
        if (resource)
            *resource = id;
        if (place)
            *place = at;
        sndxObjectRelease(held);
        return 0;
    }
    return FUN_00eff5b0(-11, 0, 2408, D_15c3dec, name);
}

/* derived name: the resource of `id` with a place taken in its users,
 * through `entry` (0 when none), -9 when there is none or, with
 * `registered`, when it is not registered; `caller` the API function's name
 * for the message */
// NONMATCHING: 83/127, same size, three places: the base branches twice on the subtraction's
// flags (`sub edx, [rax+0x40]; jb; js`: the two tests reach instruction selection as one `or`,
// which SelectionDAGBuilder::visitBr only keeps whole when it has a second use), the build
// splits them (`jb; test edx, edx; js`); the base puts the invalid handle's report after the
// success block, the build before the entry's users; the base zeroes the result before the
// store through `entry`, the build after. FUN_00ed88e0 (leaf_00ed7980.cpp) is the same function
// over the instances
int FUN_00eff2a0(u32 id, bool registered, const char *caller,
                 Entry05a8e0d8 **entry) /* derived name */
{
    *entry = 0;
    const u32 index = id & D_5a8e0d8->indexMask;
    const s32 slot = index - D_5a8e0d8->firstId;
    if (index < D_5a8e0d8->firstId || slot < 0 || index > D_5a8e0d8->endId) {
        if (caller)
            FUN_00eff5b0(-9, 0, 480, D_15c3e95, caller, id);
        return -9;
    }
    Entry05a8e0d8 *found = &D_5a8e0d8->entries[slot];
    if (sndxResourceAcquire(found)) {
        if (found->id == id) {
            if (!registered || found->state == 1) {
                *entry = found;
                return 0;
            }
            sndxResourceRelease(found);
            if (caller)
                FUN_00eff5b0(-9, 0, 502, D_15c3fc3, caller, id);
            return -9;
        }
        sndxResourceRelease(found);
    }
    if (caller)
        FUN_00eff5b0(-9, 0, 490, D_15c3f9a, caller, id);
    return -9;
}

/* derived name: the error report of the file (the shape of
 * leaf_00eeac70.cpp's FUN_00eeadf0); its second parameter is not read (the
 * callers leave rsi unset) */
int FUN_00eff5b0(int code, int, int line, const char *format, ...) /* derived name */
{
    if ((D_179efa0 & 1) || D_5a8e0b0 != 0) {
        va_list args;
        va_start(args, format);
        FUN_00ef9960(0, 1, code, D_15c3f62, line, format, args);
        va_end(args);
    }
    return code;
}

extern const char D_15c3f0a[]; /* "Unknown format (%p)\n" */
extern const char D_15c3f1f[]; /* "System need %d[byte] alinged (%p)\n" */
extern const char D_15c3f42[]; /* "Invalid resource paramter (%p)\n" */

/* derived names: a resource's data: a header of 0x60 bytes, then chunks up
 * to its size, each a tag and the size of what follows it */
struct Chunk00eff690 { /* derived name */
    u32 tag;           /* +0x0 */
    u32 size;          /* +0x4: of what follows */
};

struct Data00eff690 { /* derived name */
    u32 magic;        /* +0x0: "SXDF" */
    u8 unknown4[0x4];
    u32 size;     /* +0x8 */
    u32 unknownc; /* +0xc */
    u8 unknown10[0x10];
    u8 unknown20[0x40]; /* +0x20 */
};

/* what the "REQD" chunk holds */
struct Requests00eff690 { /* derived name */
    u8 unknown0[0x4];
    u32 unknown4; /* +0x4 */
};

/* what the "BSFX" chunk holds */
struct Effects00eff690 { /* derived name */
    u8 unknown0[0x4];
    u32 unknown4; /* +0x4 */
    u8 unknown8[0xc];
    u32 unknown14; /* +0x14 */
};

static const u32 kDataMagic = 0x46445853;     /* "SXDF" */
static const u32 kChunkRequests = 0x44514552; /* "REQD" */
static const u32 kChunkEffects = 0x58465342;  /* "BSFX" */
static const u32 kDataAlignment = 4;          /* derived name */

/* derived name: 0 for a resource's data the runtime can read, else the
 * reported error */
static inline int checkData(const Data00eff690 *data) /* derived name */
{
    if (!data)
        return FUN_00eff5b0(-7, 0, 287, D_15c3f42, data);
    if (reinterpret_cast<u64>(data) & (kDataAlignment - 1))
        return FUN_00eff5b0(-10, 0, 285, D_15c3f1f, kDataAlignment, data);
    if (data->magic != kDataMagic)
        return FUN_00eff5b0(-8, 0, 283, D_15c3f0a, data);
    return 0;
}

/* derived name: what the chunk of the tag holds in data of `size` bytes,
 * null when it has none */
static inline const void *findChunk(const Data00eff690 *data, u32 size, u32 tag) /* derived name */
{
    u32 at = sizeof(Data00eff690);
    while (at < size) {
        const Chunk00eff690 *chunk =
            reinterpret_cast<const Chunk00eff690 *>(reinterpret_cast<const u8 *>(data) + at);
        at += sizeof(Chunk00eff690);
        if (chunk->tag == tag)
            return reinterpret_cast<const u8 *>(data) + at;
        at += chunk->size;
    }
    return 0;
}

/* derived name: a resource's data read into `info` (when there is one): its
 * body, its sizes and what its "REQD" and "BSFX" chunks say; nothing for
 * data the runtime cannot read (reported) */
// NONMATCHING: 37/98, same size, one place: the base loads the data's size in each arm of
// `if (info)` (in the arm with `info` between the store of +0x0 and the store of +0x8, which
// stores that very value) and never again; the build reloads it after the stores through
// `info` (no strict aliasing in this region). With `info` declared restrict the load is one,
// before the test (not the base either). Three compiles
void FUN_00eff690(const Data00eff690 *data, Info00eff690 *info) /* derived name */
{
    if (checkData(data) < 0)
        return;
    if (info) {
        info->unknown0 = data->unknown20;
        info->size = data->size;
        info->unknown10 = data->unknownc;
    }
    const u32 size = data->size;
    const Requests00eff690 *requests =
        static_cast<const Requests00eff690 *>(findChunk(data, size, kChunkRequests));
    if (requests) {
        if (info)
            info->unknown18 = requests->unknown4;
    } else if (info) {
        info->unknown18 = 0;
    }
    const Effects00eff690 *effects =
        static_cast<const Effects00eff690 *>(findChunk(data, size, kChunkEffects));
    if (effects) {
        if (info) {
            info->unknown1c = effects->unknown14;
            info->unknown20 = effects->unknown4;
        }
    } else if (info) {
        info->unknown1c = 0;
        info->unknown20 = 0;
    }
}

extern const char D_15c3ec6[]; /* "GetInfo" */

static const u32 kSourceMask30 = 2; /* derived name */
static const u32 kSourceMask70 = 4; /* derived name */
static const u32 kSourceMask80 = 8; /* derived name */

/* derived name (sceSndxResourceGetInfo by the name it reports under): what
 * the resource of `id` is, through `info` (cleared first): its own object's
 * data, name and users, where the data came from, and the resources of the
 * object it holds; with no `info` the id is only looked up */
void FUN_00efc440(int id, ResourceInfo00efc440 *info) /* derived name */
{
    Entry05a8e0d8 *entry;
    if (info)
        clearMemory(info, sizeof(ResourceInfo00efc440));
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) == 0) {
        if (FUN_00eff2a0(id, false, D_15c3ec6, &entry) >= 0) {
            if (info) {
                Object00efb0a0 *own = &entry->own;
                sndxObjectAcquire(own);
                FUN_00efb0a0(own);
                const char *name = D_15251ec;
                u64 nameLength = 0;
                if (own->nameState == 2) {
                    name = own->name;
                    nameLength = own->nameLength;
                }
                info->name = name;
                info->nameLength = nameLength;
                info->base = own->base;
                const u32 flags = entry->flags;
                info->flags = flags;
                info->users = own->users;
                info->unknown48 = entry->unknown70;
                if (flags & kSourceMask30) {
                    info->source = kSourceMask30;
                    info->memory = entry->unknown30;
                } else if (flags & kSourceMask70) {
                    info->source = kSourceMask70;
                    info->memory = entry->unknown70;
                } else if (flags & kSourceMask80) {
                    info->source = kSourceMask80;
                    info->unknown80 = entry->unknown80;
                }
                FUN_00eff690(reinterpret_cast<const Data00eff690 *>(own->base), &info->data);
                sndxObjectReadUnlock(own);
                sndxObjectRelease(own);
                Object00efb0a0 *object = entry->object;
                if (object) {
                    sndxObjectAcquire(object);
                    FUN_00efb0a0(object);
                    info->unknown50 = object->handle != entry ? object->handle->id : -1;
                    info->unknown54 = object != &entry->own ? object->unknown0->id : -1;
                    sndxObjectReadUnlock(object);
                    sndxObjectRelease(object);
                }
            }
            sndxResourceRelease(entry);
        }
        sndxLeave(current, next);
    }
}

extern const char D_15c3eee[]; /* "Invalid variable type (%d)\n" */

static const u32 kItemHidden = 2;                    /* derived name */
static const u32 kParameterSecondGroup = 0x80000000; /* derived name */

/* derived name: 0 for a kind FUN_00efce70 knows, else the reported error */
static inline int checkParameterKind(u32 kind) /* derived name */
{
    switch (kind) {
    case kParametersShownFirst:
    case kParametersShownSecond:
    case kParametersShownBoth:
    case kParametersAllFirst:
    case kParametersAllSecond:
    case kParametersAllBoth:
        return 0;
    }
    return FUN_00eff5b0(-7, 0, 3128, D_15c3eee, kind);
}

/* derived name: how many items of the kind the object has */
static inline u32 parameterCount(const Object00efb0a0 *object, u32 kind) /* derived name */
{
    switch (kind) {
    case kParametersShownFirst:
        return object->groupShownCount[0];
    case kParametersShownSecond:
        return object->groupShownCount[1];
    case kParametersShownBoth:
        return object->groupShownCount[0] + object->groupShownCount[1];
    case kParametersAllFirst:
        return object->groupItemCount[0];
    case kParametersAllSecond:
        return object->groupItemCount[1];
    case kParametersAllBoth:
        return object->groupItemCount[0] + object->groupItemCount[1];
    }
    return 0;
}

/* derived name: the group's shown item at `index` (the hidden ones not
 * counted), null when it has fewer */
static inline const Item00efac60 *shownItem(const Object00efb0a0 *object, u32 group,
                                            u32 index) /* derived name */
{
    const u32 count = object->groupItemCount[group];
    if (count == object->groupShownCount[group])
        return &object->groupItems[group][index];
    const Item00efac60 *item = object->groupItems[group];
    u32 shown = 0;
    for (u32 i = 0; i < count; ++i, ++item) {
        if (item->flags & kItemHidden)
            continue;
        if (shown == index)
            return item;
        ++shown;
    }
    return 0;
}

/* derived name: the object's item of the kind at `index` and, through
 * `group`, the group it is of; null for an unknown kind */
static inline const Item00efac60 *parameterItem(const Object00efb0a0 *object, u32 kind, u32 index,
                                                u32 *group) /* derived name */
{
    u32 of;
    bool shown;
    switch (kind) {
    case kParametersShownFirst:
    case kParametersShownSecond:
        of = kind;
        shown = true;
        break;
    case kParametersShownBoth: {
        const u32 first = object->groupShownCount[0];
        if (index < first) {
            of = 0;
        } else {
            of = 1;
            index -= first;
        }
        shown = true;
        break;
    }
    case kParametersAllFirst:
        of = 0;
        shown = false;
        break;
    case kParametersAllSecond:
        of = 1;
        shown = false;
        break;
    case kParametersAllBoth: {
        const u32 first = object->groupItemCount[0];
        if (index < first) {
            of = 0;
        } else {
            of = 1;
            index -= first;
        }
        shown = false;
        break;
    }
    default:
        return 0;
    }
    *group = of;
    return shown ? shownItem(object, of, index) : &object->groupItems[of][index];
}

/* derived name: a text of an item, placed by an offset from the offset's own
 * field: "" when the offset is 0 */
static inline const char *itemText(const s32 *offset) /* derived name */
{
    return *offset ? reinterpret_cast<const char *>(*offset + reinterpret_cast<s64>(offset))
                   : D_15251ec;
}

/* the variables of a handle (tlg_game_parameter00f0e220.h) */
// NONMATCHING: 12/294 by the counter (the first difference is instruction 8), 1095 B against
// 1072; 133 differing lines in the aligned diff (1732E). The loop's tests are the base's now, the
// guard (`parameters`; `total > index`; `count`) and the latch (the index, then `inc rdi` and the
// record counter): the index is a local declared after the counter in the `for`, so its phi
// comes first in the header and Reassociate keeps `index < total` first in the `and` that the
// early SimplifyCFG makes of the two tests (with the parameter itself as the index the counter's
// phi is first and the latch tests the counter first, for either order of the `&&`). What
// remains, in the function's order: (1) from the entry on the base has the kind in r15
// (`mov r15d, esi` at 0xefce81, one register for the whole function, moved to r9 inside the loop
// while r15d holds the index in its group) and the canary's address in rsi; here the kind stays
// in esi, is saved around each call (`mov r15, rsi`) and spilled to the frame over the loop,
// where the base spills the widened count instead (`cmp rdi, [rbp-0x58]` against `cmp rdi, r9`);
// (2) the split of the both-groups index: `cmova` before `setbe` in the base (0xefd125).
int FUN_00efce70(int handle, u32 kind, int first, Parameter00f0e220 *parameters,
                 u32 count) /* derived name */
{
    if (parameters)
        clearMemory(parameters, count * sizeof(Parameter00f0e220));
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    int result = -3;
    if (sndxEnter(current, next) == 0) {
        int found = checkParameterKind(kind);
        if (found >= 0) {
            Object00efb0a0 *held;
            found = FUN_00efab60(handle, &held);
            if (found >= 0) {
                FUN_00efb0a0(held);
                const u32 total = parameterCount(held, kind);
                if (parameters) {
                    for (u32 i = 0, index = first; index < total && i < count; ++i, ++index) {
                        u32 group;
                        const Item00efac60 *item = parameterItem(held, kind, index, &group);
                        Parameter00f0e220 *parameter = &parameters[i];
                        const char *name = itemText(&item->nameOffset);
                        const char *text = itemText(&item->unknowncOffset);
                        parameter->handle = handle;
                        parameter->name = name;
                        parameter->unknown10 = text;
                        parameter->flags = item->flags | (group == 1 ? kParameterSecondGroup : 0);
                        parameter->value = item->key;
                        parameter->unknown24 = parameter->unknown20 = item->unknown14;
                        parameter->unknown28 = item->unknown18;
                        parameter->unknown2c = item->unknown1c;
                    }
                }
                sndxObjectReadUnlock(held);
                sndxObjectRelease(held);
                found = total;
            }
        }
        if (sndxLeave(current, next) == 0)
            result = found;
    }
    return result;
}
