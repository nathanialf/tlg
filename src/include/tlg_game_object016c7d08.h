/* src/include/tlg_game_object016c7d08.h: the class whose vtable is at
 * 0x16c7d08, a base of game classes (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT016C7D08_H
#define TLG_GAME_OBJECT016C7D08_H

#include "tlg_game_array.h"
#include "tlg_game_mutex.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_part0134af20.h"
#include "tlg_game_table01343090.h"
#include "tlg_math.h"

/* derived names: the records the pointer at +0x50 of a camera names, 12
 * bytes each (FUN_00afded0's operator new[] of the count times 12): the int
 * at +0x4 set to the value FUN_00afded0 is given (0x400 from
 * PointingCamera's Init for the first), the ints at +0x0 and +0x8 cleared.
 * The block comes from operator new[] (no destructor: FUN_00afd570's
 * delete[]). */
struct Settings006910d0 /* derived name */
{
    int unknown0; /* +0x0 */
    int unknown4; /* +0x4 */
    int unknown8; /* +0x8 */
};

class Object016b85e0;
class Object016a76f8; /* tlg_game_object013d35e0.h: the registered "DebugGeometry" */

/* derived names: the object at +0x40 of the one the pointer at 0x57c9390
 * holds: from +0x1a0 a reference per camera index, set to the camera by its
 * constructor and emptied by its destructor (both by compare-and-swap); as
 * many as there are indices, not traced */

struct Cameras057c9390 { /* derived name */

    /* the reference of a camera index (derived name) */
    AtomicRef0045c470<Object016b9108> &camera(int index)
    {
        return cameras[index];
    }

    /* derived name: the reference of a camera index emptied: a camera's
     * destructor (0xafd410) gives its own up. In the manager's file
     * (leaf_00613440.cpp); the link inlines it */
    void removeCamera(int index);

    u8 unknown0[0x98];
    /* +0x98: a scene node; a camera that is terminated takes the node's
     * component of the type D_581b510 points to out of it (FUN_00635fb0) */
    Object016b85e0 *node98;
    u8 unknowna0[0x10];
    /* derived names: where the camera in use stands and how it is turned
     * (0x691573, 0x691594 in FUN_00691240) */
    Float4A placeb0;       /* +0xb0 */
    Quaternion rotationc0; /* +0xc0 */
    u8 unknownd0[0xb0];
    /* +0x180: while it is above 0 the GameCamera's debug drawing traces the
     * rod's root (0x63a952); not traced */
    float unknown180;
    u8 unknown184[0x10];
    u32 status;  /* +0x194: registered */
    u32 command; /* +0x198: registered */
    u8 unknown19c[0x4];
    AtomicRef0045c470<Object016b9108> cameras[1]; /* +0x1a0: index 0 is the GameCamera */
    u8 unknown1a8[0x40];
    /* +0x1e8: the objects whose models joints are looked up in
     * (FUN_00613520, slots 0 to 2; the GameCamera's FUN_0067eb60 asks slot
     * 0); slot 0's components are searched by func_00640dc0.cpp */
    Object016b85e0 *objects1e8[3];
    u8 unknown200[0x10];
    Object016b85e0 *target210; /* +0x210: the node a FixCamera follows (FUN_0061bd60) */
    u8 unknown218[0x18];
    /* +0x230: set while the camera asks for the second of the objects above
     * (0x699b9d); not traced */
    Object016b85e0 *unknown230;
    u8 unknown238[0x38];
    Float4A sysDof;     /* +0x270: registered */
    Float4A sysBop;     /* +0x280: registered */
    float sysBlurScale; /* +0x290: registered */
    u8 unknown294[0x4];
    /* +0x298: registered; given up by compare-and-swap (0x612020) */
    AtomicRef0045c470<Object016b85e0> animeObj;
    u8 unknown2a0[0x18];
    void *unknown2b8; /* +0x2b8: a pointer into the animation (FUN_00612440); not traced */
    u8 unknown2c0[0x30];
    Table01343090 table2f0; /* +0x2f0 */
    u8 unknown710[0x8f8];
    float fadeRatio; /* +0x1008: registered */
    u8 unknown100c[0x10c];
    Ref00503fb0<Object016b9108> editors1118; /* +0x1118: the CameraEditorMngr (0x618df3) */
    /* +0x1120, +0x1128: the record is the registered "CameraManager"
     * (FUN_005f3970 at 0x5faf72, 0x1230 bytes), whose fields here are two
     * references to a "DebugGeometry" (tlg_game_object013d35e0.h's
     * Object016a76f8; FUN_00638080) */
    Ref00503fb0<Object016a76f8> geometries1120[2];
    /* +0x1130: registered; bit 10 keeps the node's view (AnimationCamera's
     * slot 11, 0xafcefa; FUN_00611fe0 reads the word whole and clears bit 2) */
    u32 dbgFlags;
    u8 unknown1134[0xdc];
    Array05943280<Name> names1210; /* +0x1210: the names FUN_00641f20 searches */
};

/* derived names: the object at +0x78 of the one the pointer at 0x57c9390
 * holds: a recursive mutex at +0xa0 (Object016b6590's slot 8 takes it and
 * gives it back at once, to wait for its holder); not traced */
struct Owner057c9390 { /* derived name */
    u8 unknown0[0xa0];
    Mutex013847e0 mutexa0; /* +0xa0 */
};

/* derived names: the object at +0xb8 of the one the pointer at 0x57c9390
 * holds: the ratio set to 1 with the manager's "fadeRatio" (FUN_00611fe0);
 * not traced */
struct Fade057c9390 { /* derived name */
    u8 unknown0[0x24];
    float ratio; /* +0x24 */
};

struct Groups0067ee80; /* derived name: func_00640dc0.cpp */
struct World057c9390;  /* derived name: the object at +0x38 (leaf_002e1b30.cpp) */

class SmallAnimalNaviPointManager; /* tlg_game_smallanimalnavipointmanager.h: the object at +0xc8 */

/* derived name: the breakables (tlg_game_entry008e3780.h): an object of the class at 0x16b0468
 * that holds its flag at +0x3c is handed to FUN_008e1020 by its destructor (FUN_008edf10) */
struct Manager008e1020;

class Object016b1c18; /* tlg_game_object016b1c18.h: the object at +0x108 */

struct Source0061aeb0; /* derived name: tlg_game_fixcamera.h; what slots 7 to 9 are handed */

struct Game057c9390 { /* derived name */
    u8 unknown0[0x38];
    World057c9390 *world38;     /* +0x38 */
    Cameras057c9390 *cameras40; /* +0x40 */
    Groups0067ee80 *groups48;   /* +0x48: the lists of objects by name (func_00640dc0.cpp) */
    u8 unknown50[0x28];
    Owner057c9390 *unknown78;      /* +0x78 */
    Manager008e1020 *breakables80; /* +0x80 */
    u8 unknown88[0x30];
    Fade057c9390 *fadeb8; /* +0xb8 */
    u8 unknownc0[0x8];
    SmallAnimalNaviPointManager *managerc8; /* +0xc8 */
    u8 unknownd0[0x38];
    Object016b1c18 *save108; /* +0x108: the save record */
};

extern Game057c9390 *D_57c9390;

/* derived names: the class whose vtable is at 0x16c7d08
 * (config/vtables.derived.base.txt, stored by its constructor 0xafd2e0, by
 * 0xafd410 and by 0xafd6a0), derived from Object016b9108 (0xafd2e0
 * first calls that class's constructor 0xcb6310). The constructor of each
 * class over it calls 0xafd2e0 first; FixCamera and FollowCamera
 * (leaf_0061ae60.cpp, leaf_0061c420.cpp) tail-call its destructor
 * 0xafd410 (its row named for it, D15). The constructor, the destructor
 * (the class's key function, so that unit emits the vtable) and
 * freeEntries() are in leaf_00afd410.cpp. */
class Object016c7d08 : public Object016b9108 /* derived name */
{
  public:
    /* 0xafd2e0: the fields set, the camera put in its index's reference of
     * the record at 0x57c9390 (compared first: a class over the
     * reference's), then that record kept at +0x28 (read again after the
     * exchange) and +0x38 cleared */
    Object016c7d08(const Name &name, int index);

    /* 0xafd410: the entries freed, then the camera's reference emptied
     * where the record is still there */
    virtual ~Object016c7d08();

    /* slots 5 to 9 of the vtable at 0x16c7d08 (its words at 0x16c7d40 to
     * 0x16c7d60): the first four hold 0 in the base's file (a pure
     * virtual's slot, docs/DECISIONS.md; the relocation not read here), the
     * fifth 0xafd800. Slot 5, Init, is the one that logs
     * "<class>(%s)::Init" (PointingCamera's FUN_006910d0, AnimationCamera's
     * FUN_00afa950, FixCamera's FUN_0061ae60); slot 6 is GameCamera's
     * FUN_00635fb0 and AnimationCamera's FUN_00afaa90; slot 7 FixCamera's
     * FUN_0061aeb0; slot 8 GameCamera's FUN_00638080 (its update); slot 9
     * 0xafd800 here and GameCamera's FUN_00639e60. FUN_00afd820 calls
     * slot 8 and then slot 9 with the object it is handed (+0x40 and +0x48
     * of the vtable), the one FixCamera's slot 7 reads
     * (tlg_game_fixcamera.h). */
    virtual void Init() = 0;
    virtual void slot6() = 0;                             /* derived name */
    virtual void slot7(const Source0061aeb0 *source) = 0; /* derived name */
    virtual void slot8(const Source0061aeb0 *source) = 0; /* derived name */
    virtual void slot9(const Source0061aeb0 *source);     /* derived name; 0xafd800 */

    /* slots 10 to 12 (its words at 0x16c7d68 to 0x16c7d78: 0, 0 and the
     * empty 0x1af750): slot 10 given the source too (FixCamera's
     * FUN_0061bd60), slot 11 the manager's node at +0x98 (0x612de2), slot 12
     * nothing: the manager's update calls it on each camera (0x6100d6),
     * GameCamera's the debug drawing */
    virtual void slot10(const Source0061aeb0 *source) = 0; /* derived name */
    virtual void slot11(Object016b85e0 *node) = 0;         /* derived name */
    virtual void slot12();                                 /* derived name; 0x1af750: empty */

    /* 0xafded0: where the count is positive, that many members (each
     * constructed, then reset) and as many records, each record's int at
     * +0x4 set to the value; the count kept at +0x58. The Init of FixCamera,
     * FollowCamera and PointingCamera calls it first. */
    void initEntries(int count, int value); /* derived name */

    /* 0xafd820 (leaf_00afd820.cpp): the members' countdowns, slot 8, the
     * members' commands queued, slot 9 */
    void FUN_00afd820(const Source0061aeb0 *source);

    /* the record, read with acquire order: it was put at +0x28 after the
     * exchange that published the camera to other threads (the
     * constructor). Two reads are never one: FUN_00638080 and FUN_0063a7c0
     * read it again for the second DebugGeometry with nothing stored
     * between (0x638308, 0x63a816), as GVN keeps an acquire load
     * (MemoryDependenceAnalysis.cpp 3.7.1:470, GVN processes simple loads
     * only) */
    Cameras057c9390 *cameras() const /* derived name */
    {
        return __atomic_load_n(&cameras28, __ATOMIC_ACQUIRE);
    }

  protected:
    /* FUN_00afd570: the two arrays deleted and their pointers cleared */
    void freeEntries(); /* derived name */

  public:
    u8 unknown24[0x4];
    Cameras057c9390 *cameras28; /* +0x28: the record the index is in */
    int index30;                /* +0x30: the camera's index in that record */
    int unknown34;              /* +0x34: 2 from the constructor; not traced */
    void *unknown38;            /* +0x38: null from the constructor; not traced */
    u8 unknown40[0x8];
    /* +0x48: 0xb0-byte members from operator new[] (FUN_00afded0 calls
     * Member013455b0's constructor on each), each member's reference at
     * +0x98 dropped when the block is deleted */
    Member013455b0 *entries48;
    Settings006910d0 *unknown50; /* +0x50 */
    int unknown58; /* +0x58: -1 from the constructor; the count of the arrays (FUN_00afded0) */
    int unknown5c; /* +0x5c: 1 from the constructor; not traced */
};

#endif
