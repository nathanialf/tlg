/* src/include/tlg_game_object016b3730.h: the soldier AI mode whose vtable is
 * at 0x16b3730, one of the states FUN_00abf490 builds (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B3730_H
#define TLG_GAME_OBJECT016B3730_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_object00abf490.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"

/* derived names: an entry of the table at 0x582ba10 the mode looks its key
 * up in, 0x14 bytes (`add rcx, 0x14`), ended by a key of -1; the int at +0x4
 * becomes the mode's +0x24 (0xac64ad). The file's initializer (FUN_00ac7420)
 * sets twelve: two interned names at +0x8 and +0xc (FUN_013baad0's results)
 * and an int at +0x10 (-1, 0x19, 0x5c or 0); the table's destructor
 * (FUN_00ac7b90) releases +0xc, then +0x8, of each */
struct Entry0582ba10 { /* derived name */
    int key;           /* +0x0 */
    int value;         /* +0x4 */
    Name name8;        /* +0x8 */
    Name namec;        /* +0xc */
    int unknown10;     /* +0x10 */
};

/* derived names: the record at +0x390 of the soldier (Record00469b70's
 * view, tlg_game_component00469b70.h): a key at +0xc (negative for none),
 * its kind at +0x10 (9 and 10 have keys of their own, 101 and 100), a
 * float at +0x28 and four flags the mode's slots 5 and 7 read */
struct Order016b3730 { /* derived name */
    u8 unknown0[0xc];
    int key;  /* +0xc */
    int kind; /* +0x10 */
    u8 unknown14[0x14];
    float unknown28; /* +0x28 */
    u8 unknown2c[0x2];
    u8 unknown2e; /* +0x2e */
    u8 unknown2f[0x3];
    u8 unknown32; /* +0x32 */
    u8 unknown33; /* +0x33 */
    u8 unknown34; /* +0x34 */
};

/* derived names: the object at +0x348 of the soldier: the soldier's
 * position copied to +0xc0 and its int at +0x520 to +0x3c */
struct Part016b3730_348 { /* derived name */

    void set(const Float4A &position, int value) /* derived name */
    {
        unknownc0 = position;
        unknown3c = value;
    }

    u8 unknown0[0x3c];
    int unknown3c; /* +0x3c */
    u8 unknown40[0x80];
    Float4A unknownc0; /* +0xc0 */
};

/* derived names: the soldier the modes act on, the owner (+0x0) of the
 * object FUN_00abf490 builds, as the modes read it: Object016a9a38
 * (tlg_game_object016a9a38.h), its node at +0x28, "pos" and "dirXZ" at
 * +0x50 and +0x70 (Object016a9990's), the references at +0x348, +0x358 and
 * +0x390 and the names at +0x39c and +0x3b0 */
struct Soldier016b3730 { /* derived name */
    u8 unknown0[0x28];
    Object016b85e0 *node; /* +0x28 */
    u8 unknown30[0x20];
    Float4A pos; /* +0x50 */
    u8 unknown60[0x10];
    Float4A dirXZ; /* +0x70 */
    u8 unknown80[0x1e0];
    Float4A unknown260; /* +0x260: "pos" kept when the mode starts */
    Float4A unknown270; /* +0x270: "dirXZ" kept when the mode starts */
    u8 unknown280[0xc8];
    Part016b3730_348 *part348; /* +0x348 */
    u8 unknown350[0x8];
    Object016b9108 *unknown358; /* +0x358 */
    u8 unknown360[0x30];
    Order016b3730 *order; /* +0x390 */
    u8 unknown398[0xf4];
    bool unknown48c; /* +0x48c: set when the mode starts */
    u8 unknown48d[0x93];
    int unknown520; /* +0x520 */
    u8 unknown524[0x4b8];
    u8 unknown9dc; /* +0x9dc */
    u8 unknown9dd[0x38b];
    Object016b9108 *unknownd68; /* +0xd68 */
};

/* derived names: the mode whose vtable is at 0x16b3730 (config/
 * vtables.derived.base.txt, stored by FUN_00abf490), "AIMODE_SOL_Init"
 * (slot 3, leaf_00ac7410.cpp): slot 2 is FUN_00ac6220, slot 5
 * FUN_00ac6280 (it starts), slot 7 FUN_00ac7130 (it ends). Seen here
 * through the fields its slots read; the vptr at +0x0 */
struct Mode016b3730 { /* derived name */
    u8 unknown0[0x8];
    Object00abf490 *owner; /* +0x8 */
    u8 unknown10[0x8];
    const Entry0582ba10 *entry; /* +0x18: from the table at 0x582ba10 */
    float unknown20;            /* +0x20: -1.0f when the mode starts */
    int unknown24;              /* +0x24: the entry's value */
    bool unknown28;             /* +0x28 */

    Soldier016b3730 *soldier() const
    {
        return static_cast<Soldier016b3730 *>(owner->owner);
    }
};

void FUN_00ac6280(Mode016b3730 *self); /* derived name */

#endif
