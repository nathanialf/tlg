/* src/include/tlg_game_object016b2930.h: the class whose vtable is at
 * 0x16b2930, the base of the classes at 0x16a9ba8 and 0x16a96d0 (game region;
 * docs/TARGETS.md). Every name here is derived but the fields' quoted names
 * (the type registration's records before FUN_00a85bc0's registration
 * call). */
#ifndef TLG_GAME_OBJECT016B2930_H
#define TLG_GAME_OBJECT016B2930_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_creation.h"
#include "tlg_game_mesh00912740.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a9990.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b2388.h"
#include "tlg_game_table01343090.h"
#include "tlg_libc.h"
#include "tlg_math.h"

class Object016a96d0;
class Object016a9ba8;
class Object016b2930;

/* derived names: the state at +0x28 of the object's controller: slot 11
 * reads +0x30 and +0x40 and sets +0x40 */
struct ControllerState00471a40 {
    u8 unknown0[0x30];
    int unknown30; /* +0x30 */
    u8 unknown34[0xc];
    int active; /* +0x40: 1 once slot 11 starts the controller, else 0 */
};

/* derived names: the object at +0x310, made by the constructor (FUN_00cbc5a0
 * with the type at 0x57cad78) and handed the object at once (its slot 8);
 * its slots 6 and 9 are given the object by slot 11 of the class at
 * 0x16a9ba8 (FUN_00471a40), the others are not traced */
class Controller00471a40 : public Object016b9108 /* derived name */
{
  public:
    virtual void slot5();                       /* derived name; not traced */
    virtual void slot6(Object016a9ba8 *object); /* derived name; not traced */
    virtual void slot7();                       /* derived name; not traced */
    virtual void slot8(Object016b2930 *object); /* derived name; not traced */
    virtual void slot9(Object016a9ba8 *object); /* derived name; not traced */

    u8 unknown24[0x4];
    ControllerState00471a40 *state; /* +0x28 */
    u8 unknown30[0x3c];
    int unknown6c; /* +0x6c: set to 1 when the state's +0x30 or +0x40 is clear */
};

extern Type00503fb0 *D_5828c68; /* derived name: "Ai2ApproachData"'s type */

struct Type00503fb0;

/* derived names: an entry of the tables at +0x158 and +0x160. Its int at
 * +0x8 starts at 0 and is stored before the derived class's vtable (the
 * base's constructor runs first: 0xa8fe6e, 0x311d0e). Its destructor is not
 * traced. */
class Entry00c1c2a0 /* derived name */
{
  public:
    Entry00c1c2a0() : unknown8(0) {}

    virtual ~Entry00c1c2a0() {}

  private:
    int unknown8; /* +0x8 */
};

/* derived names: the class of the two objects at +0x158 and +0x160, which
 * the destructor deletes and slot 22 makes again (FUN_00a8fdd0,
 * leaf_00311c20.cpp): 0x420 bytes, entries under types in 128 buckets, the
 * table of tlg_game_table01343090.h whose entries hold arrays of counted
 * references at +0x10 (Entry01343090's second pointer). Its destructor
 * FUN_00c1c0e0 (leaf_00c1c0e0.cpp, its row named after it, D15) empties
 * and deletes those arrays and empties the table, then the table's own
 * destructor empties it again and gives its blocks back: the base calls
 * FUN_01343090 twice on the table (0xc1c20b, 0xc1c213) */
class Table00c1c0e0 : public Table01343090 /* derived name */
{
  public:
    ~Table00c1c0e0();
};

/* the table's add: the entry under the type (leaf_00311c20.cpp) */
void FUN_00c1c2a0(Table00c1c0e0 *table, const Type00503fb0 *type,
                  Entry00c1c2a0 *entry); /* derived name */

/* derived names: 64 weights, each 1 from the constructor, and two words
 * after them, 0xffff and 0, set first (the 16-byte store at +0x420 before
 * the eight 32-byte stores of 1.0f from +0x320, 0xa8b903) */
struct Weights016b2930 { /* derived name */

    Weights016b2930() : mask(0xffff), unknown108(0)
    {
        for (int i = 0; i < 64; ++i)
            values[i] = 1.0f;
    }

    float values[64];
    u64 mask;       /* +0x100 */
    u64 unknown108; /* +0x108 */
};

/* derived names: what slot 24 reads (FUN_00a8fd10, moved from
 * tlg_game_object016a9ba8.h): an entry's kind at
 * +0x28, the entries of its holder at +0xa8 (the pointer and the count) and
 * the holder at +0x10 of slot 24's argument */
struct Entry00a8fd10 { /* derived name */
    u8 unknown0[0x28];
    int kind; /* +0x28 */
};

struct Holder00a8fd10 { /* derived name */
    u8 unknown0[0xa8];
    Entry00a8fd10 **entries; /* +0xa8 */
    unsigned count;          /* +0xb0 */

    /* the first entry, null for none or when there is no entry */
    Entry00a8fd10 *first() const /* derived name */
    {
        return count && entries[0] ? entries[0] : 0;
    }
};

struct Source00a8fd10 { /* derived name */
    u8 unknown0[0x10];
    Holder00a8fd10 *holder; /* +0x10 */
};

/* derived names: a segment test kept for the debug display (FUN_00a78120:
 * 48 bytes, written a word at a time from 0xa785d4): the segment's end, the
 * request's answer and the point reached. */
struct DebugSegment00a78120 { /* derived name */
    Float4A end;              /* +0x0 */
    int found;                /* +0x10 */
    Float4A position;         /* +0x20 */
};

/* derived names: the class whose vtable is at 0x16b2930, the registered
 * "Ai2Ext" (D_5829020's type, FUN_00a85d20: parent SimpleAi2Ext, "Navmesh"
 * +0x118, "PlayingAnimStates" +0x248 ...; the script functions' commands at
 * +0x450, tlg_game_command003e4440.h)
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00a8b610
 * and its destructor FUN_00a8c1d0, func_00a8b610.cpp), derived from
 * Object016a9990 (its destructor ends `jmp 0x42ca10`). The classes at
 * 0x16a9ba8, 0x16a96d0 and 0x16a8430 are over it: their constructors call
 * FUN_00a8b610 first and their destructors end `jmp 0xa8c1d0`. 0x530 bytes:
 * the class at 0x16a9ba8 is allocated with that size (FUN_004714c0) and adds
 * no field, the one at 0x16a96d0 begins at +0x530. The vtable has 29 slots,
 * all declared (Object016a9990's 7 to 18, this class's 19 to 28). */
class Object016b2930 : public Object016a9990 /* derived name */
{
  public:
    Object016b2930(const Name &name); /* FUN_00a8b610 */
    virtual ~Object016b2930();        /* FUN_00a8c1d0 */

    virtual void reset();                       /* slot 9; FUN_00a8d960, not traced */
    virtual void slot10(float step);            /* FUN_00a8e090 */
    virtual void slot11(float step);            /* FUN_00a8e410 */
    virtual void slot12(float step);            /* FUN_00a8e420 */
    virtual void callPhysicsBgTick(float step); /* slot 13, FUN_00a8e430 */
    virtual void FUN_0042d660();                /* slot 16; FUN_00a8fdc0 */
    virtual void FUN_0042da30();                /* slot 17; FUN_00a8e7c0 */
    virtual void slot18(float step);            /* FUN_003df6b0, not traced */
    /* slots 19 to 28 are this class's own, read from the overrides
     * (round 1645B): 23 passes four pointers on to this body (FUN_00312520
     * calls it without touching rsi, rdx, rcx or r8); 25's override reads
     * the same four (FUN_003128f0); 24 tail-calls 28 with its argument
     * still in rsi (0xa8fdb8) */
    virtual void beforeInterestTick(); /* derived name: slot 19, FUN_00a8e010 */
    virtual void slot20(float step);   /* derived name; FUN_00a8e280 */
    virtual void slot21(float step);   /* derived name; FUN_00a8e580, not traced */
    virtual void slot22();             /* derived name; FUN_00a8fdd0, not traced */
    virtual void slot23(void *a, void *b, void *c,
                        void *d);                      /* derived name; FUN_00a8eae0, not traced */
    virtual void slot24(const Source00a8fd10 *source); /* derived name; FUN_00a8fd10 */
    virtual void slot25(void *a, void *b, void *c, void *d); /* derived name; 0x1af750 */
    virtual void slot26();                                   /* derived name; 0x1af750 */
    virtual void slot27();                                   /* derived name; 0x1af750 */
    virtual void slot28(const Source00a8fd10 *source);       /* derived name; 0x1af750 */

    /* the behaviour node at +0x150 brought up to the one at +0x148
     * (leaf_00a8e440.cpp), called directly by slot 11 of the class at
     * 0x16a9ba8 */
    friend void FUN_00a8e440(Object016a9ba8 *self);
    /* slot 10, FUN_00a8e090 (leaf_00a8e090.cpp), tail-called with a
     * component's view of the object (FUN_00471930) */
    friend void FUN_00a8e090(Component00503fb0 *component, float step);
    /* the instance set at +0x140 made again (leaf_00a8d7c0.cpp), called
     * by the constructor and by FUN_00a8e440 */
    friend void FUN_00a8d7c0(Object016b2930 *self);

  protected:
    void setUp();    /* derived name */
    void tearDown(); /* derived name */

  public:
    /* +0x110: the object's own heap of 1 MiB (the heap at 0x16b8bb0 over a
     * block of the world's heap), the thread's heap while a slot runs */
    AtomicRef0045c470<Owner05943280> heap;
    AtomicRef0045c470<Mesh00912740> navmesh; /* +0x118: "Navmesh" */
    /* +0x120: "DetailPath": stopped (FUN_00516350), handed to FUN_00c57220
     * and emptied by the destructor of the class at 0x16a9ba8 (0x471847) */
    AtomicRef0045c470<Object016ab1d8> held120;
    AtomicRef0045c470<Object016b2388> approachData128;    /* +0x128: "Ai2ApproachData" */
    AtomicRef0045c470<Object016b9108> reference130;       /* +0x130: not traced */
    AtomicRef0045c470<Object016b9108> interestSystem;     /* +0x138: "Ai2InterestSystem" */
    AtomicRef0045c470<Object016b9108> bhvNodeInstanceSet; /* +0x140: "BhvNodeInstanceSet" */
    AtomicRef0045c470<Object016b9108> bhvNode148;         /* +0x148: "BhvNode" */
    AtomicRef0045c470<Object016b9108> bhvNode150;         /* +0x150: "BhvNode" */
    /* +0x158, +0x160: two tables the destructor deletes (0xa8c674) and
     * slot 22 makes again; cleared by the constructor's body, not by a
     * member's constructor (one 16-byte store after the members',
     * 0xa8ba48) */
    Table00c1c0e0 *table158;
    Table00c1c0e0 *table160;
    u8 unknown168[0x8];
    Float4A eyePos;       /* +0x170: "eyePos" */
    Float4A eyeDir;       /* +0x180: "eyeDir" */
    Float4A bodyFrontPos; /* +0x190: "bodyFrontPos" */
    Float4A bodyFrontDir; /* +0x1a0: "bodyFrontDir" */
    /* +0x1b0: "isDemoPlaying": slot 24: the first entry of kind 36 to 38 */
    int isDemoPlaying;
    int onDemoEnd;  /* +0x1b4: "onDemoEnd": slot 24: +0x1b0 was set and is no longer */
    int unknown1b8; /* +0x1b8: slot 24: the first entry of kind 1 */
    u8 unknown1bc[0x4];
    Float4A aiLclDemoPos;                              /* +0x1c0: "aiLclDemoPos" */
    Float4A aiLclDemoDir;                              /* +0x1d0: "aiLclDemoDir" */
    Float4A reqAiLclDemoPos;                           /* +0x1e0: "reqAiLclDemoPos" */
    Float4A reqAiLclDemoDir;                           /* +0x1f0: "reqAiLclDemoDir" */
    int isReqAiLclDemo;                                /* +0x200: "isReqAiLclDemo" */
    int reqUpdatePosture;                              /* +0x204: "reqUpdatePosture" */
    int updateNavmeshValid;                            /* +0x208: "UpdateNavmeshValid" */
    Name mainPlayingAnim;                              /* +0x20c: "mainPlayingAnim" */
    Name lastMainPlayingAnim;                          /* +0x210: "lastMainPlayingAnim" */
    Array01343a80<Name> mainPlayingAnimGroups;         /* +0x218 */
    Array01343a80<Name> lastMainPlayingAnimGroups;     /* +0x230 */
    Array01343a80<Name> playingAnimStates;             /* +0x248: "PlayingAnimStates" */
    Array01343a80<Name> lastPlayingAnimStates;         /* +0x260: "LastPlayingAnimStates" */
    Array01343a80<Name> playingAdditiveAnimStates;     /* +0x278 */
    Array01343a80<Name> lastPlayingAdditiveAnimStates; /* +0x290 */
    Array01343a80<Name> playingAnimGroups;             /* +0x2a8: "PlayingAnimGroups" */
    Array01343a80<Name> lastPlayingAnimGroups;         /* +0x2c0: "LastPlayingAnimGroups" */
    Array01343a80<Name> pickUpInterests;               /* +0x2d8 */
    Array01343a80<Name> equipmentInterests;            /* +0x2f0 */
    /* +0x308: "ObjectArray": slot 29 hands it to the record's two calls, set */
    AtomicRef0045c470<Object016b9108> objectArray;
    AtomicRef0045c470<Controller00471a40> controller; /* +0x310 */
    Name selectedClipName;                            /* +0x318: "SelectedClipName" */
    u8 unknown31c[0x4];
    Weights016b2930 weights; /* +0x320 */
    u64 unknown430;          /* +0x430: zeroed by the constructor's body */
    int spaceCheckFilter;    /* +0x438: "spaceCheckFilter" */
    int partialSuspend;      /* +0x43c: "partialSuspend" */
    int unknown440;          /* +0x440: zeroed by the constructor's body */
    int unknown444;          /* +0x444: zero from the constructor */
    int unknown448;          /* +0x448: zero from the constructor */
    /* +0x44c: "debugSuspend": slot 11 does nothing while bit 0 is set;
     * slot 20 reads it whole and again after its script call (`mov eax,
     * [r15+0x44c]` at 0xa8e2a2 and 0xa8e30b), then tests bit 2 */
    unsigned flags44c;
    Commands003e4440 commands; /* +0x450: the script functions' commands */
    int debugDisp;             /* +0x468: "debugDisp" */
    u8 unknown46c[0x4];
    Float4 debugDispPos;     /* +0x470: "debugDispPos" */
    int debugDispLineOffset; /* +0x480: "debugDispLineOffset" */
    int unknown484;          /* +0x484: zeroed by the constructor's body */
    u8 unknown488[0x8];
    int unknown490; /* +0x490: cleared by slot 10 when not suspended; not traced */
    u8 unknown494[0x2c];
    Array01343a80<int> array4c0; /* +0x4c0: elements not traced */
    u8 unknown4d8[0x8];
    /* +0x4e0: the segments the script's segment test leaves to be drawn
     * while debugDisp's bit 1 is set (FUN_00a78120, 0xa784a9) */
    Array01343a80<DebugSegment00a78120> debugSegments; /* derived name */
    int overwriteAprroach;                             /* +0x4f8: "overwriteAprroach" (sic) */
    /* +0x500: "Ai2ApproachData", made by the constructor (FUN_00cbc5a0 with
     * the type at 0x5828c68), which names its two names "debug" */
    AtomicRef0045c470<Object016b2388> approachData500;
    int debugAnimParallel;   /* +0x508: "debugAnimParallel" */
    int debugCppPorting;     /* +0x50c: "debugCppPorting" */
    int debugNewApproachGen; /* +0x510: "debugNewApproachGen" */
    int isPS4Build;          /* +0x514: "isPS4Build" */
    u8 unknown518[0x8];
    /* +0x520: zeroed by the constructor of the class at 0x16a9ba8 with an
     * aligned store (0x471800: `vmovaps [r14+0x520], xmm0`) where every
     * store of this constructor is unaligned; not traced */
    Float4A unknown520;
};

#endif
