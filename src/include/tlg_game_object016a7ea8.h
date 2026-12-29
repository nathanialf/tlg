/* src/include/tlg_game_object016a7ea8.h: the class whose vtable is at
 * 0x16a7ea8 and the class over it at 0x16a7f18 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A7EA8_H
#define TLG_GAME_OBJECT016A7EA8_H

#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b85e0.h"

class Object016bdb18; /* tlg_game_object016bdb18.h */
class PhysicsShape;   /* tlg_game_physicsshape.h */
class Member013455b0; /* tlg_game_part0134af20.h */

/* derived names: the holder an event points to at +0x20, its object at
 * +0x28 (FUN_002afe60) */
struct Holder002afe60 { /* derived name */
    u8 unknown0[0x28];
    Object016b9108 *object; /* +0x28 */
};

/* derived names: the event the owner's slot 7 passes on (FUN_002d4390: its
 * kind at +0xc compared with the owner's names, the int at +0x18 read; the
 * name at +0x14 and the holder at +0x20 read by FUN_002afe60) */
struct Event002afe60 { /* derived name */
    u8 unknown0[0xc];
    Name kind;     /* +0xc */
    Name name10;   /* +0x10 */
    Name name14;   /* +0x14 */
    int unknown18; /* +0x18 */
    u8 unknown1c[0x4];
    Holder002afe60 *holder; /* +0x20 */
};

/* derived names: the class whose vtable is at 0x16a7ea8
 * (config/vtables.derived.base.txt, stored by FUN_002ae3c0 FUN_002aec50),
 * derived from Object016b85e0 (its constructor 0x2ae3c0 first calls that
 * class's constructor 0xc55320). 0x420 bytes (`mov edi, 0x420` before
 * operator new in its creator FUN_002aa650);
 * its destructor FUN_002aec50 (the row named for it, D15; leaf_002aec50.cpp,
 * the key function's file) has no body of its own: the members' destructors
 * run last first (the shape object's at +0x390 in line) and the base's as a
 * tail call. Its fields are traced where its destructor releases them and
 * where the type's handler empties them (FUN_002ae240). */
class Object016a7ea8 : public Object016b85e0 /* derived name */
{
  public:
    Object016a7ea8(const Name &name); /* 0x2ae3c0, its row named after it (D15) */
    virtual ~Object016a7ea8();
    /* slot 8, FUN_002af320, and slot 9, FUN_002af5f0 (leaf_002af5f0.cpp): the
     * volume entered in the volume entity it is a child of, and taken out
     * again */
    virtual void slot8(); /* derived name */
    virtual void slot9(); /* derived name */

    /* the marker's events "Marker.%s.enter" and "Marker.%s.leave" for the
     * name at +0x29c linked to the reference (FUN_00c633b0), the name kept
     * at +0x2a0 (FUN_002b0170, called by FUN_002c4300 and FUN_002c5b40 with
     * the owner's reference at +0x28) */
    void linkMarker(AtomicRef0045c470<Object016bdb18> &reference); /* derived name */

    /* the same events taken out again for the name kept at +0x2a0
     * (FUN_00c63970), the name emptied (FUN_002b03c0, called by FUN_002c4710
     * and FUN_002c5b40) */
    void unlinkMarker(AtomicRef0045c470<Object016bdb18> &reference); /* derived name */

    /* derived name: an entry of the array at +0x268, 16 bytes aligned to 8
     * (the block reallocated with alignment 8): two Names, released second
     * first (`[r12+rbx+4]` then `[r12+rbx]`), then a field no function
     * here touches */
    struct Entry {
        Name first;             /* +0x0 */
        Name second;            /* +0x4 */
        Object016b9108 *object; /* +0x8: the object whose name is `second` (FUN_002afe60) */
    };

    /* derived name: a point of a path of the array at +0x328, 0x50 bytes
     * (FUN_002d9720: `lea rsi, [rsi+rsi*4]; shl rsi, 4`, the kind compared
     * with 1 and the position copied) */
    struct PathPoint {
        Float4A position; /* +0x0 */
        u8 unknown10[0x34];
        int kind; /* +0x44 */
        u8 unknown48[0x8];
    };

    /* FUN_002afe60: the entry of the object an event names taken out
     * (slot 7 of the owner, FUN_002d4390, ends in a jump to it); when no
     * other entry is the object's, FUN_002af640 is told of it under the
     * name at +0x2b0 */
    void FUN_002afe60(const Event002afe60 *event); /* derived name */

    /* FUN_002af640: an entry told to the script under a name */
    void FUN_002af640(const Name &name, const Entry *entry); /* derived name */

  private:
    /* the names of the fields here are the registration's (FUN_002aa7b0,
     * "Ai2VolumeObject"), but for the ones ending in their offset. Every
     * array has the lock word in its tail (cleared by the constructor:
     * +0x264, +0x27c, +0x304, +0x31c, +0x33c, +0x364, +0x37c) */
    Name actionName;           /* +0x238 */
    Name spaceCheckActionName; /* +0x23c */
    Name includeStateKey;      /* +0x240 */
    Name excludeStateKey;      /* +0x244 */
    u8 unknown248[0x8];        /* +0x248: "offset", not stored by the constructor */

  public:
    Array01343a80<Name> names250;    /* +0x250: "objectNames" */
    Array01343a80<Entry> entries268; /* +0x268 */
    /* +0x280: how an event's object is found: 1 by the event's name at
     * +0x14 (an object of D_5939080's type), 0 and 3 through the event's
     * holder (FUN_002afe60, FUN_002af640) */
    int mode280;
    /* +0x284: flags read by the owner's slot 8 (FUN_002c4300): 0x10 lets
     * the volume through when the owner's int at +0x60 is set, 0x40 takes
     * the rows below from the object's component */
    unsigned flags284;
    /* +0x288: state bits, cleared with the arrays (FUN_002ae240): 2 and 4
     * ask the owner's slots 8 and 9 for the volume, 8 and 0x10 ask for them
     * on the next pass, 0x200 set by slot 8 under the owner's int at +0x60
     * (FUN_002c5880) */
    unsigned flags288;
    Name parentBoneAssetName; /* +0x28c */

  private:
    void *Bone;   /* +0x290: the bone's node, its position read at +0x120 (0x2d2420) */
    Name name298; /* +0x298 */

  public:
    /* +0x29c: set, only a volume with flag 0x20 takes a target (FUN_003f18f0); a Name, released by the
     * destructor */
    Name name29c;

  private:
    Name name2a0;                /* +0x2a0 */
    Name initialFunctionName;    /* +0x2a4 */
    int isInitialFunctionCalled; /* +0x2a8 */
    Name OnEnter;                /* +0x2ac */
    Name name2b0;                /* +0x2b0: "OnLeave" */
    int isRunning;               /* +0x2b4 */
    int isIntersect;             /* +0x2b8 */
    int isIgnore;                /* +0x2bc */
    int stopUpdateTransform;     /* +0x2c0 */
    u8 unknown2c4[0xc];

  public:
    /* +0x2d0, +0x2e0: two rows copied in by the owner's slot 8 (FUN_002c4300)
     * from the rows at +0x2b0 of what the object's component reaches, bit
     * 0x100 of +0x288 set with them */
    Float4A row2d0;
    Float4A row2e0;

  private:
    Array01343a80<Name> isInVolumeSubType_CheckTypes; /* +0x2f0 */
    RefArray0134f620<Object016b85e0> Entity;          /* +0x308 */

  public:
    /* +0x320, +0x328: read by FUN_002d9720: the volume of mode 2 named here,
     * and its paths */
    Name requestName;
    int state324; /* +0x324: 1 to 4 (0x2ced75, 0x2cedd5) */
    Array01343a80<Array05943280<PathPoint>> arrays328;

  private:
    /* +0x340: the points the space check goes through and how many are left
     * (0x2c7aba, 0x2c7ad7) */
    void *points340;
    int count348;
    int pathSpaceCheckNavMeshWidthFailure; /* +0x34c */

  public:
    /* +0x350, +0x368: the shapes cast, each with its target (FUN_002d3d20) */
    RefArray0134f620<PhysicsShape> objects350;
    Array01343a80<void *> values368;
    unsigned shapeCastFilter; /* +0x380 */

  private:
    u8 unknown384[0xc];
    Object0134a810 shape390; /* +0x390 (vptr 0x16c7338) */
};

static_assert(offsetof(Object016a7ea8, flags284) == 0x284 &&
                  offsetof(Object016a7ea8, row2d0) == 0x2d0 &&
                  offsetof(Object016a7ea8, row2e0) == 0x2e0,
              "Object016a7ea8");

/* derived name: the counted object the array of references of the class
 * below refers to; nothing of it is traced but its base. */
class Node002b5080 : public Object016b9108 /* derived name */
{
};

/* derived name: a path of the record below: its points, 16 bytes each, an
 * array at +0x28 (FUN_002b5750 reads the count at +0x8 and steps by 16) */
struct Path002b5510 /* derived name */
{
    u8 unknown0[0x28];
    Array05943280<Float4> points; /* +0x28 */
};

/* derived name: the counted record at +0x498 of the class below: two arrays
 * of paths, the first used when it is not empty and its first path has
 * points, else the second (FUN_002b5510) */
class Paths002b5510 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x4];
    Array05943280<Path002b5510 *> first;  /* +0x28 */
    Array05943280<Path002b5510 *> second; /* +0x40 */
};

/* derived names: the class whose vtable is at 0x16a7f18
 * (config/vtables.derived.base.txt, stored by FUN_002b4bf0 FUN_002b5080),
 * derived from Object016a7ea8. Its members are traced only where the
 * destructor releases them: two arrays of Names at +0x420 and +0x438,
 * counted references at +0x450 and +0x498 with an array of them at +0x480
 * between (references to a class of its own: its destructor is inlined), an
 * array of counted references at +0x4a0 (FUN_0134f620) and blocks at +0x538
 * and +0x550. */
class Object016a7f18 : public Object016a7ea8 /* derived name */
{
  public:
    Object016a7f18(const Name &name); /* 0x2b4bf0, its row named after it (D15) */
    virtual ~Object016a7f18();

  private:
    /* the arrays' lock words are cleared by the constructor (FUN_002b4bf0:
     * +0x434, +0x44c, +0x494, +0x4b4, +0x54c, +0x564); the fields between
     * are typed from its stores */
    Array01343a80<Name> names420; /* +0x420 */
    Array01343a80<Name> names438; /* +0x438 */

  public:
    /* +0x450, +0x498, +0x4a0: read by the free function FUN_002b5510 (the
     * nearest point of the paths) */
    AtomicRef0045c470<Object016b85e0> held450; /* +0x450: a scene node (its +0x140 read) */

  private:
    float unknown458;                                       /* +0x458 */
    float unknown45c;                                       /* +0x45c */
    float unknown460;                                       /* +0x460 */
    float unknown464;                                       /* +0x464 */
    float unknown468;                                       /* +0x468: 0.5 */
    float unknown46c;                                       /* +0x46c */
    float unknown470;                                       /* +0x470: 25 */
    float unknown474;                                       /* +0x474: 3 */
    float unknown478;                                       /* +0x478: 3 */
    float unknown47c;                                       /* +0x47c: 0.35 */
    Array01343a80<AtomicRef0045c470<Node002b5080>> refs480; /* +0x480 */

  public:
    AtomicRef0045c470<Paths002b5510> held498; /* +0x498 */
    /* +0x4a0: the first a scene node (its position read); emptied by
     * FUN_0134f620 */
    Array01343a80<Ref00503fb0<Object016b9108>> refs4a0;

  private:
    u8 padding4b8[0x8];

  public:
    /* +0x4c0: the ones at +0x4f0 and +0x4f8 are set to 1 once the queries at
     * +0x538 and +0x550 are queued (0x2d3fca, 0x2d4116) */
    int unknown4c0[0x10];

  private:
    float unknown500; /* +0x500: 0.25 */
    float unknown504; /* +0x504 */
    float unknown508; /* +0x508 */
    float unknown50c; /* +0x50c: 25 */
    int unknown510;   /* +0x510 */
    int unknown514;   /* +0x514 */
    int unknown518;   /* +0x518 */
    u8 padding51c[0x4];
    Float4A vector520; /* +0x520: (0.5, 4, 0.5, 1) */
    int unknown530;    /* +0x530 */
    int unknown534;    /* +0x534 */

  public:
    /* +0x538, +0x550: queries, each put on the world's queue by
     * FUN_002d3d20 (0x2d3ec7, 0x2d3ffa), emptied by the constructor */
    Array01343a80<Member013455b0 *> block538;
    Array01343a80<Member013455b0 *> block550;
    int unknown568; /* +0x568: 0x4000000, the filter of the second ones' commands (0x2d400e) */

  private:
    float unknown56c; /* +0x56c: 4 */
};

#endif
