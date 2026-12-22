/* src/include/tlg_game_record00c71690.h: a record built on its callers'
 * stacks, FUN_00c71690 its constructor and FUN_00c718e0 its destructor
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD00C71690_H
#define TLG_GAME_RECORD00C71690_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: one of the record's lists: a locked array and an int
 * cleared with it */
template <class T>
struct List00c71690 /* derived name */
{
    List00c71690() : unknown18(0) {}

    Array01343a80<T> array; /* +0x0 */
    int unknown18;          /* +0x18 */
};

/* derived names: a place that refers to a name, 0x18 bytes of the general
 * heap, the places of one name linked (FUN_00c781c0 makes one and puts it
 * before the name's others at 0xc78930) */
struct Place00c781c0 /* derived name */
{
    void *data;          /* +0x0 */
    Place00c781c0 *next; /* +0x8 */
    bool unknown10;      /* +0x10 */
};

/* derived names: an entry of the record's table, 0x18 bytes: the hash (the
 * name's index) at +0x0, the name at +0x4, its places, the next entry */
struct Entry00c7abc0 /* derived name */
{
    Entry00c7abc0() {}

    ~Entry00c7abc0()
    {
        delete value;
    }

    u32 hash;             /* +0x0 */
    Name name;            /* +0x4 */
    Place00c781c0 *value; /* +0x8 */
    Entry00c7abc0 *next;  /* +0x10 */
};

/* derived names: a 0x548-byte record built on its callers' stacks
 * (FUN_001db8b0 at 0x1dbcdc and 0x1dbe53, FUN_00a26280, FUN_00a267c0,
 * FUN_00a26970, FUN_00d44e50, FUN_00d45610): the names, the objects and the
 * places of the names a binary object file is written from (FUN_00c747e0
 * writes the lists' counts and strings) */
class Record00c71690 /* derived name */
{
  public:
    Record00c71690();
    ~Record00c71690(); /* FUN_00c718e0 */

    void clear(); /* derived name: FUN_00c71cf0 */

    List00c71690<Name> names0;                           /* +0x0 */
    List00c71690<Name> names20;                          /* +0x20 */
    List00c71690<Name> names40;                          /* +0x40 */
    List00c71690<Ref00503fb0<Object016b9108>> objects60; /* +0x60 */
    List00c71690<Ref00503fb0<Object016b9108>> objects80; /* +0x80 */
    List00c71690<Ref00503fb0<Object016b9108>> objectsA0; /* +0xa0 */
    List00c71690<Ref00503fb0<Object016b9108>> objectsC0; /* +0xc0 */
    List00c71690<Name> namesE0;                          /* +0xe0 */
    u64 unknown100;                                      /* +0x100 */
    u64 unknown108;                                      /* +0x108 */
    u64 unknown110;                                      /* +0x110 */
    Name name118;                                        /* +0x118 */
    u32 size;                                            /* +0x11c */
    NameTable<Entry00c7abc0, 128> places;                /* +0x120 */
    int unknown540;                                      /* +0x540 */
};

#endif
