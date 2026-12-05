/* src/include/tlg_game_object016a79b0.h: the class whose vtable is at
 * 0x16a79b0 and the entries of its tables (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A79B0_H
#define TLG_GAME_OBJECT016A79B0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object016b9108.h"

/* derived names: the object an entry owns, deleted through its virtual
 * destructor (slot 1, `call [rax+8]`). Its class is not traced. */
class Object013480b0 /* derived name */
{
  public:
    virtual ~Object013480b0();
};

/* derived names: an entry of the tables of 12 buckets at +0x28c8 and
 * +0x2948 of Object016a79b0 (two calls of FUN_013480b0) and of its table of
 * 10 buckets at +0x29c8 (destroyed in line): the hash, the name, the object
 * it owns, the next. The entry deletes its object, then its name is
 * released. */
struct Entry013480b0 /* derived name */
{
    ~Entry013480b0()
    {
        delete object;
    }

    u32 hash;               /* +0x0 */
    Name name;              /* +0x4 */
    Object013480b0 *object; /* +0x8 */
    Entry013480b0 *next;    /* +0x10 */
};

/* derived names: an entry of the inner tables of 24 buckets, 0x18 bytes:
 * the hash, the name, 8 bytes not traced, the next */
struct InnerEntry013481a0 /* derived name */
{
    u32 hash;  /* +0x0 */
    Name name; /* +0x4 */
    u8 unknown8[0x8];
    InnerEntry013481a0 *next; /* +0x10 */
};

/* derived names: an entry of the five tables of 256 buckets from +0x28 of
 * Object016a79b0: the hash, the name, a table of its own it deletes (its
 * destructor inlined, then operator delete), the next. The table is deleted
 * before the name is released. */
struct Entry013481a0 /* derived name */
{
    ~Entry013481a0()
    {
        delete table;
    }

    u32 hash;                                 /* +0x0 */
    Name name;                                /* +0x4 */
    NameTable<InnerEntry013481a0, 24> *table; /* +0x8 */
    Entry013481a0 *next;                      /* +0x10 */
};

/* derived names: an entry of the table of 256 buckets at +0x2a40 of
 * Object016a79b0: the hash, the name, a list of names of its own it deletes
 * (the names released, the block given back, then operator delete), the
 * next. The list is deleted before the name is released. */
struct Entry01347f20 /* derived name */
{
    ~Entry01347f20()
    {
        delete names;
    }

    u32 hash;                   /* +0x0 */
    Name name;                  /* +0x4 */
    Array01343a80<Name> *names; /* +0x8 */
    Entry01347f20 *next;        /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16a79b0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00293900 and its
 * destructor FUN_00293bf0), derived from Object016b9108. Its tables are
 * traced where the destructor tears them down, the last first: the table of
 * lists at +0x2a40 (FUN_01347f20 empties it), the table of 10 buckets at
 * +0x29c8 (in line), the two of 12 buckets (FUN_013480b0) and the five of
 * tables (FUN_013481a0 empties each). The destructor is the class's key
 * function (leaf_00293bf0.cpp), so that unit emits the vtable and the
 * destructors. */
class Object016a79b0 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016a79b0();

  private:
    u8 unknown24[0x4];
    NameTable<Entry013481a0, 256> tables28;   /* +0x28 */
    NameTable<Entry013481a0, 256> tables848;  /* +0x848 */
    NameTable<Entry013481a0, 256> tables1068; /* +0x1068 */
    NameTable<Entry013481a0, 256> tables1888; /* +0x1888 */
    NameTable<Entry013481a0, 256> tables20a8; /* +0x20a8 */
    NameTable<Entry013480b0, 12> objects28c8; /* +0x28c8 */
    NameTable<Entry013480b0, 12> objects2948; /* +0x2948 */
    NameTable<Entry013480b0, 10> objects29c8; /* +0x29c8 */
    u8 unknown2a38[0x8];
    NameTable<Entry01347f20, 256> lists2a40; /* +0x2a40 */
};

#endif
