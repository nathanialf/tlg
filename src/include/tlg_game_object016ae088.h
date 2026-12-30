/* src/include/tlg_game_object016ae088.h: the class whose vtable is at 0x16ae088
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AE088_H
#define TLG_GAME_OBJECT016AE088_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_creation.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_list0138c3b0.h"
#include "tlg_game_table00205f60.h"
#include "tlg_game_table0134fb80.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c81c0.h"

/* derived names: an entry of 24 bytes of the manager's list at +0x550,
 * found by its component (of the type D_57db090 points to) */
struct Entry008043f0 { /* derived name */

    bool operator==(const Object016b9108 *other) const
    {
        return component == other;
    }

    Object016b9108 *component; /* +0x0 */
    Object016b85e0 *sequence;  /* +0x8: the demo that put it there (FUN_00803ed0) */
    Object016b9108 *reference; /* +0x10: the reference it was put there for */
};

/* derived names: an entry of a table of 1024 buckets whose value is a
 * node held by a reference another thread may replace: the hash, the
 * name, the node, the next entry; 0x18 bytes (the table at +0xde0 of
 * Object016ae088; FUN_007f2ba0, leaf_007f2ba0.cpp) */
struct Entry007f2ba0 {                      /* derived name */
    u32 hash;                               /* +0x0 */
    Name name;                              /* +0x4 */
    AtomicRef0045c470<Object016b85e0> node; /* +0x8 */
    Entry007f2ba0 *next;                    /* +0x10 */
};

/* derived names: the kind of pool the reference at +0x2e98 refers to;
 * nothing of it is traced but its base */
class Pool007ec5a0 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16ae088
 * (config/vtables.derived.base.txt, stored by FUN_007eab50 FUN_007eb4f0), 0x2ea0 bytes
 * (`mov edi, 0x2ea0` before operator new in its creator FUN_007dfa30),
 * registered as "DemoManager" over "Task" (its fields' names below are the
 * registration's where they carry no address), derived from Object016c81c0 (its constructor 0x7eab50 first calls 0xd68470, that
 * class's constructor). The members are
 * typed from the complete destructor 0x7eb4f0 (leaf_007eb4f0.cpp, the
 * class's key function), which first has FUN_007ec5a0 give the pool up and
 * empty the list (leaf_007ec5a0.cpp), then tears the members down last
 * first and tail-calls the base's (0x7ec590); FUN_007ec6e0, slot 1, is the
 * deleting one. The untraced runs have no destructor. */
class Object016ae088 : public Object016c81c0 /* derived name */
{
  public:
    Object016ae088(const Name &name); /* 0x7eab50, its row named after it (D15) */
    virtual ~Object016ae088();

    Name name98;                                             /* +0x98 */
    Name defValue;                                           /* +0x9c */
    ObjectList00ce2900<LinkedEntity0138c3b0> lista0;         /* +0xa0 */
    Array01343a80<Ref00503fb0<Object016b9108>> DemoUseChara; /* +0xd8: 0x134f620 */
    Array01343a80<u32> valuesf0;                             /* +0xf0: its block alone */
    AtomicRef0045c470<Object016b9108> held108;               /* +0x108 */
    AtomicRef0045c470<Object016b9108> held110;               /* +0x110 */
    AtomicRef0045c470<Object016b9108> held118;               /* +0x118 */
    AtomicRef0045c470<Object016b9108> held120;               /* +0x120 */
    AtomicRef0045c470<Object016b9108> held128;               /* +0x128 */
    Table0134fb80 table130;                                  /* +0x130 */
    /* +0x550: the components whose names the sequences keep (leaf_008043f0.cpp) */
    Array01343a80<Entry008043f0> entries550;
    int playingCharaNum; /* +0x568 */
    u8 unknown56c[0x4];
    /* +0x570: names under strings (FUN_007f3430 adds to it: entries of 0x18
     * bytes, the name at +0xc). Emptied by the destructor, each entry's name
     * copied and the copy dropped before the pool's lock (0x7ebec8 to
     * 0x7ebf08), as the shared table gives its values up */
    Table00205f60<Name, 128> table570;
    Array01343a80<Name> equipmentList;    /* +0x990 */
    Table0134fb80 table9a8;               /* +0x9a8 */
    Array01343a80<Name> namesdc8;         /* +0xdc8 */
    NameTable<Entry007f2ba0, 1024> nodes; /* +0xde0 */
    int playable;                         /* +0x2e00 */
    int forcePlayable;                    /* +0x2e04 */
    /* +0x2e08: sixteen names, released last first (0x7eb632 to 0x7eba10) */
    Name name2e08;        /* +0x2e08 */
    Name Arico_MshName;   /* +0x2e0c */
    Name Soldier_MshName; /* +0x2e10 */
    Name name2e14;        /* +0x2e14 */
    Name name2e18;        /* +0x2e18 */
    Name name2e1c;        /* +0x2e1c */
    Name name2e20;        /* +0x2e20 */
    Name Arico_SklName;   /* +0x2e24 */
    Name Soldier_SklName; /* +0x2e28 */
    Name name2e2c;        /* +0x2e2c */
    Name name2e30;        /* +0x2e30 */
    Name name2e34;        /* +0x2e34 */
    Name name2e38;        /* +0x2e38 */
    Name name2e3c;        /* +0x2e3c */
    Name name2e40;        /* +0x2e40 */
    Name regionName;      /* +0x2e44 */
    u8 unknown2e48[0x8];
    Float4A regionOffsetPos; /* +0x2e50 */
    Float4A regionOffsetRot; /* +0x2e60 */
    /* +0x2e70: links with room for 64, made and linked by FUN_007ec700 */
    AtomicRef0045c470<Object016bdb18> held2e70;
    int unknown2e78;       /* +0x2e78: counted up at 0x7efbfc */
    int unknown2e7c;       /* +0x2e7c: the last +0x2e80 seen (0x7f1076) */
    int unknown2e80;       /* +0x2e80: 1 set at 0x800223, 0 at 0x7fd749 */
    int cmdToScript;       /* +0x2e84 */
    int setupByScript;     /* +0x2e88 */
    int isBoyAnimePlaying; /* +0x2e8c: 0 again once FUN_007f1290 has run */
    /* +0x2e90: bit 0 set by the script function "MSC_Demo_Stop" (0x8d8e50),
     * tested at 0x7ef9a6 */
    int flags;
    /* +0x2e94: bit 0 and bit 1 read by FUN_008028b0, bit 2 at 0x7fd345,
     * bit 3 turns on FUN_007f3190's log, bit 4 at 0x7ef13e */
    int dbgFlags;

    void FUN_007f3190(const char *format, ...); /* derived name: the log, on by bit 3 */
    PoolRef01343090<Pool007ec5a0> pool2e98;     /* +0x2e98 */
};

/* derived name: the initialise step, called by the game's start (0x1ddcfa;
 * leaf_007ec700.cpp) */
void FUN_007ec700(Object016ae088 *self); /* derived name */

/* derived name: every demo's functions put back, the characters' nodes let
 * go, the first table and the list at +0x550 emptied (leaf_007f1290.cpp) */
void FUN_007f1290(Object016ae088 *self); /* derived name */

/* derived name: the command 3 given to the demo of a name, or to every
 * demo for none (leaf_007f14a0.cpp) */
void FUN_007f14a0(Object016ae088 *self, const Name *name); /* derived name */

/* derived name: the pool given up and the list emptied, the first step of
 * the destructor (leaf_007ec5a0.cpp) */
void FUN_007ec5a0(Object016ae088 *self); /* derived name */

#endif
