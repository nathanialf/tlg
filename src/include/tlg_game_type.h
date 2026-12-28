/* src/include/tlg_game_type.h: the game's run-time type of a component (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TYPE_H
#define TLG_GAME_TYPE_H

/* derived names: a type is a chain of types linked by their first field;
 * an object's type pointer is compared along the chain with the address a
 * global holds (FUN_00503fb0, FUN_00644eb0, FUN_013937c0) */
#include "tlg_game_mutex.h"
#include "tlg_game_name.h"

class Object016b9108; /* derived name */

/* what a type is told of each object made of it (slot 0, called with the
 * new object or null by FUN_00cbc5a0 at 0xcbc775); slot 1 is called by a
 * type's listener on its parent type's (FUN_0081b900: `mov rax, [rax+8];
 * jmp rax`); slot 2 is told of an object about to be written to a file
 * (FUN_00c727d0: `mov rsi, rbx; call [rax+0x10]` at 0xc72879, the object in
 * rbx). Slots 3 to 5 are FUN_00cbc2d0's, as an object is given a name:
 * whether the name may be given (0x58a0 returns 1),
 * the name to give when the one asked for is empty (FUN_0057e840 returns the
 * empty name) and what is done once it is given, with the name before
 * (0x1af750, nothing); the six slots of the vtable at 0x16ae8b8 (its slots
 * from 0x16ae8c8) */
class TypeListener00cbc5a0 /* derived name */
{
  public:
    virtual void created(Object016b9108 *object);                     /* derived name */
    virtual void slot1(Object016b9108 *object);                       /* derived name */
    virtual void writing(Object016b9108 *object);                     /* derived name; slot 2 */
    virtual int mayName(Object016b9108 *object, const Name &name);    /* derived name */
    virtual Name defaultName(Object016b9108 *object);                 /* derived name */
    virtual void named(Object016b9108 *object, const Name &previous); /* derived name */
    /* slot 6: told of an object made from another (FUN_00cba350: `call [rax+0x30]` at 0xcba399,
     * the parent type's listener first) */
    virtual void copied(Object016b9108 *source, Object016b9108 *made); /* derived name */
};

class RecordList002033c0;    /* tlg_game_record002033c0.h */
struct Property00e78f90;     /* tlg_game_propertyrecord00e78f90.h */
struct PropertyNode00cb7e20; /* tlg_game_property00e78f90.h */

/* derived names: a type's own properties: as many chains as there are
 * properties, by the name's index modulo their count (FUN_00cb7e20: `div
 * esi`), the nodes all made at once (0xcbb2b3) */
struct PropertyTable00cbb0e0 { /* derived name */
    explicit PropertyTable00cbb0e0(unsigned count);
    ~PropertyTable00cbb0e0(); /* leaf_00cb7840.cpp */

    /* a new property under a name, null when no node is free */
    Property00e78f90 *add(const Name &name, unsigned key); /* derived name */

    PropertyNode00cb7e20 **chains;   /* +0x0 */
    unsigned chainCount;             /* +0x8 */
    PropertyNode00cb7e20 *nodes;     /* +0x10 */
    PropertyNode00cb7e20 *freeNodes; /* +0x18 */
    unsigned count;                  /* +0x20: FUN_00cb89b0 lists them */
};

/* derived names: the head of a block of entries, as tlg_game_map0138e140.h's:
 * the block made before it at +0x8 (0xcb79f0), the entries behind it */
struct EntryBlock00cbb0e0 {    /* derived name */
    void *first;               /* +0x0 */
    EntryBlock00cbb0e0 *older; /* +0x8 */
};

/* derived names: the objects of a type: the chains, the blocks the entries
 * come from (as many entries a block as there are chains), the entries
 * taken out and the count in use */
template <class E> struct ObjectTable00cbb0e0 { /* derived name */
    explicit ObjectTable00cbb0e0(unsigned chains);
    ~ObjectTable00cbb0e0(); /* leaf_00cb7840.cpp */

    E **buckets;                /* +0x0 */
    unsigned bucketCount;       /* +0x8 */
    EntryBlock00cbb0e0 *blocks; /* +0x10 */
    E *freeEntries;             /* +0x18: chained by their next */
    unsigned blockEntries;      /* +0x20 */
    unsigned entrySize;         /* +0x24 */
    int count; /* +0x28: the objects made of the type (the script's "Count", FUN_00e76460) */
};

/* the record FUN_00cbb0e0 makes of each registered type (`mov edi, 0xa8`
 * and operator new at 0xcbb1a5; the record returned at 0xcbb876, stored in
 * the type's global, e.g. 0x5ace6b8 at 0xf36a50) and the table of the
 * objects made of it: FUN_00cbb990 enters each new object in the table of
 * its type and of each parent (`mov r12, [r12]` at 0xcbbf5c), the entry's
 * key its name's index, the object at +0x8 (0xcbbf06), the count at +0x88
 * raised (0xcbbf2d) */
struct Type00503fb0 { /* derived name */

    /* the key is the name's index, with a reference to the name beside it
     * (FUN_00cbc0d0 lets it go when the entry is taken out) */
    struct Entry {
        unsigned key;           /* +0x0 */
        Name name;              /* +0x4 */
        Object016b9108 *object; /* +0x8 */
        Entry *next;            /* +0x10 */
    };

    /* walks every entry, bucket by bucket; the walk has moved on before
     * the entry it gave is used (0xcb8333) */
    class Iterator
    {
      public:
        Iterator(const Type00503fb0 *owner) : type(owner), entry(0), bucket(0)
        {
            while (bucket < type->objects.bucketCount) {
                entry = type->objects.buckets[bucket++];
                if (entry)
                    break;
            }
        }

        bool done() const
        {
            return entry == 0;
        }

        Object016b9108 *next()
        {
            Entry *current = entry;
            entry = current->next;
            while (!entry && bucket < type->objects.bucketCount)
                entry = type->objects.buckets[bucket++];
            return current->object;
        }

      private:
        const Type00503fb0 *type;
        Entry *entry;
        unsigned bucket;
    };

    /* a type with a property for each field (their count is read behind the
     * plain members' stores, 0xcbb217), its objects in `chains` chains
     * (in line in FUN_00cbb0e0, leaf_00cbb0e0.cpp) */
    Type00503fb0(Type00503fb0 *parent, Object016b9108 *(*create)(Type00503fb0 *, const Name &),
                 void (*destroy)(Object016b9108 *), TypeListener00cbc5a0 *listener,
                 const Name &name, int size, int flags, const RecordList002033c0 *fields,
                 unsigned chains);

    /* FUN_00cb7840 (leaf_00cb7840.cpp) */
    ~Type00503fb0();

    Type00503fb0 *parent; /* +0x0 */
    /* +0x8: makes an object of the type under a name, null for a type that
     * cannot be made (FUN_00cbc5a0: `mov r13, [r13+8]; test r13, r13`, then
     * `call r13` with the type and the name) */
    Object016b9108 *(*create)(Type00503fb0 *type, const Name &name);
    /* +0x10: frees an object of the type (FUN_00cb66f0: `mov rax,
     * [rbx+0x18]; mov rdi, rbx; jmp [rax+0x10]`) */
    void (*destroy)(Object016b9108 *object);
    TypeListener00cbc5a0 *listener; /* +0x18 */
    /* +0x20: the type's name (FUN_00e73a30 hands its string to a script;
     * its index is the id FUN_00cbb8d0 takes, 0x12adb7e) */
    Name name;
    Name name24; /* +0x24: the name once more (0xcbb1f1; no reader is known) */
    int size;    /* +0x28: printed as the type's size by the registry's listing (FUN_001b0570) */
    /* +0x2c: bit 1 set for a type whose objects are not copied (FUN_008a9440
     * and the script's "Clone", FUN_00e768a0, make none); bits 0 and 1 are
     * handed down from the parent (0xcbb7b8). An int: stored and read whole
     * there */
    int flags;
    int unknown30;                      /* +0x30: 0 from the constructor */
    int unknown34;                      /* +0x34: 0 from the constructor */
    PropertyTable00cbb0e0 properties;   /* +0x38: the type's own; a parent's are looked up after */
    ObjectTable00cbb0e0<Entry> objects; /* +0x60: the objects by the names' indices */
    Mutex013847e0 lock;                 /* +0x90: held over the objects' table */
};

/* the type itself or one it derives from: the type is compared first, then
 * each parent as it is read and before it is tested for the end (0xc1ad02 to
 * 0xc1ad1b: `cmp rax, rcx; je`, then `mov rdx, [rdx]; cmp rdx, rcx; je; test
 * rdx, rdx; jne`). Defined in func_00503fb0.cpp, not inline: the link
 * inlines it at every site, and the shape of 0x9f54b0 (the found arm's
 * `test rdi, rdi; sete al` before the merge) is what the link's passes
 * give over the inlined walk, never what the unit's own pipeline gives. */
bool isKindOf(const Type00503fb0 *t, const Type00503fb0 *type); /* derived name */

/* isKindOf's walk with its body in line: the form of the units whose own
 * passes see the walk (tlg_game_object016b9108.h's kindOfInLine is the same
 * for the walk that hands back the object) */
inline bool isKindOfInLine(const Type00503fb0 *t, const Type00503fb0 *type) /* derived name */
{
    if (t == type)
        return true;
    do {
        t = t->parent;
        if (t == type)
            return true;
    } while (t);
    return false;
}

/* the walk of a type's parents alone (func_00503fb0.cpp): whether one of
 * them is `type`. The type's own compare is the caller's, made in line
 * (tlg_game_object016b9108.h's isA) */
bool derivesFrom(const Type00503fb0 *t, const Type00503fb0 *type); /* derived name */

#endif
