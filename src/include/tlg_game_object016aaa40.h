/* src/include/tlg_game_object016aaa40.h: the class whose vtable is at 0x16aaa40
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AAA40_H
#define TLG_GAME_OBJECT016AAA40_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016a9990.h"
#include "tlg_game_object016ab1d8.h"

/* derived names: the 8-byte element of arrays of the classes over
 * Object016aaa40 (+0x208 of those FUN_004bfb50, FUN_004e1d20 and FUN_004ee8f0
 * tear down, +0x1f0 of FUN_004d05c0's: the name of each released, 8 bytes
 * apart); the other field is not traced */
struct Entry016aaa40 /* derived name */
{
    Name name;
    u32 unknown4;
};

/* derived names: the kind of pool the two references at +0x190 and +0x198
 * hold (the "DebugGeometry" FUN_002054d0 makes); nothing of it is traced but
 * its base */
class Pool016aaa40 : public Object016a76f8 /* derived name */
{
};

/* derived names: a message slot 25 is handed, through a pointer to it: its
 * name at +0xc and its sender's name at +0x14 (FUN_004e82e0, FUN_004f4740) */
struct Message016aaa40 { /* derived name */
    u8 unknown0[0xc];
    Name name; /* +0xc */
    u8 unknown10[0x4];
    Name sender; /* +0x14 */
};

/* derived names: the class whose vtable is at 0x16aaa40
 * (config/vtables.derived.base.txt, stored by FUN_00500940 FUN_00500bf0), 0x1a0 bytes
 * (`mov edi, 0x1a0` before operator new in its creator FUN_005007b0),
 * derived from Object016a9990 (its constructor 0x42c8c0 called first; the
 * destructor 0x500bf0 tail-calls that class's 0x42ca10). The field names
 * are the type registration's (the records before the creator's
 * registration, 0x5007b0): "playingAnimState", "addRequestCommand",
 * "RequestControlCommands", "ControlCommands", "ClipMarkers",
 * "naviSensorFilter", "naviSensorRangeR", "cullingPlayerDistance"; the rest
 * are typed from how the constructor and the destructor use them. */
class Object016aaa40 : public Object016a9990 /* derived name */
{
  public:
    Object016aaa40(const Name &name); /* FUN_00500940 */
    virtual ~Object016aaa40();        /* FUN_00500bf0 */
    /* slots 5 and 6 are Object01343880's (0x58a0, 0x1343880); 7 to 9 are
     * this class's, each declared under the name of the slot it overrides */
    virtual void FUN_001af750();                /* slot 7; FUN_00501450 */
    virtual void slot8();                       /* FUN_005016d0 */
    virtual void reset();                       /* slot 9; FUN_00501440 */
    virtual void slot10(float step);            /* FUN_00501a50 */
    virtual void slot11(float step);            /* FUN_005023c0 */
    virtual void slot12(float step);            /* FUN_005023d0 */
    virtual void callPhysicsBgTick(float step); /* slot 13; FUN_005023e0 */
    virtual void slot18(float step);            /* FUN_00503310 */
    /* slots 19 to 28 are this class's own (slot 19 takes a float:
     * FUN_00501a60 stores xmm0 before any call) */
    virtual void slot19(float step); /* derived name; FUN_00501a60 */
    virtual void slot20();           /* derived name; FUN_005023f0 */
    virtual void slot21();           /* derived name; FUN_00502400 */
    /* slot 22 (FUN_00502410): the overrides call it first with what they
     * were given (FUN_004e6d40); this body reads only the object; the larger
     * overrides also store a float from xmm0 before any call (FUN_004f2220,
     * FUN_004ea400) */
    virtual void slot22(void *argument, Float4A *position, Float4A *rotation,
                        float step);                      /* derived name */
    virtual void slot23();                                /* derived name; FUN_005025e0 */
    virtual void slot24();                                /* derived name; FUN_005025f0 */
    virtual void slot25(Message016aaa40 *const *message); /* derived name; 0x1af750 */
    virtual void slot26(float step);                      /* derived name; 0x1af750 */
    virtual void slot27();                                /* derived name; FUN_00502bc0 */

    /* the byte at +0x180 set: the manager's task takes the object's node out
     * of the scene (FUN_01332270: `cmp byte [rax+0x180], 0` at 0x13323ec) */
    bool removing() const /* derived name */
    {
        return unknown180 != 0;
    }

  protected:
    /* slot 28: called first with the object by the destructors of the
     * classes over this one (0x4bfb68, 0x4d05d8, 0x4e1d38, 0x4e8088,
     * 0x4ee908: a direct call, the slot read from the vtable just stored)
     * and through the vtable by this class's (`call [rax+0xe0]` at
     * 0x500ed8): the links of the object held at +0x120 taken out and the
     * reference emptied (leaf_00502f90.cpp) */
    virtual void FUN_00502f90(); /* derived name */

  protected:
    u8 unknown110;         /* +0x110: zero from the constructor */
    Name unknown114;       /* +0x114 */
    Name playingAnimState; /* +0x118 */
    Name unknown11c;       /* +0x11c */
    /* +0x120: an object of links (tlg_game_links00c63970.h), unlinked and
     * emptied by FUN_00502f90 */
    AtomicRef0045c470<Object016bdb18> held120;
    /* +0x128: a path (the type at 0x57dad78) the constructor makes; the
     * destructor stops it (FUN_00516350) and empties it by exchange */
    AtomicRef0045c470<Object016ab1d8> path;
    int unknown130;                             /* +0x130: zero from the constructor */
    Name addRequestCommand;                     /* +0x134 */
    Array01343a80<Name> RequestControlCommands; /* +0x138 */
    Array01343a80<Name> ControlCommands;        /* +0x150 */
    Array01343a80<Name> ClipMarkers;            /* +0x168 */
    u8 unknown180;                              /* +0x180: zero from the constructor */
    Name naviSensorFilter;                      /* +0x184 */
    float naviSensorRangeR;                     /* +0x188 */
    float cullingPlayerDistance;                /* +0x18c */
    /* +0x190, +0x198: made by the constructor when the manager's mode is 1,
     * given up by the destructor */
    PoolRef01343090<Pool016aaa40> pool190;
    PoolRef01343090<Pool016aaa40> pool198;
};

#endif
