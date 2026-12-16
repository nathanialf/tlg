/* src/include/tlg_game_object016b2d80.h: the class whose vtable is at
 * 0x16b2d80, derived from Object016b9108, and the entries of its tables
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B2D80_H
#define TLG_GAME_OBJECT016B2D80_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a79b0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_part0134af20.h"

/* derived names: an entry of the inner tables of 16 buckets, 0x38 bytes:
 * the hash, the name, 0x28 bytes not traced, the next */
struct InnerEntry0138e430 { /* derived name */
    u32 hash;               /* +0x0 */
    Name name;              /* +0x4 */
    u8 unknown8[0x28];
    InnerEntry0138e430 *next; /* +0x30 */
};

/* derived names: an entry of a table of 64 buckets of the objects
 * FUN_00aa3b20 and FUN_00aa4880 destroy: the hash, the name, a table of its own it deletes
 * (its destructor inlined, then operator delete), the next. The table is
 * deleted before the name is released. */
struct Entry0138e430 { /* derived name */

    ~Entry0138e430()
    {
        delete table;
    }

    u32 hash;                                 /* +0x0 */
    Name name;                                /* +0x4 */
    NameTable<InnerEntry0138e430, 16> *table; /* +0x8 */
    Entry0138e430 *next;                      /* +0x10 */
};

/* derived names: an entry of the class's tables of 256 buckets at +0x120
 * and +0x1160: the hash, two names, the next (both tables emptied in line
 * by the destructor, the second name released first) */
struct Entry016b2d80 {   /* derived name */
    u32 hash;            /* +0x0 */
    Name name;           /* +0x4 */
    Name value;          /* +0x8 */
    Entry016b2d80 *next; /* +0x10 */
};

/* derived names: a record of the array at +0x1de0, 0x50 bytes (`lea r15,
 * [rbx+rbx*4]; shl r15, 4`): a name and, at +0x30, an array of elements
 * with no destructor, released first; the rest is not traced */
struct Record016b2d80 { /* derived name */
    Name name;          /* +0x0 */
    u8 unknown4[0x2c];
    Array01343a80<u32> values; /* +0x30 */
    u8 unknown48[0x8];
};

/* derived names: the class whose vtable is at 0x16b2d80
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00aa3600
 * and its complete destructor FUN_00aa3b20), derived from Object016b9108.
 * The fields are typed from the destructor and the constructor's stores;
 * the records at +0xf0 are made with new[] (the count in the 16-byte cookie
 * before them, `mov rax, [rcx-8]`, the block at `rcx-0x10` given to operator
 * delete[]). The untraced runs have no destructor. */
class Object016b2d80 : public Object016b9108 /* derived name */
{
  public:
    Object016b2d80(const Name &name); /* FUN_00aa3600, not written */
    virtual ~Object016b2d80();

  private:
    u8 unknown24[0x4];
    Ref00503fb0<Object016b9108> held28; /* +0x28 */
    Ref00503fb0<Object016b9108> held30; /* +0x30 */
    Ref00503fb0<Object016b9108> held38; /* +0x38 */
    Ref00503fb0<Object016b9108> held40; /* +0x40 */
    Ref00503fb0<Object016b9108> held48; /* +0x48 */
    Ref00503fb0<Object016b9108> held50; /* +0x50 */
    Ref00503fb0<Object016b9108> held58; /* +0x58 */
    Ref00503fb0<Object016b9108> held60; /* +0x60 */
    u8 unknown68[0x38];
    Array01343a80<Ref00503fb0<Object016b9108>> referencesa0; /* +0xa0 */
    Array01343a80<Ref00503fb0<Object016b9108>> referencesb8; /* +0xb8 */
    Ref00503fb0<Object016b9108> heldd0;                      /* +0xd0 */
    Name named8;                                             /* +0xd8 */
    Name namedc;                                             /* +0xdc */
    Name namee0;                                             /* +0xe0 */
    u8 unknowne4[0x8];
    Name nameec;                                             /* +0xec */
    Member013455b0 *membersf0;                               /* +0xf0 */
    Array01343a80<Ref00503fb0<Object016b9108>> referencesf8; /* +0xf8 */
    Name name110;                                            /* +0x110 */
    Name name114;                                            /* +0x114 */
    u8 unknown118[0x8];
    NameTable<Entry016b2d80, 256> entries120;  /* +0x120 */
    NameTable<Entry01347f20, 256> lists940;    /* +0x940 */
    NameTable<Entry016b2d80, 256> entries1160; /* +0x1160 */
    u8 unknown1980[0x8];
    NameTable<Entry0138e430, 64> tables1988; /* +0x1988 */
    NameTable<Entry0138e430, 64> tables1ba8; /* +0x1ba8 */
    u8 unknown1dc8[0x18];
    Array01343a80<Record016b2d80> records1de0; /* +0x1de0 */
    u8 unknown1df8[0x8];
    Name name1e00; /* +0x1e00 */
    u8 unknown1e04[0x2c];
    Array01343a80<u32> values1e30; /* +0x1e30 */
    u8 unknown1e48[0x18];
    Member013455b0 member1e60;     /* +0x1e60 */
    Array01343a80<u32> values1f10; /* +0x1f10 */
    Name name1f28;                 /* +0x1f28 */
    Name name1f2c;                 /* +0x1f2c */
};

#endif
