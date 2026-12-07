/* src/include/tlg_game_object00431030.h: the soldier's component
 * (leaf_00431030.cpp's object) (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT00431030_H
#define TLG_GAME_OBJECT00431030_H

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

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

/* derived names: the record at +0x370: the held object and its flag */
struct Record00431030 { /* derived name */
    u8 unknown0[0x78];
    Held00431030 *unknown78; /* +0x78 */
    bool unknown80;          /* +0x80 */
};

/* derived names: what +0x390 points to: a flag at +0x37 */
struct State00431030 { /* derived name */
    u8 unknown0[0x37];
    bool unknown37; /* +0x37 */
};

/* derived names: the soldier's component, as FUN_00431030, FUN_0045c530
 * (func_004a0450.cpp), FUN_00469060 and FUN_00481ec0 read it */
struct Object00431030 : Component00503fb0 { /* derived name */
    u8 unknown8c[0x2d4];
    Object016b9108 *weapon;     /* +0x360: FUN_00431100 compares it with its weapon */
    int unknown368;             /* +0x368 */
    int unknown36c;             /* +0x36c */
    Record00431030 *unknown370; /* +0x370 */
    u8 unknown378[0x18];
    State00431030 *unknown390; /* +0x390: FUN_00481ec0 reads its flag at +0x37 */
    u8 unknown398[0x8];
    int number3a0; /* +0x3a0: its low five bits its slot's bit (FUN_00481ec0) */
    u8 unknown3a4[0xf4];
    bool unknown498; /* +0x498 */
    u8 unknown499[0x87];
    int unknown520; /* +0x520 */
};

/* the weapon held at +0x360 replaced (FUN_0045c530 passes the one picked up) */
void FUN_00431100(Object00431030 *self, Object016b9108 *weapon, int unknown2); /* derived name */

#endif
