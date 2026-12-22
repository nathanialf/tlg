/* src/include/tlg_game_object016aa4d0.h: the class whose vtable is at
 * 0x16aa4d0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AA4D0_H
#define TLG_GAME_OBJECT016AA4D0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_frame.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aaa40.h"
#include "tlg_game_object01353b30.h"
#include "tlg_game_vector.h"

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

/* derived names: the part of the record at +0xe0 that FUN_004d00b0 builds
 * as one member (the vectors' array, VECTOR_W at +0x20, then the fields
 * cleared) and that the record's reset clears as one step */
struct Track013538d0 { /* derived name */

    /* the vectors' block is asked for its owner here (`cmp ecx, 0xa` at
     * 0x4d0317), where reset() takes it from the header (0x13539a2) */
    Track013538d0() : unknown20(VECTOR_W)
    {
        unknown0 = 0.0f;
        unknown4 = 0;
        vectors8.clearOwned();
        unknown20 = VECTOR_W;
        unknown30 = 0.0f;
        unknown34 = 0;
    }

    void reset() /* derived name */
    {
        unknown0 = 0.0f;
        unknown4 = 0;
        vectors8.clear();
        unknown20 = VECTOR_W;
        unknown30 = 0.0f;
        unknown34 = 0;
    }

    float unknown0;                  /* +0x0 */
    int unknown4;                    /* +0x4 */
    Array01343a80<Vector4> vectors8; /* +0x8: its lock at +0x14 (0x4d029f) */
    Vector4 unknown20;               /* +0x20 */
    float unknown30;                 /* +0x30: a float (its zero is kept apart from +0x34's) */
    int unknown34;                   /* +0x34 */
};

/* derived names: a record of the class whose vtable FUN_004d00b0 stores
 * (tlg_game_object016aa4d0.h), at its +0x290 (that constructor builds the
 * members, then calls reset; FUN_004d3fc0 calls it too); the constructor's
 * file's VECTOR_W is the one it reads. Its fields' meanings are not traced. */
struct Record013538d0 { /* derived name */

    Record013538d0()
    {
        reset();
    }

    void reset(); /* derived name; FUN_013538d0 */

    Frame016c1128 frame0;  /* +0x0 */
    Frame016c1128 frame20; /* +0x20 */
    Vector4 unknown40;     /* +0x40 */
    float unknown50[4];    /* +0x50 */
    float unknown60;       /* +0x60 */
    u8 unknown64[0xc];
    Frame016c1128 frame70;                    /* +0x70 */
    float unknown90[4];                       /* +0x90 */
    float unknowna0;                          /* +0xa0 */
    float unknowna4;                          /* +0xa4: 90 from reset */
    Name namea8;                              /* +0xa8 */
    AtomicRef0045c470<Object016b9108> heldb0; /* +0xb0 */
    Vector4 unknownc0;                        /* +0xc0 */
    bool unknownd0;                           /* +0xd0 */
    u8 unknownd1[0xf];
    Track013538d0 tracke0;        /* +0xe0 */
    Array01343a80<u32> values120; /* +0x120: its elements not traced */
};

/* derived names: the flight's part at +0x3d0, 0xa0 bytes: two frames, two
 * floats (FUN_004d2260 steps them), whether a last position is held and the
 * position, then the fields after it. Put back as one step by the constructor
 * after the two frames are made (0x4d03f9 to 0x4d0467), by FUN_004d2260
 * (0x4d39a0 to 0x4d3a14) and by FUN_004dd640 (0x4dd7bd to 0x4dd839), the same
 * stores in the same order. */
struct Flight016aa4d0 { /* derived name */

    Flight016aa4d0()
    {
        reset();
    }

    void reset() /* derived name */
    {
        frame0.reset();
        frame20.reset();
        unknown40 = 0.0f;
        unknown44 = 0.0f;
        started = false;
        lastPosition.set(0.0f, 0.0f, 0.0f, 0.0f);
        unknown60 = 0;
        unknown68 = false;
        unknown70.set(0.0f, 0.0f, 0.0f, 0.0f);
        unknown80.set(0.0f, 0.0f, 0.0f, 0.0f);
        unknown90 = false;
        unknown91 = false;
        unknown92 = false;
    }

    Frame016c1128 frame0;  /* +0x0 */
    Frame016c1128 frame20; /* +0x20 */
    float unknown40;       /* +0x40 */
    float unknown44;       /* +0x44 */
    /* +0x48: set once lastPosition holds a position (0x4d249e); derived name */
    bool started;
    Float4A lastPosition; /* +0x50: derived name; its lanes written at 0x4d2478 */
    u64 unknown60;        /* +0x60: not read */
    bool unknown68;       /* +0x68: 1 and 0 from FUN_004d2260 (0x4d2617, 0x4d2762) */
    Float4A unknown70;    /* +0x70: its first lane written at 0x4d2693 */
    Float4A unknown80;    /* +0x80: not read */
    bool unknown90;       /* +0x90: the flag slot 26 gives the second node's component */
    bool unknown91;       /* +0x91: read at 0x4d36e5 */
    bool unknown92;       /* +0x92: read at 0x4d36f0 */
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
    Object016aa4d0(const Name &name); /* 0x4d00b0, func_004dc9e0.cpp */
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
    Name gasagasaMovePathName;               /* +0x208 */
    Name directLeadWorkPathName;             /* +0x20c */
    int directLeadWorkEdgeIndex;             /* +0x210: not set by the constructor */
    int unknown214;                          /* +0x214 */
    Float4A unknown220;                      /* +0x220 */
    Float4A unknown230;                      /* +0x230 */
    Float4A unknown240;                      /* +0x240 */
    Float4A unknown250;                      /* +0x250 */
    /* +0x260: emptied by the destructor's body, after FUN_00502f90; set
     * again (reset()) or filled and handed to the game's +0xc8 object by
     * slot 21 */
    AtomicRef0045c470<Object016cae48> held260;
    u8 unknown268[0x8];
    Float4A unknown270;       /* +0x270 */
    Float4A unknown280;       /* +0x280 */
    Record013538d0 record290; /* +0x290 */
    Flight016aa4d0 flight3d0; /* +0x3d0 */
    int unknown470;           /* +0x470: not traced */
    /* +0x478, +0x480: two scene nodes, each handed to FUN_00c57220 and
     * emptied by compare-and-swap in slot 8 */
    Ref00503fb0<Object016b85e0> held478; /* +0x478 */
    Ref00503fb0<Object016b85e0> held480; /* +0x480 */
    int unknown488;                      /* +0x488 */
    float unknown48c;                    /* +0x48c */
    int unknown490;                      /* +0x490 */
    float baseMotionRatio;               /* +0x494 */
    float flyMotionRatio;                /* +0x498 */
    float turnSpeedRatio;                /* +0x49c */
    float forwardFlySpeed;               /* +0x4a0 */
    float param_WalkTimeRndMin;          /* +0x4a4 */
    float param_WalkTimeRndMax;          /* +0x4a8 */
    float param_FlyRestTimeRndMin;       /* +0x4ac */
    float param_FlyRestTimeRndMax;       /* +0x4b0 */
    float param_nearEscapeFlyRange;      /* +0x4b4 */
    float param_nearEscapeWalkRange;     /* +0x4b8 */
    int debugFlags;                      /* +0x4bc: bit 2 set, slot 26 does nothing */
    Ref00503fb0<Object016b9108> held4c0; /* +0x4c0 */
};

static_assert(sizeof(Record013538d0) == 0x140 && sizeof(Flight016aa4d0) == 0xa0 &&
                  sizeof(Object016aa4d0) == 0x4d0,
              "Object016aa4d0");

#endif
