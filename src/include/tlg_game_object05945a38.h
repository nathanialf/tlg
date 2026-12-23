/* src/include/tlg_game_object05945a38.h: the object the pointer at
 * 0x5945a38 holds (757 functions read it), as far as the four update
 * functions FUN_0133f330, FUN_01340240, FUN_01340310 and FUN_01342d50 read
 * it: the recursive lock at +0x201028 and the list of released objects at
 * +0x201040. derived names throughout. */
#ifndef TLG_GAME_OBJECT05945A38_H
#define TLG_GAME_OBJECT05945A38_H

#include <stdlib.h>

#include "tlg_game_array01343a80.h"
#include "tlg_game_mutex.h"
#include "tlg_game_node.h"
#include "tlg_game_recursivelock.h"
#include "tlg_sce_kernel.h"
#include "tlg_types.h"

/* derived names: an entry of the types by name: the name's index, the type
 * and the next entry of its chain (the script's "IsObjTypeOf", FUN_00e73bb0) */
struct TypeEntry05945a38 { /* derived name */

    /* an entry taken out deletes its type, then its name's reference drops
     * (FUN_00cbb8d0: `call 0xcb7840` and operator delete, then the release
     * of +0x4) */
    ~TypeEntry05945a38()
    {
        delete type;
    }

    unsigned name;           /* +0x0 */
    Name reference;          /* +0x4: a reference to the name (derived name) */
    Type00503fb0 *type;      /* +0x8 */
    TypeEntry05945a38 *next; /* +0x10 */
};

/* derived name: a block of entries the table made, chained by the pointer
 * at +0x8 and given back with free() when the table goes (FUN_00cbad60) */
struct TypeBlock05945a38 { /* derived name */
    u8 unknown0[0x8];
    TypeBlock05945a38 *next; /* +0x8 */
};

/* derived names: the types by name: 512 chains by the name's index's low
 * nine bits, the blocks the entries are made in, the entries taken out and
 * the count of entries in use. Emptied, every entry is destroyed in place
 * (its type deleted, its name's reference dropped) and put on the free
 * entries, each chain cleared and the count with them; destroyed, it is
 * emptied while it holds entries, then its blocks are freed (FUN_00cbad60,
 * the registry's destructor: the emptying in its body, then both again as
 * this base's destructor after the members') */
struct TypeTable05945a38 { /* derived name */

    ~TypeTable05945a38()
    {
        if (entryCount)
            clear();
        while (blocks) {
            TypeBlock05945a38 *block = blocks;
            blocks = block->next;
            free(block);
        }
    }

    void clear() /* derived name */
    {
        for (int i = 0; i < 0x200; ++i) {
            TypeEntry05945a38 *entry = types[i];
            while (entry) {
                TypeEntry05945a38 *next = entry->next;
                entry->~TypeEntry05945a38();
                entry->next = freeEntries;
                freeEntries = entry;
                entry = next;
            }
            types[i] = 0;
        }
        entryCount = 0;
    }

    TypeEntry05945a38 *types[0x200]; /* +0x0 */
    TypeBlock05945a38 *blocks;       /* +0x1000 */
    /* +0x1008: the entries taken out, chained by their next, for reuse, and
     * +0x1018 the count of entries in use (FUN_00cbb8d0) */
    TypeEntry05945a38 *freeEntries; /* derived name */
    u8 unknown1010[0x8];
    int entryCount; /* derived name */
    u8 unknown101c[0x4];
};

struct Object05945a38 : TypeTable05945a38 { /* derived name */

    /* the table emptied under the lock and the lock's mutex destroyed; the
     * members' destructors and the table's follow (FUN_00cbad60, called by
     * FUN_00c4fdb0 before operator delete) */
    ~Object05945a38();

    /* the type of a name, null for none: the chain of the name's index's low
     * nine bits walked to the entry of the index (FUN_00e73bb0) */
    Type00503fb0 *type(const Name &name) const /* derived name */
    {
        for (TypeEntry05945a38 *entry = types[name.index & 0x1ff]; entry; entry = entry->next)
            if (entry->name == name.index)
                return entry->type;
        return 0;
    }

    int count; /* +0x1020: the objects of every type (the script's "Count", FUN_00e76460) */
    /* +0x1024: while set, every object made is also kept by a list of
     * references: the calling thread's (D_16dc0a0, FUN_00cbd1a0) on a thread
     * whose flag D_16dc098 is set, else `released` below (Object016b9108's
     * constructor, 0xcb63ef to 0xcb6431) */
    int keepMade; /* derived name */
    /* +0x1028: a flag for each index of the name table at 0x17ac870 (its
     * 0x200000 entries), tested before the entry's object is read
     * (FUN_00cbce00: `cmp byte [r15+rbx+0x1028], 0`) */
    bool named1028[0x200000];
    /* +0x201028: the registry's lock, a Mutex013847e0 (tlg_game_mutex.h):
     * its made flag at +0x14 tested and the mutex destroyed in the
     * destructor's body and again as the member's (FUN_00cbad60) */
    Mutex013847e0 lock201028;
    /* +0x201040: the objects whose last reference was dropped on a thread
     * that does not destroy them, appended under the list's lock while the
     * word at +0x1024 is set (0xcb643f, FUN_00cb6310); FUN_00cbd050 marks
     * each with the flag 2 at +0x16 and empties it */
    Array01343a80<Ref00503fb0<Object016b9108>> released;
    /* +0x201058: a second array of counted references, torn down before
     * `released` (FUN_00cbad60; not traced further) */
    Array01343a80<Ref00503fb0<Object016b9108>> unknown201058;

    /* the object of a type under a name, made when there is none
     * (FUN_00cbc5a0 with mode 0); the name is made before the type is read
     * (FUN_005fb120: `mov r14, [0x5945a38]`, the name, then `mov rsi,
     * [0x580dfe0]`). derived name */
    inline Object016b9108 *object(const Name &name, Type00503fb0 *type);

    /* a new object of a type under a name (FUN_00cbc5a0 with mode 1: an
     * older object of the name gives it up); the registry first, then the
     * name, then the type, as object()'s (0xc1e4ed, 0xc1e55b, the camera's
     * cascade settings). derived name */
    inline Object016b9108 *newObject(const Name &name, Type00503fb0 *type);

    /* the object, under a name, of the type a name names: the chain of the
     * type name's index walked as type() walks it and the object made with
     * the found entry's type; null, and nothing made, when no entry has the
     * name (FUN_00b5bc90: 0xb5bf64 to 0xb5bf8e; the same block at 0xa46697,
     * 0xb4c2cc, 0xb51b1f and 0xe75a6e). The type's name comes first:
     * FUN_00a46330 makes it (0xa46643) before the empty name's store
     * (0xa4665d). derived name */
    inline Object016b9108 *object(const Name &typeName, const Name &name);

    /* a new object, under a name, of the type a name names: object()'s walk
     * with newObject() (FUN_00c74fd0: 0xc75cc0 to 0xc75cf3, the one place
     * with mode 1; the registry is read once for the walk and the call, as
     * at object()'s five places). derived name */
    inline Object016b9108 *newObject(const Name &typeName, const Name &name);
};

extern Object05945a38 *D_5945a38;

/* the calling thread's list of the objects made while the registry's word at
 * +0x1024 is set (tp -48, the thread-local the GOT slot at 0x16d8128 names;
 * FUN_00cbd1a0 reads it again after its lock is taken and at the unlock) */
extern __thread Array01343a80<Ref00503fb0<Object016b9108>> *D_16dc0a0; /* derived name */

/* keeps a reference to the object in the calling thread's list when `keep`
 * is set (the registry's word at +0x1024: Object016b9108's constructor
 * passes it, a tail call at 0xcb6425) */
void FUN_00cbd1a0(int keep, Object016b9108 *object); /* derived name */

/* the object of a type under a name. A name that already names an object
 * this thread may use: with mode 1 the object gives its name up
 * (FUN_00cbc2d0 with the empty name) and a new one is made; with any other
 * mode the object itself is returned when its type is `type`, else null.
 * Otherwise a new one is made under the lock: the type's function runs with
 * the second heap of the table at 0x5943280 as the thread's heap and the
 * thread's flag at 0x16dc089 set, the type's listener is told, and the
 * object is registered (FUN_00cbb990). Null for a null type and for a type
 * that makes nothing. */
Object016b9108 *FUN_00cbc5a0(Object05945a38 *owner, Type00503fb0 *type, const Name &name,
                             int mode); /* derived name */

inline Object016b9108 *Object05945a38::object(const Name &name, Type00503fb0 *type)
{
    return FUN_00cbc5a0(this, type, name, 0);
}

inline Object016b9108 *Object05945a38::newObject(const Name &name, Type00503fb0 *type)
{
    return FUN_00cbc5a0(this, type, name, 1);
}

inline Object016b9108 *Object05945a38::object(const Name &typeName, const Name &name)
{
    for (TypeEntry05945a38 *entry = types[typeName.index & 0x1ff]; entry; entry = entry->next)
        if (entry->name == typeName.index)
            return object(name, entry->type);
    return 0;
}

inline Object016b9108 *Object05945a38::newObject(const Name &typeName, const Name &name)
{
    for (TypeEntry05945a38 *entry = types[typeName.index & 0x1ff]; entry; entry = entry->next)
        if (entry->name == typeName.index)
            return newObject(name, entry->type);
    return 0;
}

/* gives the object the name; the result is not read where it is called */
int FUN_00cbc2d0(Object05945a38 *owner, Object016b9108 *object,
                 const Name &name); /* derived name */
/* registers a new object of the type under the name at +0xc of it */
void FUN_00cbb990(Object05945a38 *owner, Type00503fb0 *type, Object016b9108 *object,
                  const Name *name); /* derived name */

#endif
