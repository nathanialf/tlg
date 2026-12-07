/* src/include/tlg_game_object016a9838.h: the class whose vtable is at 0x16a9838
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A9838_H
#define TLG_GAME_OBJECT016A9838_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_record00415bb0.h"

/* derived names: the 48-byte entries of the array at +0x6c8 below, each
 * destroyed through its vtable's slot 0, with the records at +0x10 */
class Entry00415bb0 /* derived name */
{
  public:
    virtual ~Entry00415bb0();

    u8 unknown8[0x8];
    Record00415bb0 *records; /* +0x10 */
    u8 unknown18[0x18];
};

/* derived names: the 0x1c-byte records of the array at +0x7c8 below, a
 * name first */
struct Named00415d50 /* derived name */
{
    Name name; /* +0x0 */
    u8 unknown4[0x18];
};

/* derived names: an entry of the table at +0x410 below, 0x18 bytes: the
 * hash, the name (the only part with a destructor: the table's teardown
 * drops it alone, 0x4153f0), a value of 8 bytes not traced, the next entry */
struct Entry016a9838_410 /* derived name */
{
    u32 hash;                /* +0x0 */
    Name name;               /* +0x4 */
    u64 value;               /* +0x8 */
    Entry016a9838_410 *next; /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16a9838
 * (config/vtables.derived.base.txt, stored by FUN_00412a80 FUN_004143d0), 0x800 bytes
 * (`mov edi, 0x800` before operator new in its creator FUN_00407f70),
 * derived from Object016b9108 (its complete destructor FUN_004143d0 ends
 * with that class's destructor in line and stores no other vptr). Its
 * constructor FUN_00412a80 is not written; the fields are traced where the
 * complete destructor tears them down, the last first. FUN_00415d30, slot
 * 1, is the deleting destructor. */
class Object016a9838 : public Object016b9108 /* derived name */
{
  public:
    Object016a9838(const Name &name); /* FUN_00412a80 */
    virtual ~Object016a9838();

    /* 0x415bb0: each entry's records deleted, then the entries destroyed and
     * the count cleared (the block kept) */
    void clearEntries(); /* derived name */

    /* 0x415d50 (called by FUN_003fcc60, FUN_00412a80 and FUN_0041c7c0) */
    void clear(); /* derived name */

    /* the counters cleared, the value at +0x6e0 copied to +0x6e4, then
     * clear() (inlined in Object016a96d0's slot 9, FUN_003fcc60, in this
     * order: `mov dword [rdi+0x28c], 0` to `call 0x415d50`) */
    void restart() /* derived name */
    {
        unknown28c = 0;
        unknown728 = 0;
        unknown638 = 0;
        unknown734 = 0;
        unknown6e4 = unknown6e0;
        unknown72c = 0;
        unknown374 = 0;
        unknown35c = 0;
        clear();
    }

  private:
    u8 unknown24[0xc];
    Ref00503fb0<Object016b9108> reference30; /* +0x30 */
    u8 unknown38[0x10];
    Array05943280<Name> names48; /* +0x48 */
    u8 unknown60[0xf8];
    Name name158; /* +0x158 */
    u8 unknown15c[0xac];
    Ref00503fb0<Object016b9108> reference208; /* +0x208 */
    u8 unknown210[0x7c];
    int unknown28c; /* +0x28c */
    u8 unknown290[0x10];
    Ref00503fb0<Object016b85e0> node2a0; /* +0x2a0 */
    Ref00503fb0<Object016b85e0> node2a8; /* +0x2a8 */
    u8 unknown2b0[0x8];
    Ref00503fb0<Object016b85e0> node2b8; /* +0x2b8 */
    u8 unknown2c0[0x80];
    Ref00503fb0<Object016b85e0> node340; /* +0x340 */
    u8 unknown348[0x14];
    int unknown35c;                      /* +0x35c */
    Ref00503fb0<Object016b85e0> node360; /* +0x360 */
    Ref00503fb0<Object016b85e0> node368; /* +0x368 */
    u8 unknown370[0x4];
    int unknown374;                      /* +0x374 */
    Ref00503fb0<Object016b85e0> node378; /* +0x378 */
    u8 unknown380[0x18];
    Ref00503fb0<Object016b9108> reference398; /* +0x398 */
    Ref00503fb0<Object016b9108> reference3a0; /* +0x3a0 */
    Name name3a8;                             /* +0x3a8 */
    u8 unknown3ac[0x64];
    NameTable<Entry016a9838_410, 64> table410; /* +0x410 */
    Ref00503fb0<Object016b9108> reference630;  /* +0x630 */
    int unknown638;                            /* +0x638 */
    u8 unknown63c[0x34];
    Name name670;                         /* +0x670 */
    Array05943280<Name> names678;         /* +0x678 */
    Array05943280<Name> names690;         /* +0x690 */
    Array05943280<Name> names6a8;         /* +0x6a8 */
    int unknown6c0;                       /* +0x6c0 */
    int unknown6c4;                       /* +0x6c4 */
    Array05943280<Entry00415bb0> entries; /* +0x6c8 */
    int unknown6e0;                       /* +0x6e0 */
    int unknown6e4;                       /* +0x6e4: +0x6e0's value, set by restart() */
    u8 unknown6e8[0x40];
    int unknown728; /* +0x728 */
    int unknown72c; /* +0x72c */
    u8 unknown730[0x4];
    int unknown734;                           /* +0x734 */
    Ref00503fb0<Object016b9108> reference738; /* +0x738 */
    Ref00503fb0<Object016b9108> reference740; /* +0x740 */
    Ref00503fb0<Object016b9108> reference748; /* +0x748 */
    Name name750;                             /* +0x750 */
    Ref00503fb0<Object016b85e0> node758;      /* +0x758 */
    Ref00503fb0<Object016b85e0> node760;      /* +0x760 */
    u8 unknown768[0x8];
    Ref00503fb0<Object016b9108> reference770; /* +0x770 */
    u8 unknown778[0x18];
    Array05943280<Name> names790;               /* +0x790 */
    Array05943280<Array05943280<u32>> lists7a8; /* +0x7a8 */
    void *unknown7c0;                           /* +0x7c0 */
    Array05943280<Named00415d50> records7c8;    /* +0x7c8 */
    /* +0x7e0: plain values: the destructor frees the block alone, clear()
     * clears its count at +0x7e8 */
    Array05943280<u32> values7e0;
    u8 unknown7f8[0x8];
};

#endif
