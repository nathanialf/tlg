/* src/include/tlg_game_object016b2d80.h: the class whose vtable is at
 * 0x16b2d80, derived from Object016b9108, and the entries of its tables
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B2D80_H
#define TLG_GAME_OBJECT016B2D80_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_fieldvector.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a79b0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_part0134af20.h"
#include "tlg_math.h"

/* derived names: an entry of the inner tables of 16 buckets, 0x38 bytes:
 * the hash, the name, 0x28 bytes not traced, the next */
struct InnerEntry0138e430 { /* derived name */
    u32 hash;               /* +0x0 */
    Name name;              /* +0x4 */
    u8 unknown8[0x28];
    InnerEntry0138e430 *next; /* +0x30 */
};

/* derived names: an entry of a table of 64 buckets of the objects
 * FUN_00aa3b20 and FUN_00aa4880 destroy: the hash, the name, a table of its own it deletes
 * (its destructor inlined, then operator delete), the next. The table is
 * deleted before the name is released. */
struct Entry0138e430 { /* derived name */

    ~Entry0138e430()
    {
        delete table;
    }

    u32 hash;                                 /* +0x0 */
    Name name;                                /* +0x4 */
    NameTable<InnerEntry0138e430, 16> *table; /* +0x8 */
    Entry0138e430 *next;                      /* +0x10 */
};

/* derived names: an entry of the class's tables of 256 buckets at +0x120
 * and +0x1160: the hash, two names, the next (both tables emptied in line
 * by the destructor, the second name released first) */
struct Entry016b2d80 {   /* derived name */
    u32 hash;            /* +0x0 */
    Name name;           /* +0x4 */
    Name value;          /* +0x8 */
    Entry016b2d80 *next; /* +0x10 */
};

/* derived names: a record of the array at +0x1de0, 0x50 bytes (`lea r15,
 * [rbx+rbx*4]; shl r15, 4`): a name and, at +0x30, an array of elements
 * with no destructor, released first; the rest is not traced */
struct Record016b2d80 { /* derived name */
    Name name;          /* +0x0 */
    u8 unknown4[0x2c];
    Array01343a80<u32> values; /* +0x30 */
    u8 unknown48[0x8];
};

/* derived names: the points kept to foresee where the object of interest
 * goes (the class's "intrObjPredictionPos" beside it): a point, a count, 3
 * and 1 not traced further, and an array with room for the ten points the
 * constructor asks for, the number read back from its field (`mov eax,
 * [r14+0x1e28]` at 0xaa38fd) */
struct Track016b2d80 { /* derived name */

    Track016b2d80()
        : unknown0(0.0f, 0.0f, 0.0f, 0.0f), unknown10(0), unknown14(3.0f), limit(10), unknown1c(1)
    {
        points.clearOwned(limit);
    }

    FieldVector unknown0;          /* +0x0 */
    int unknown10;                 /* +0x10 */
    float unknown14;               /* +0x14 */
    unsigned limit;                /* +0x18 */
    int unknown1c;                 /* +0x1c */
    Array01343a80<Float4A> points; /* +0x20 */
};

/* derived names: the class whose vtable is at 0x16b2d80
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00aa3600
 * and its complete destructor FUN_00aa3b20); registered as "Ai2InterestSystem", derived from Object016b9108.
 * The fields are typed from the destructor and the constructor's stores;
 * the records at +0xf0 are made with new[] (the count in the 16-byte cookie
 * before them, `mov rax, [rcx-8]`, the block at `rcx-0x10` given to operator
 * delete[]). The untraced runs have no destructor. */
class Object016b2d80 : public Object016b9108 /* derived name */
{
  public:
    Object016b2d80(const Name &name); /* FUN_00aa3600 */
    virtual ~Object016b2d80();

    /* FUN_00aa4880: the system put back as its constructor leaves it, but for the predicted points and +0x118 (zero),
     * then the volumes of the names at +0x110 and +0x114 told to leave. "Ai2InterestSystem_ForceRestart"
     * calls it on the script's object (FUN_00ab1160), and Object016b2930's reset() on its own (0xa8dff0) */
    void FUN_00aa4880(); /* derived name */

  private:
    u8 unknown24[0x4];
    Ref00503fb0<Object016b9108> held28;  /* +0x28 */
    Ref00503fb0<Object016b9108> held30;  /* +0x30 */
    Ref00503fb0<Object016b9108> held38;  /* +0x38 */
    Ref00503fb0<Object016b9108> held40;  /* +0x40 */
    Ref00503fb0<Object016b9108> held48;  /* +0x48 */
    Ref00503fb0<Object016b9108> held50;  /* +0x50 */
    Ref00503fb0<Object016b9108> held58;  /* +0x58 */
    Ref00503fb0<Object016b9108> held60;  /* +0x60 */
    int isInterestSwitching;             /* +0x68: "isInterestSwitching" */
    int isGazeSwitching;                 /* +0x6c: "isGazeSwitching" */
    float currentInterestElapsedTime;    /* +0x70: "currentInterestElapsedTime" */
    float currentGazeElapsedTime;        /* +0x74: "currentGazeElapsedTime" */
    int currentInterestElapsedFrameCnt;  /* +0x78: "currentInterestElapsedFrameCnt" */
    int currentGazeElapsedFlameCnt;      /* +0x7c: "currentGazeElapsedFlameCnt" */
    float gazeSpeed;                     /* +0x80: "gazeSpeed" */
    float overwriteGazeSpeed;            /* +0x84: "overwriteGazeSpeed" */
    float overwriteGazeSpeedTime;        /* +0x88: "overwriteGazeSpeedTime" */
    float overwriteGazeSpeedElapsedTime; /* +0x8c: "overwriteGazeSpeedElapsedTime" */
    int gazeIsComplete;                  /* +0x90: "gazeIsComplete" */
    int gazeIsRoughComplete;             /* +0x94: "gazeIsRoughComplete" */
    int eyeGazeIsComplete;               /* +0x98: "eyeGazeIsComplete" */
    float overwriteInflateLevel;         /* +0x9c: "overwriteInflateLevel" */
    /* +0xa0: "Ai2InterestObject": room for 256 from the constructor
     * (FUN_00ab2940, 0xaa39f4) */
    Array002e2940<Ref00503fb0<Object016b9108>, 256> interestObjects;
    Array01343a80<Ref00503fb0<Object016b9108>> referencesb8;      /* +0xb8 */
    Ref00503fb0<Object016b9108> heldd0;                           /* +0xd0 */
    Name actionEntityName;                                        /* +0xd8: "actionEntityName" */
    Name gazeEntityName;                                          /* +0xdc: "gazeEntityName" */
    Name acceptIntrObjName;                                       /* +0xe0: "acceptIntrObjName" */
    int isIntrActExec;                                            /* +0xe4: "isIntrActExec" */
    int isSpActExec;                                              /* +0xe8: "isSpActExec" */
    Name suspendTargetName;                                       /* +0xec: "suspendTargetName" */
    Member013455b0 *membersf0;                                    /* +0xf0 */
    Array002e2940<Ref00503fb0<Object016b9108>, 256> referencesf8; /* +0xf8: as +0xa0 */
    Name name110;                                                 /* +0x110 */
    Name name114;                                                 /* +0x114 */
    float unknown118;                          /* +0x118: -1 from the constructor */
    NameTable<Entry016b2d80, 256> entries120;  /* +0x120 */
    NameTable<Entry01347f20, 256> lists940;    /* +0x940 */
    NameTable<Entry016b2d80, 256> entries1160; /* +0x1160 */
    int unknown1980;                           /* +0x1980 */
    NameTable<Entry0138e430, 64> tables1988;   /* +0x1988 */
    NameTable<Entry0138e430, 64> tables1ba8;   /* +0x1ba8 */
    FieldVector intrObjPredictionPos;          /* +0x1dd0: "intrObjPredictionPos" */
    Array01343a80<Record016b2d80> records1de0; /* +0x1de0 */
    u8 unknown1df8[0x8];
    Name name1e00;                 /* +0x1e00 */
    Track016b2d80 track1e10;       /* +0x1e10 */
    int isEyePenetration;          /* +0x1e50: "isEyePenetration" */
    Member013455b0 member1e60;     /* +0x1e60 */
    Array01343a80<u32> values1f10; /* +0x1f10 */
    Name debugInterestObjectName;  /* +0x1f28: "debugInterestObjectName" */
    Name debugGazeObjectName;      /* +0x1f2c: "debugGazeObjectName" */
};

static_assert(sizeof(Object016b2d80) == 0x1f30, "Ai2InterestSystem's registered size");

#endif
