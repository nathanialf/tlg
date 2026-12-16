/* src/include/tlg_game_object00431030.h: the soldier's component
 * (leaf_00431030.cpp's object) (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT00431030_H
#define TLG_GAME_OBJECT00431030_H

#include <stddef.h>

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: the object the record at +0x370 holds: slot 7 drops it */
class Held00431030 /* derived name */
{
  public:
    virtual void slot0();            /* derived name; not traced */
    virtual void slot1();            /* derived name; not traced */
    virtual void slot2();            /* derived name; not traced */
    virtual void slot3();            /* derived name; not traced */
    virtual void slot4();            /* derived name; not traced */
    virtual void slot5();            /* derived name; not traced */
    virtual void slot6();            /* derived name; not traced */
    virtual void slot7(int unknown); /* derived name; not traced */

    u8 unknown8[0xc];
    int unknown14; /* +0x14 */
};

/* derived names: the record at +0x370: the held object and its flag; its
 * state at +0x84 (leaf_00481010.cpp's State00469f90 reads it the same way) */
struct Record00431030 { /* derived name */

    /* the states a soldier is passed over in (the base's `bt` of 0x803 over
     * the state plus one: FUN_00467000 at 0x467123, FUN_00469f90, FUN_004477a0,
     * FUN_00482b90) */
    bool resting() const /* derived name */
    {
        return state84 == -1 || state84 == 0 || state84 == 10;
    }

    u8 unknown0[0x78];
    Held00431030 *unknown78; /* +0x78 */
    bool unknown80;          /* +0x80 */
    int state84;             /* +0x84 */
};

/* derived names: what +0x390 points to: flags at +0x36, +0x37 and +0x3c */
struct State00431030 { /* derived name */
    u8 unknown0[0x36];
    bool unknown36; /* +0x36: FUN_00467000 counts the soldiers with it or +0x3c set */
    bool unknown37; /* +0x37 */
    u8 unknown38[0x4];
    bool unknown3c; /* +0x3c */
};

/* derived names: a group of soldiers by name (FUN_00481c10 makes one of
 * 0x10 bytes): the name, how many soldiers of it have a name of their own
 * at +0x3e4, and their bits (the low five bits of +0x3a0) */
struct Record00458fe0 { /* derived name */

    explicit Record00458fe0(const Name &name) : name(name), count4(0), mask8(0) {}

    Name name;  /* +0x0 */
    int count4; /* +0x4 */
    u64 mask8;  /* +0x8 */
};

/* derived names: the soldier's component, as FUN_00431030, FUN_0045c530
 * (func_004a0450.cpp), FUN_00469060, FUN_00481ec0, FUN_00481c10 and
 * FUN_00458fe0 read it */
struct Object00431030 : Object01343880 { /* derived name */
    /* the group (FUN_00458fe0): its name copied to +0x3e4, the name at
     * 0x57d4f60 without one */
    void setRecord(Record00458fe0 *record);

    u8 unknown34[0x1c];
    Float4A
        position50; /* +0x50: FUN_00467000 sums it and copies it whole (`vmovaps` at 0x467346) */
    u8 unknown60[0x300];
    Object016b9108 *weapon;     /* +0x360: FUN_00431100 compares it with its weapon */
    int unknown368;             /* +0x368 */
    int unknown36c;             /* +0x36c */
    Record00431030 *unknown370; /* +0x370 */
    u8 unknown378[0x18];
    State00431030 *unknown390; /* +0x390: FUN_00481ec0 reads its flag at +0x37 */
    u8 unknown398[0x8];
    int number3a0; /* +0x3a0: its low five bits its slot's bit (FUN_00481ec0) */
    u8 unknown3a4[0x4];
    Record00458fe0 *record; /* +0x3a8 */
    u8 unknown3b0[0x34];
    Name name3e4; /* +0x3e4 */
    u8 unknown3e8[0xb0];
    bool unknown498; /* +0x498 */
    u8 unknown499[0x87];
    int unknown520; /* +0x520 */
};

static_assert(offsetof(Object00431030, record) == 0x3a8 &&
                  offsetof(Object00431030, name3e4) == 0x3e4 &&
                  offsetof(Object00431030, unknown498) == 0x498,
              "Object00431030");

/* the weapon held at +0x360 replaced (FUN_0045c530 passes the one picked up) */
void FUN_00431100(Object00431030 *self, Object016b9108 *weapon, int unknown2); /* derived name */

#endif
