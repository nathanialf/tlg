/* src/include/tlg_game_object016aa4d0.h: the class whose vtable is at
 * 0x16aa4d0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AA4D0_H
#define TLG_GAME_OBJECT016AA4D0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aaa40.h"
#include "tlg_game_object01353b30.h"

/* derived names: the sensor the reference at +0x1a0 of Object016aa4d0
 * holds, over the root (the classes between not traced): slot 26 sets its
 * range from "naviSensorRangeR" and its filter from "naviSensorFilter" */
class Sensor016aa4d0 : public Object016b9108 /* derived name */
{
  public:
    virtual void slot5();  /* derived name; not traced */
    virtual void slot6();  /* derived name; not traced */
    virtual void slot7();  /* derived name; not traced */
    virtual void slot8();  /* derived name; not traced */
    virtual void slot9();  /* derived name; not traced */
    virtual void slot10(); /* derived name; not traced */
    virtual void slot11(); /* derived name; not traced */
    virtual void slot12(); /* derived name; not traced */
    virtual void slot13(); /* derived name; not traced */
    virtual void slot14(); /* derived name; not traced */
    /* slot 15: the filter's name (`call [rax+0x78]`, the index read from
     * the address it hands back) */
    virtual const Name &filter(); /* derived name */
    virtual void slot16();        /* derived name; not traced */
    virtual void slot17();        /* derived name; not traced */
    virtual void slot18();        /* derived name; not traced */
    virtual void slot19();        /* derived name; not traced */
    virtual void slot20();        /* derived name; not traced */
    virtual void slot21();        /* derived name; not traced */
    virtual void slot22();        /* derived name; not traced */
    virtual void slot23();        /* derived name; not traced */
    virtual void slot24();        /* derived name; not traced */
    /* slot 25: the filter set (`call [rax+0xc8]` with the name's address) */
    virtual void setFilter(const Name &filter); /* derived name */

    /* the range made the three scales when it differs from the first
     * (`vucomiss; je`), the fourth 1, the object marked changed in bit 0 of
     * the root's flags (0x4d1fb0 to 0x4d1fe9) */
    void setRange(float range) /* derived name */
    {
        if (scale100[0] != range) {
            scale100[0] = range;
            scale100[1] = range;
            scale100[2] = range;
            scale100[3] = 1.0f;
            flags |= 1;
        }
    }

  private:
    u8 unknown24[0xdc];
    float scale100[4]; /* +0x100 */
};

/* derived names: the class whose vtable is at 0x16aa4d0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_004d00b0 and its
 * destructor FUN_004d05c0), derived from Object016aaa40. Its fields are traced
 * where the destructor tears them down (the arrays' owner indexes and locks
 * stored by the constructor at +0x10 and +0x14 of each): a counted
 * reference, arrays of names, arrays of values with no destructor (their
 * elements not traced) and names. The destructor is the class's key function
 * (leaf_004d05c0.cpp), so that unit emits the vtable and the destructors. */
class Object016aa4d0 : public Object016aaa40 /* derived name */
{
  public:
    Object016aa4d0(const Name &name); /* FUN_004d00b0, not written */
    virtual ~Object016aa4d0();

    /* slot 8, FUN_004d1480 (leaf_004d1480.cpp): the two nodes let go and
     * emptied, the object taken out of the game's list, then the base's
     * slot 8 */
    virtual void slot8(); /* derived name */

    /* slot 26, FUN_004d1f80 (func_004dc9e0.cpp): the sensor set from the
     * fields, slots 29 and 30 run, then the components of the type
     * D_581b510 points to on the two nodes marked by the animation state */
    /* slot 21, FUN_004d1bc0 (leaf_004d1bc0.cpp): near the Condor and in
     * one of nine animation states, the held object's first point set 5
     * above the node's position and its second (0,-20,0,1), then handed to
     * the game's +0xc8 object; else the held object reset */
    virtual void slot21();           /* derived name */
    virtual void slot26(float step); /* derived name */
    virtual void slot27();           /* derived name; FUN_004dc310, not traced */
    virtual void slot29();           /* derived name; FUN_004d2260, not traced */
    virtual void slot30(float step); /* derived name; FUN_004d3fc0, not traced */

  private:
    Ref00503fb0<Sensor016aa4d0> sensor1a0;   /* +0x1a0 */
    Array01343a80<Name> names1a8;            /* +0x1a8 */
    Array01343a80<Name> names1c0;            /* +0x1c0 */
    Array01343a80<Name> names1d8;            /* +0x1d8 */
    Array01343a80<Entry016aaa40> entries1f0; /* +0x1f0 */
    Name name208;                            /* +0x208 */
    Name name20c;                            /* +0x20c */
    u8 unknown210[0x50];
    /* +0x260: emptied by the destructor's body, after FUN_00502f90; set
     * again (reset()) or filled and handed to the game's +0xc8 object by
     * slot 21 */
    AtomicRef0045c470<Object016cae48> held260;
    u8 unknown268[0xd0];
    Name name338; /* +0x338 */
    u8 unknown33c[0x4];
    Ref00503fb0<Object016b9108> held340; /* +0x340 */
    u8 unknown348[0x30];
    Array01343a80<u32> values378; /* +0x378 */
    u8 unknown390[0x20];
    Array01343a80<u32> values3b0; /* +0x3b0 */
    u8 unknown3c8[0x98];
    bool unknown460; /* +0x460: the flag slot 26 gives the second node's component */
    u8 unknown461[0x17];
    /* +0x478, +0x480: two scene nodes, each handed to FUN_00c57220 and
     * emptied by compare-and-swap in slot 8 */
    Ref00503fb0<Object016b85e0> held478; /* +0x478 */
    Ref00503fb0<Object016b85e0> held480; /* +0x480 */
    u8 unknown488[0x34];
    u8 flags4bc; /* +0x4bc: bit 2 set, slot 26 does nothing */
    u8 unknown4bd[0x3];
    Ref00503fb0<Object016b9108> held4c0; /* +0x4c0 */
};

#endif
