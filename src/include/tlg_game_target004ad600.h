/* src/include/tlg_game_target004ad600.h: the two arguments of the handlers
 * FUN_004acae0 stores in its table from 0x57d74c0 ("Marker.fire.enter" and
 * on; game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TARGET004AD600_H
#define TLG_GAME_TARGET004AD600_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object004ac9b0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016bdb18.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016b3ae8.h"
#include "tlg_game_nametable.h"
#include "tlg_math.h"

/* derived names: a handler's first argument (leaf_004ad600.cpp's self): the
 * name at +0x14 is what FUN_004ab790 looks up in the target */
struct Object004ad600 { /* derived name */
    u8 unknown0[0x14];
    Name unknown14; /* +0x14 */
};

/* derived names: an entry of the table at +0x48 of Object016a9fe8 (16
 * buckets of 0x18 bytes: `mov dword [r15+0xdc], 0x18` in the constructor
 * FUN_004aad20); only its name is released by the destructor */
struct Entry016a9fe8_48 { /* derived name */
    u32 hash;
    Name name;              /* +0x4 */
    void *value;            /* +0x8: not traced */
    Entry016a9fe8_48 *next; /* +0x10 */
};

/* derived names: an entry of the table at +0x108 FUN_004ab790 searches (16
 * buckets of 0x18 bytes, `mov dword [r15+0x19c], 0x18`): two names, the
 * one at +0x8 released first by the destructor */
struct Entry016a9fe8_108 { /* derived name */
    u32 hash;
    Name name;               /* +0x4 */
    Name value;              /* +0x8 */
    Entry016a9fe8_108 *next; /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16a9fe8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_004aad20
 * and its destructor FUN_004aafd0), derived from Object01343880: slots 7
 * and 8 override the base's (FUN_004ac3d0, FUN_004ac8d0). The handlers
 * FUN_004acae0 stores in its table from 0x57d74c0 ("Marker.fire.enter" and
 * on) take it as their second argument. Four objects at +0xe8 to +0x100
 * (set in a loop of four by the constructor), one for each of
 * "Marker.fire1.enter" to "Marker.fire4.enter" (FUN_004ad230, FUN_004ad2f0,
 * FUN_004ad3b0, FUN_004ad470), each tested for the type D_57d76f8 points to;
 * the map FUN_004ab790 searches is at +0x108. "Marker.firerange.enter"
 * (FUN_004ad530) sets the bool at +0x1a8 and reads the two floats after it
 * from self's name ("leave", FUN_004ad5f0, clears it; "Marker.settime.enter",
 * FUN_004ad750, reads them too); "Marker.clearlaunch.enter" (FUN_004ad6b0)
 * empties the two arrays at +0x1b8 and +0x1d0, the objects of the first
 * deleted. The destructor is the class's key function (leaf_004ac8d0.cpp),
 * so that unit emits the vtable. */
class Object016a9fe8 : public Object01343880 /* derived name */
{
  public:
    /* FUN_004aad20 (leaf_004ac8d0.cpp) */
    Object016a9fe8(const Name &name);
    virtual ~Object016a9fe8();
    /* slot 7, FUN_004ac3d0: named as the base's slot is; not traced */
    virtual void FUN_001af750();
    /* slot 8, FUN_004ac8d0 (leaf_004ac8d0.cpp): named as the base's slot is */
    virtual void slot8();

    int unknown34; /* +0x34: not traced */
    /* +0x38: a counted reference to an object of links and its name at
     * +0x40, given up by FUN_004ab640 (leaf_004ab640.cpp), which hands it
     * to FUN_00c63970 */
    AtomicRef0045c470<Object016bdb18> reference;
    Name name;                                 /* +0x40 */
    NameTable<Entry016a9fe8_48, 16> table48;   /* +0x48 */
    Ref00503fb0<Object016b9108> fires[4];      /* +0xe8 */
    NameTable<Entry016a9fe8_108, 16> table108; /* +0x108 */
    bool unknown1a8;                           /* +0x1a8 */
    float unknown1ac;                          /* +0x1ac */
    float unknown1b0;                          /* +0x1b0 */
    /* +0x1b8 and +0x1d0: arrays with a lock each (tlg_game_array01343a80.h):
     * the constructor makes the words at +0x1cc and +0x1e4 free (0x4aae4c,
     * 0x4aae8c) */
    Array01343a80<Object004ac9b0 *> unknown1b8; /* +0x1b8 */
    Array01343a80<void *> unknown1d0;           /* +0x1d0: pointers not traced */
    /* +0x1e8: set while the manager's count at +0xc4 holds one for the
     * target (slot 8 lowers it and clears the flag) */
    bool unknown1e8;
};

/* derived names: gives up the target's counted reference (leaf_004ab640.cpp) */
void FUN_004ab640(Object016a9fe8 *self);

/* derived names: an entry of the manager's list at +0x0: two flags at +0xb
 * and +0xc (an entry with either set is passed over) and its object at
 * +0x80 (FUN_0046de30, "SoldierMission_GetSpellBulletEntityList", pushes
 * the objects of the others); the rest not traced */
struct Entry0046de30 { /* derived name */
    u8 unknown0[0xb];
    bool unknownb; /* +0xb */
    bool unknownc; /* +0xc */
    u8 unknownd[0x73];
    Object016b9108 *object80; /* +0x80 */
};

/* derived names: the record at +0x88 of the record at +0x900 of the record
 * at +0x38 of the object at 0x57c9390, the first argument of FUN_004ae010;
 * "Marker.fire.enter" (FUN_004ad190) hands it its own object at +0xa8 */
struct Manager004ae010 { /* derived name */
    /* +0x0: the entries, read under the array's lock at +0x14 (FUN_0046de30:
     * the count at +0x8, the block at +0x0 read again at each entry) */
    Array01343a80<Entry0046de30 *> entries;
    /* +0x18: the objects FUN_004ae010 and FUN_004ae230 make, appended under
     * the array's own lock (+0x2c) */
    Array01343a80<Object016b3ae8 *> objects18;
    u8 unknown30[0x48];
    /* +0x78 to +0xa0: five counted references another thread may replace,
     * cleared by FUN_004aebc0 when neither count at +0xc0 and +0xc4 is
     * above zero (leaf_004aebc0.cpp) */
    AtomicRef0045c470<Counted00c14bc0> held78; /* +0x78 */
    AtomicRef0045c470<Counted00c14bc0> held80; /* +0x80 */
    /* +0x88: a counted reference another thread may replace, cleared when
     * the count at +0xc8 runs out (Object016aec68's destructor,
     * leaf_00837640.cpp) */
    AtomicRef0045c470<Counted00c14bc0> held88;
    AtomicRef0045c470<Counted00c14bc0> held90; /* +0x90 */
    AtomicRef0045c470<Counted00c14bc0> held98; /* +0x98 */
    AtomicRef0045c470<Counted00c14bc0> heldA0; /* +0xa0 */
    /* +0xa8: the object "Marker.fire.enter" (FUN_004ad190) hands
     * FUN_004ae010, exchanged by FUN_004aeee0 */
    AtomicRef0045c470<Object016b9108> unknowna8;
    u8 unknownb0[0x10];
    int unknownC0;  /* +0xc0 */
    int unknownC4;  /* +0xc4 */
    int unknownC8;  /* +0xc8: lowered by Object016aec68's destructor */
    bool unknownCC; /* +0xcc: set, FUN_004ae010 and FUN_004ae230 make nothing */
};

/* derived name: the references cleared when neither count is above zero
 * (leaf_004aebc0.cpp) */
void FUN_004aebc0(Manager004ae010 *object);

/* the object FUN_004aeee0 sets at +0xa8, Value004aeee0
 * (tlg_game_object016b3ae8.h), is a class of its own over the counted one
 * (the pointer is converted before the exchange: AtomicRef0045c470's set) */

/* derived name: sets the manager's object at +0xa8 by compare-and-swap,
 * when there is one (leaf_004aeee0.cpp) */
void FUN_004aeee0(Manager004ae010 *manager, Value004aeee0 *value);

struct Record057c9390_38_900 { /* derived name */
    u8 unknown0[0x88];
    Manager004ae010 *unknown88; /* +0x88 */
    u8 unknown90[0x100];
    /* +0x190: the names of the soldiers whose parts are to drop, added
     * under the array's lock (FUN_0048acc0, "Soldier_AddDropSoldierParts":
     * `lock cmpxchg [r15+0x1a4]`, FUN_01344a20 given +0x190) */
    Array01343a80<Name> dropParts190; /* derived name */
};

struct Record057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    Record057c9390_38_900 *unknown900; /* +0x900 */
};

/* derived name: the record at +0x80 of the object at 0x57c9390: an object of
 * the class at 0x16b0468 that holds its flag at +0x3c is handed to
 * FUN_008e1020 by its destructor (FUN_008edf10) */
struct Manager008e1020; /* derived name */

struct Record057c9390 { /* derived name */
    u8 unknown0[0x38];
    Record057c9390_38 *unknown38; /* +0x38 */
    u8 unknown40[0x40];
    Manager008e1020 *unknown80; /* +0x80 */
};

extern Record057c9390 *D_57c9390;

/* derived name: the type the fire handlers' objects are tested for (the
 * record FUN_004adaf0 leaves for Object016aa098's constructor) */
extern Type00503fb0 *D_57d76f8;

/* the object leaf_01350fa0.cpp copies a value of; FUN_01352bb0 copies its
 * value at +0x120 */
struct Object01350fa0; /* derived name */

/* derived names: the object of the target's map at +0x108 under the name, or
 * null */
Object01350fa0 *FUN_004ab790(Object016a9fe8 *target, const Name &name); /* derived name */
void FUN_01352bb0(Float4A &value, Object01350fa0 *self);                /* derived name */
void FUN_004ae010(Manager004ae010 *manager, const Float4A &value,
                  Object016b9108 *object); /* derived name */

#endif
