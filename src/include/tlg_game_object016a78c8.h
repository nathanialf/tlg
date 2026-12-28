/* src/include/tlg_game_object016a78c8.h: the counted object whose vtable is
 * at 0x16a78c8 and the members its destructor tears down (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A78C8_H
#define TLG_GAME_OBJECT016A78C8_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_objectlist.h"

class SimpleAi2Ext; /* tlg_game_simpleai2ext.h */

/* derived names: the member at +0x10 of Object016a78c8, 0x848
 * bytes by the array after it: the list of the characters' components
 * (World057c9390's, tlg_game_links002e1b30.h; emptied by FUN_013475a0, its array's
 * block given back last, 0x225659) and 256 counted references from +0x38.
 * Its destructor releases every reference first to last (0x225510 to
 * 0x2255aa), then the references' own destructors run, last first
 * (0x2255d0 to 0x225653). */
struct Member00225c80 { /* derived name */

    ~Member00225c80()
    {
        for (int i = 0; i < 0x100; ++i)
            references[i].release();
    }

    ObjectList00ce2900<SimpleAi2Ext> components;         /* +0x0 */
    AtomicRef0045c470<Object016b9108> references[0x100]; /* +0x38 */
    u8 unknown838[0x10];
};

/* derived names: the kind of pool the object at +0x908 refers to; nothing
 * of it is traced but its base */
class Pool016a78c8 : public Object016a76f8 /* derived name */
{
};

/* derived names: an element of the array at +0x8 of that object, 0x20
 * bytes: three Names, released last first (0x2245af to 0x224657) */
struct Entry016a78c8 { /* derived name */
    Name name0;        /* +0x0 */
    Name name4;        /* +0x4 */
    Name name8;        /* +0x8 */
    u8 unknownc[0x14];
};

/* derived names: an element of the array at +0x20 of that object: two
 * Names (0x224707 to 0x224760) */
struct Pair016a78c8 { /* derived name */
    Name first;       /* +0x0 */
    Name second;      /* +0x4 */
};

/* derived name: the polymorphic object at +0x38 of that object, deleted
 * through slot 1 of its vtable (0x22488f); not traced */
class Object016a78c8_38 /* derived name */
{
  public:
    virtual ~Object016a78c8_38();
};

/* derived names: the object Object016a78c8 owns at +0x908, deleted by its
 * destructor with this destructor in line (0x22456f to 0x224cb6): the two
 * arrays emptied to no block, the words at +0x60 to +0x90 reset, the two
 * Names released, the references at +0x40 emptied (FUN_00a93d40), the
 * object at +0x38 deleted, the pool given up, its word at +0x48 reset
 * first; then the members, the last first. */
struct Owned016a78c8 { /* derived name */

    ~Owned016a78c8()
    {
        entries.clear();
        pairs.clear();
        unknown60 = -1;
        unknown64 = 0;
        for (int i = 0; i < 4; ++i)
            unknown70[i] = 0;
        unknown90 = 0;
        name94.release();
        name98.release();
        references.clear();
        delete object38;
        pool.resetAndShutdown();
    }

    /* appends a reference under the array's lock, the block grown through
     * the owner its header names (FUN_0046e5a0: the reference taken by
     * value, its count raised after the owner is read, 0x46e696, and dropped
     * after the unlock, 0x46e841) */
    void addReference(AtomicRef0045c470<Object016b9108> reference) /* derived name */
    {
        references.lock.lock();
        references.pushOwned(reference);
        references.lock.unlock();
    }

    PoolRef01343090<Pool016a78c8> pool;                          /* +0x0 */
    Array05943280<Entry016a78c8> entries;                        /* +0x8 */
    Array05943280<Pair016a78c8> pairs;                           /* +0x20 */
    Object016a78c8_38 *object38;                                 /* +0x38 */
    Array01343a80<AtomicRef0045c470<Object016b9108>> references; /* +0x40, its lock at +0x54 */
    u8 unknown58[0x8];
    int unknown60; /* +0x60 */
    int unknown64; /* +0x64 */
    u8 unknown68[0x8];
    u64 unknown70[4]; /* +0x70 */
    int unknown90;    /* +0x90 */
    Name name94;      /* +0x94 */
    Name name98;      /* +0x98 */
};

/* derived names: an entry of the names list below: a name and a word,
 * the word stored after the name's assignment (0x466928) */
struct Entry0047f7e0 { /* derived name */
    Name name;         /* +0x0 */
    int value4;        /* +0x4 */
};

/* derived names: the list at +0x98 of the object below: an array of
 * entries with its lock (+0x34), appended to under it by FUN_00466640 */
struct List0047f7e0 { /* derived name */
    u8 unknown0[0x20];
    Array01343a80<Entry0047f7e0> entries; /* +0x20 */
};

/* derived name: the object at +0x900 of Object016a78c8, deleted with its
 * complete destructor FUN_0047f7e0 out of line (0x224cca); its list at
 * +0x98 (FUN_00466640: `mov r15, [rax+0x98]` at 0x46677a); the rest not
 * traced */
class Object0047f7e0 /* derived name */
{
  public:
    ~Object0047f7e0();

    u8 unknown0[0x98];
    List0047f7e0 *list98; /* +0x98 */
};

/* derived names: the class whose vtable is at 0x16a78c8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_002212a0
 * and its complete destructor FUN_00224550), a counted object (slot 2 the
 * base's release, 0x69a0). The members are typed from the destructor: the
 * member whose list FUN_013475a0 empties at +0x10, three arrays of pointers at +0x858,
 * +0x870 and +0x888 (emptied to no block, then their blocks given back in
 * the members' destructors), eleven counted references from +0x8a8, the
 * objects owned at +0x900 and +0x908. FUN_00225c80 (leaf_00225c80.cpp)
 * empties the same arrays and passes the same member. */
class Object016a78c8 : public Counted00c14bc0 /* derived name */
{
  public:
    /* 0x2212a0 (12,972 bytes, not written): the game's start calls it on the
     * 0x910 bytes it made (0x1d74e3, 0x1d74ee) */
    Object016a78c8();
    virtual ~Object016a78c8();

    u8 unknownc[0x4];
    Member00225c80 member10;           /* +0x10 */
    Array05943280<void *> pointers858; /* +0x858 */
    Array05943280<void *> pointers870; /* +0x870 */
    Array05943280<void *> pointers888; /* +0x888 */
    u8 unknown8a0[0x8];
    AtomicRef0045c470<Object016b9108> held8a8; /* +0x8a8 */
    AtomicRef0045c470<Object016b9108> held8b0; /* +0x8b0 */
    AtomicRef0045c470<Object016b9108> held8b8; /* +0x8b8 */
    AtomicRef0045c470<Object016b9108> held8c0; /* +0x8c0 */
    AtomicRef0045c470<Object016b9108> held8c8; /* +0x8c8 */
    AtomicRef0045c470<Object016b9108> held8d0; /* +0x8d0 */
    AtomicRef0045c470<Object016b9108> held8d8; /* +0x8d8 */
    AtomicRef0045c470<Object016b9108> held8e0; /* +0x8e0 */
    AtomicRef0045c470<Object016b9108> held8e8; /* +0x8e8 */
    AtomicRef0045c470<Object016b9108> held8f0; /* +0x8f0 */
    AtomicRef0045c470<Object016b9108> held8f8; /* +0x8f8 */
    Object0047f7e0 *object900;                 /* +0x900 */
    Owned016a78c8 *owned;                      /* +0x908 */
};

#endif
