/* src/include/tlg_game_object016b1e98.h: the class whose vtable is at
 * 0x16b1e98, derived from Object016c81c0 (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B1E98_H
#define TLG_GAME_OBJECT016B1E98_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_mutex.h"
#include "tlg_game_node.h"
#include "tlg_game_object016c81c0.h"
#include "tlg_game_part0134af20.h"
#include "tlg_game_object016bdb18.h"

/* derived names: the counted objects the array at +0x220 of the class below
 * refers to; nothing of them is traced but their base (the array's
 * destructor is held in line, one call site of its own) */
class Item016b1e98 : public Object016b9108 /* derived name */
{
};

/* derived names: an array of elements with no destructor and two ints after
 * it, 0x20 bytes, all cleared by the constructor 0xa43660 (the allocator's
 * index at +0x10, the lock word at +0x14, then `mov dword [r15+0xe8], 0;
 * mov dword [r15+0xec], 0`); only the block is given back. The element
 * type is not traced. */
struct Table016b1e98 /* derived name */
{
    Array01343a80<u32> values; /* +0x0 */
    u32 unknown18;             /* +0x18 */
    u32 unknown1c;             /* +0x1c */
};

/* derived names: the class whose vtable is at 0x16b1e98
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00a43660
 * and its complete destructor FUN_00a43ff0), over Object016c81c0 (0x98
 * bytes). The one object is held by the pointer at 0x5827b50, which the
 * destructor clears (the script functions of leaf_00a44f20.cpp,
 * leaf_00a44f70.cpp, leaf_00a45c20.cpp and leaf_00a45c90.cpp read it through
 * views of their own). The fields are typed from the destructor and from the
 * constructor's stores: the records are Member013455b0 (each built by
 * FUN_013455b0 in the constructor, 16-byte aligned in the object: 0x290,
 * 0x390, 0x5c20); the four at +0x5c20 are built by four calls and released
 * as four, the 128 at +0x390 by a loop. The untraced runs are cleared by the
 * constructor and have no destructor. */
class Object016b1e98 : public Object016c81c0 /* derived name */
{
  public:
    Object016b1e98(const Name &name); /* FUN_00a43660, not written */
    virtual ~Object016b1e98();
    /* its fourteen script functions registered, then its links made
     * (FUN_00a44ab0, leaf_00a44ab0.cpp; called by FUN_001db8b0) */
    void setUp(); /* derived name */

  private:
    u32 unknown98;         /* +0x98 */
    u32 unknown9c;         /* +0x9c */
    Mutex013847e0 mutex;   /* +0xa0 */
    u8 unknownb8[0x18];    /* +0xb8: made by FUN_0138c3b0 in the constructor; not traced */
    Table016b1e98 tabled0; /* +0xd0 */
    u8 unknownf0[0x18];
    Table016b1e98 table108; /* +0x108 */
    u8 unknown128[0x18];
    Table016b1e98 table140; /* +0x140 */
    u8 unknown160[0x18];
    Table016b1e98 table178; /* +0x178 */
    u8 unknown198[0x18];
    Table016b1e98 table1b0; /* +0x1b0 */
    u8 unknown1d0[0x18];
    Table016b1e98 table1e8;                                   /* +0x1e8 */
    Array01343a80<Ref00503fb0<Object016b9108>> references208; /* +0x208 */
    Array01343a80<Ref00503fb0<Item016b1e98>> items220;        /* +0x220 */
    /* +0x238: the links setUp makes, set by compare-and-swap and linked by
     * reference (FUN_00c633b0) */
    AtomicRef0045c470<Object016bdb18> held238;
    Array01343a80<Ref00503fb0<Object016b9108>> references240; /* +0x240 */
    Array01343a80<Ref00503fb0<Object016b9108>> references258; /* +0x258 */
    Array01343a80<Ref00503fb0<Object016b9108>> references270; /* +0x270 */
    u8 unknown288[0x8];
    Member013455b0 member290;                                 /* +0x290 */
    Array01343a80<Ref00503fb0<Object016b9108>> references340; /* +0x340 */
    Array01343a80<Ref00503fb0<Object016b9108>> references358; /* +0x358 */
    Array01343a80<Ref00503fb0<Object016b9108>> references370; /* +0x370 */
    u8 unknown388[0x8];
    Member013455b0 members390[128]; /* +0x390 */
    u8 unknown5b90[0x18];
    /* the strings of leaf_00a45c20.cpp (their count at +0x5bb0) */
    Array01343a80<u32> strings5ba8;          /* +0x5ba8 */
    Ref00503fb0<Object016b9108> held5bc0[5]; /* +0x5bc0 */
    /* emptied to no capacity first by the destructor; 8-byte elements
     * with no destructor (the reallocation's alignment of 8) */
    Array01343a80<u64> values5be8; /* +0x5be8 */
    Array01343a80<u64> values5c00; /* +0x5c00 */
    u8 unknown5c18[0x8];
    Member013455b0 members5c20[4]; /* +0x5c20 */
    u8 unknown5ee0[0x40];
    u32 unknown5f20; /* +0x5f20: zero from the constructor */
    u8 unknown5f24[0x4];
    AtomicRef0045c470<Object016b9108> held5f28; /* +0x5f28 */
};

#endif
