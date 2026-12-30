/* src/include/tlg_game_object016a8e30.h: the class whose vtable is at 0x16a8e30
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8E30_H
#define TLG_GAME_OBJECT016A8E30_H

#include <float.h>

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_part0134af20.h"
#include "tlg_game_wallinflspace.h"
#include "tlg_math.h"

struct WallGaze003d5ba0; /* leaf_003d5ba0.cpp */
class Object016a8430;    /* tlg_game_object016a8430.h: the condor ("CondorAi2Ext") */

/* derived names: the 0xb0-byte elements of the array at +0x3b10 of
 * Object016a8e30: four arrays of plain values, released the last first */
struct Element016a8e30_3b10 /* derived name */
{
    u8 unknown0[0x30];
    Array05943280<u32> values30; /* +0x30 */
    u8 unknown48[0x8];
    Array05943280<u32> values50; /* +0x50 */
    u8 unknown68[0x8];
    Array05943280<u32> values70; /* +0x70 */
    u8 unknown88[0x10];
    Array05943280<u32> values98; /* +0x98 */
};

/* derived names: the 0x40-byte elements of the array at +0x3a10 of
 * Object016a8e30: an array of plain values and a name at +0x34, the name
 * released first */
struct Element016a8e30_3a10 /* derived name */
{
    Array05943280<u32> values; /* +0x0 */
    Float4A unknown20;         /* +0x20: the element is aligned to 16 (0x3976d2) */
    u32 unknown30;             /* +0x30 */
    Name name;                 /* +0x34 */
    u8 unknown38[0x8];
};

/* derived names: the elements of the array at +0x39f8, of the same layout
 * but a type of their own: the base holds both arrays' teardowns in line,
 * which the link gives an array destructor with one caller (one
 * instantiation for both stays a call) */
struct Element016a8e30_39f8 /* derived name */
{
    Array05943280<u32> values; /* +0x0 */
    Float4A unknown20;         /* +0x20: the element is aligned to 16 (0x3976d2) */
    u32 unknown30;             /* +0x30 */
    Name name;                 /* +0x34 */
    u8 unknown38[0x8];
};

/* derived names: an element of the array at +0x380: a distance and a point
 * (FUN_00349d90 reads and writes both, 0x34b193 and 0x34b551), FLT_MAX and a
 * point not set yet when made (0x39885d); assigned member by member: the
 * bytes between the two are not copied (0x39885d to 0x398868) */
struct Element016a8e30_380 /* derived name */
{
    Element016a8e30_380() : distance(FLT_MAX) {}

    Element016a8e30_380 &operator=(const Element016a8e30_380 &other)
    {
        distance = other.distance;
        point = other.point;
        return *this;
    }

    float distance; /* +0x0 (derived name) */
    Float4A point;  /* +0x10 (derived name) */
};

/* derived names: the elements of six arrays, known by their size and
 * their alignment alone (the bytes asked for in the constructor: 0x600 for
 * 32, 0x300 for 16, 0xc00 for 64) */
struct Element016a8e30_30 /* derived name */
{
    Float4A unknown0[3];
};

/* derived names: an element of the array at +0x34d8, a ray along a path as
 * FUN_005229a0 adds it (0x522bdf to 0x522c24) */
struct WallSample005229a0 /* derived name */
{
    Float4A position;  /* +0x0: the path's point */
    Float4A direction; /* +0x10: its direction */
    float along;       /* +0x20: how far along the path it lies */
    float length;      /* +0x24: the ray's, up to what it hit on the navigation mesh */
};

/* derived names: the member at +0x38: an array with room for six, two
 * four-float values and two fields (0x396491 to 0x39654e) */
struct Values016a8e30_38 /* derived name */
{
    Values016a8e30_38()
        : unknown18(0.0f, 0.0f, 0.0f, 0.0f), unknown28(0.0f, 0.0f, 0.0f, 0.0f), unknown3c(0),
          unknown44(0)
    {
        values.clear(6);
    }

    Array01343a80<u32> values; /* +0x0 */
    Float4 unknown18;          /* +0x18 */
    Float4 unknown28;          /* +0x28 */
    u32 unknown38;             /* +0x38: not set by the constructor */
    int unknown3c;             /* +0x3c */
    u32 unknown40;             /* +0x40: not set by the constructor */
    int unknown44;             /* +0x44 */
};

/* derived names: the walk turn's relay at +0x7d0, which FUN_003be1e0 empties
 * whole (0x3be344 to 0x3be41c) */
struct Relay016a8e30 /* derived name */
{
    Relay016a8e30()
        : unknown0(0), unknown20(0.0f, 0.0f, 0.0f, 0.0f), unknown30(0.0f, 0.0f, 0.0f, 0.0f),
          unknown48(0)
    {
    }

    int unknown0;      /* +0x0 */
    Float4A unknown10; /* +0x10: not set by the constructor */
    Float4A unknown20; /* +0x20 */
    Float4A unknown30; /* +0x30 */
    Name name40;       /* +0x40 */
    Name name44;       /* +0x44 */
    int unknown48;     /* +0x48 */
};

/* derived names: the wall scan's hits at +0x870: two arrays with room for
 * 64, 64 queries in place and their count, which the destructor clears
 * before the queries go (`mov dword [r13+0x34a0], 0` ahead of the loop over
 * all 64 at 0x3996e5) */
struct Scan016a8e30 /* derived name */
{
    Scan016a8e30()
        : unknown2c38(0.0f), unknown2c3c(0.0f), unknown2c40(0.0f), unknown2c44(1), unknown2c48(0)
    {
        count = 0;
        values0.clearOwned(64);
        values18.clearOwned(64);
    }

    ~Scan016a8e30()
    {
        count = 0;
    }

    Array01343a80<Element016a8e30_30> values0;  /* +0x0 */
    Array01343a80<Element016a8e30_30> values18; /* +0x18 */
    Member013455b0 records[64];                 /* +0x30 */
    u32 count;                                  /* +0x2c30 */
    u8 unknown2c34[0x4];
    float unknown2c38; /* +0x2c38 */
    float unknown2c3c; /* +0x2c3c */
    float unknown2c40; /* +0x2c40 */
    int unknown2c44;   /* +0x2c44 */
    int unknown2c48;   /* +0x2c48 */
};

/* derived names: the member at +0x3640: two vectors, VECTOR_W from the
 * constructor (0x3970c0 to 0x39712d), and a name */
struct Gaze016a8e30 /* derived name */
{
    Gaze016a8e30(const Float4A &vector) : unknown0(0)
    {
        unknown10.set(vector.x, vector.y, vector.z, vector.w);
        unknown20.set(vector.x, vector.y, vector.z, vector.w);
    }

    int unknown0;      /* +0x0 */
    Float4A unknown10; /* +0x10 */
    Float4A unknown20; /* +0x20 */
    Name name30;       /* +0x30 */
};

/* derived names: one of the four 0xa0-byte members from +0x3770, each made
 * by the same stores in the same order (0x397168 to 0x397246 the first) */
struct Part016a8e30_3770 /* derived name */
{
    Part016a8e30_3770() : unknown0(1), unknown10(4.0f), unknown70(0)
    {
        reset();
    }

    void reset() /* derived name */
    {
        unknown8 = 0;
        unknown4 = 1;
        unknown14 = 0;
        unknown30 = 0;
        unknown50 = 0;
        unknownc = 0;
        unknown18 = 0;
        unknown34 = 0;
        unknown54 = 0;
        unknown74 = 0.0f;
        unknown78 = 0.0f;
        unknown7c = 0.0f;
    }

    int unknown0;    /* +0x0 */
    int unknown4;    /* +0x4 */
    int unknown8;    /* +0x8 */
    int unknownc;    /* +0xc */
    float unknown10; /* +0x10 */
    int unknown14;   /* +0x14 */
    int unknown18;   /* +0x18 */
    u8 unknown1c[0x4];
    Float4A unknown20; /* +0x20: not set by the constructor */
    int unknown30;     /* +0x30 */
    int unknown34;     /* +0x34 */
    u8 unknown38[0x8];
    Float4A unknown40; /* +0x40: not set by the constructor */
    int unknown50;     /* +0x50 */
    int unknown54;     /* +0x54 */
    u8 unknown58[0x8];
    Float4A unknown60;           /* +0x60: not set by the constructor */
    int unknown70;               /* +0x70 */
    float unknown74;             /* +0x74 */
    float unknown78;             /* +0x78 */
    float unknown7c;             /* +0x7c */
    Array01343a80<u32> values80; /* +0x80 */
};

/* derived names: the member at +0x39f0: two arrays, the second with room
 * for 16 (0x39753a to 0x3976fb) */
struct Sets016a8e30 /* derived name */
{
    Sets016a8e30() : unknown0(0), unknown4(0)
    {
        elements20.clearOwned(16);
    }

    int unknown0;                                   /* +0x0 */
    int unknown4;                                   /* +0x4 */
    Array01343a80<Element016a8e30_39f8> elements8;  /* +0x8 */
    Array01343a80<Element016a8e30_3a10> elements20; /* +0x20 */
};

/* derived names: an array and an index, -1 for none (+0x3ab0, +0x3ad0 and
 * +0x3af0) */
struct Indexed016a8e30 /* derived name */
{
    Indexed016a8e30() : index(-1) {}

    Array01343a80<u32> values; /* +0x0 */
    int index;                 /* +0x18 */
};

/* derived names: the member at +0x3b30 (0x39785c to 0x3978c0) */
struct Crumbs016a8e30 /* derived name */
{
    Crumbs016a8e30()
    {
        values.removeAll();
        unknown18 = 0;
        unknown40 = 0;
    }

    Array01343a80<u32> values; /* +0x0 */
    int unknown18;             /* +0x18 */
    u8 unknown1c[0x24];
    int unknown40; /* +0x40 */
    u8 unknown44[0xc];
};

/* derived names: the member at +0x3b80 (0x3978d8 to 0x39793a) */
struct Trail016a8e30 /* derived name */
{
    Trail016a8e30() : unknown18(0), unknown1c(0), unknown20(0)
    {
        values.removeAll();
    }

    Array01343a80<u32> values; /* +0x0 */
    int unknown18;             /* +0x18 */
    int unknown1c;             /* +0x1c */
    int unknown20;             /* +0x20 */
};

/* derived names: the class whose vtable is at 0x16a8e30
 * (config/vtables.derived.base.txt, stored by FUN_00396440 FUN_00398d90), 0x3c50 bytes
 * (`mov edi, 0x3c50` before operator new in its creator FUN_00387450),
 * derived from Object016b9108 (its complete destructor FUN_00398d90 ends
 * with that class's destructor in line and stores no other vptr). Its
 * constructor FUN_00396440 is in func_003a6fc0.cpp. Registered as
 * "CondorPathGen" (type 0x57d0e68, FUN_003875b0): the fields marked
 * registered carry its names; the others are traced in the constructor and
 * where the complete destructor tears them down, the last first, after the
 * records at +0x3558 (made with new[]) are deleted. FUN_0039a4c0, slot 1, is the
 * deleting destructor. */
class Object016a8e30 : public Object016b9108 /* derived name */
{
  public:
    Object016a8e30(const Name &name); /* FUN_00396440 */
    virtual ~Object016a8e30();

    /* derived name: FUN_003a7c40 (func_003bd310.cpp), the condor's path
     * moved up or down to the navigation mesh when dynamicFitPath is set */
    void fitPath(Object016a8430 *condor);
    int FUN_003d5ba0(Object016a8430 *condor, WallGaze003d5ba0 *query);
    void FUN_003bcdc0(Object016a8430 *condor);

  private:
    void resetFields(); /* derived name */

    u8 unknown24[0x4];
    int unknown28; /* +0x28 */
    int unknown2c; /* +0x2c */
    int unknown30; /* +0x30 */
    u8 unknown34[0x4];
    Values016a8e30_38 values38;        /* +0x38 */
    int isDiscretePathMode;            /* +0x80: registered */
    int reqDiscretePathMode;           /* +0x84: registered */
    int unknown88;                     /* +0x88 */
    float totalFrontLen;               /* +0x8c: registered */
    float totalBackLen;                /* +0x90: registered */
    float cutFrontLen;                 /* +0x94: registered */
    float frontFullLen;                /* +0x98: registered */
    float minBackLen;                  /* +0x9c: registered */
    float apDetourReconizeLen;         /* +0xa0: registered */
    int dpBehaviorFlags;               /* +0xa4: registered */
    float dpHeadLength;                /* +0xa8: registered */
    float dpBodySize;                  /* +0xac: registered */
    Array01343a80<u32> pathCurvatures; /* +0xb0: registered */
    int suspendTick;                   /* +0xc8: registered */
    int suspendReqMakePath;            /* +0xcc: registered */
    int readyAp;                       /* +0xd0: registered */
    int readyBuild;                    /* +0xd4: registered */
    int readyExtend;                   /* +0xd8: registered */
    int readyUpdate;                   /* +0xdc: registered */
    int readyBhvPathRefresh;           /* +0xe0: registered */
    int flipDiscretePath;              /* +0xe4: registered */
    int flipFreeMoveGoalPath;          /* +0xe8: registered */
    int unknownec;                     /* +0xec */
    int flipTurnPath;                  /* +0xf0: registered */
    int flipNearSlidePath;             /* +0xf4: registered */
    int unknownf8;                     /* +0xf8 */
    int moveFront;                     /* +0xfc: registered */
    int canViewGoal;                   /* +0x100: registered */
    int canViewDestination;            /* +0x104: registered */
    int unknown108;                    /* +0x108 */
    int onRefresh;                     /* +0x10c: registered */
    int unknown110;                    /* +0x110 */
    int unknown114;                    /* +0x114 */
    int unknown118;                    /* +0x118 */
    int unknown11c;                    /* +0x11c */
    int unknown120;                    /* +0x120 */
    u8 unknown124[0xc];
    Float4A unknown130; /* +0x130 */
    int onSuddenBrake;  /* +0x140: registered */
    int unknown144;     /* +0x144 */
    int unknown148;     /* +0x148 */
    int unknown14c;     /* +0x14c */
    int unknown150;     /* +0x150 */
    Name name154;       /* +0x154 */
    u8 unknown158[0x8];
    int unknown160;          /* +0x160 */
    int unknown164;          /* +0x164 */
    int unknown168;          /* +0x168 */
    int unknown16c;          /* +0x16c */
    int isInjuredMode;       /* +0x170: registered */
    int wbEscFromNarrow;     /* +0x174: registered */
    int unknown178;          /* +0x178 */
    int unknown17c;          /* +0x17c */
    int reqSkipPathUpdate;   /* +0x180: registered */
    int isOutOfNavmesh;      /* +0x184: registered */
    int isSafeFollowPath;    /* +0x188: registered */
    int isRecoverFollowPath; /* +0x18c: registered */
    Float4A followFailPos;   /* +0x190: registered */
    int unknown1a0;          /* +0x1a0 */
    u8 unknown1a4[0x5c];
    int safeTurnPath;        /* +0x200: registered */
    int helpTurnPath;        /* +0x204: registered */
    int existsWalkTurn;      /* +0x208: registered */
    int existsLightWalkTurn; /* +0x20c: registered */
    int unknown210;          /* +0x210 */
    int walkTurnDir;         /* +0x214: registered */
    float
        unknown218; /* +0x218: added to cutFrontLen and less it, the stretch of the way (0x3d5c06) */
    int unknown21c;        /* +0x21c */
    int unsafePointOnPath; /* +0x220: registered */
    u8 unknown224[0x1c];
    float turnCheckRayL;                         /* +0x240: registered */
    int hasKnot;                                 /* +0x244: registered */
    int isCharaInPillarArea;                     /* +0x248: registered */
    int foundDetourPillarRoute;                  /* +0x24c: registered */
    Array01343a80<Float4A> values250;            /* +0x250 */
    Array01343a80<Element016a8e30_30> values268; /* +0x268 */
    Float4A bhvPathFrontPos;                     /* +0x280: registered */
    Float4A bhvPathFrontDir;                     /* +0x290: registered */
    Float4A bhvPathBackPos;                      /* +0x2a0: registered */
    Float4A frontBodyPos;                        /* +0x2b0: registered */
    Float4A frontBodyDir;                        /* +0x2c0: registered */
    Float4A backBodyPos;                         /* +0x2d0: registered */
    Float4A backBodyDir;                         /* +0x2e0: registered */
    Float4A frontCutPos;                         /* +0x2f0: registered */
    Float4A frontCutDir;                         /* +0x300: registered */
    Float4A unknown310;                          /* +0x310 */
    Float4A unknown320;                          /* +0x320 */
    Float4A unknown330;                          /* +0x330 */
    /* +0x340: four words of their own, copied one by one (0x39e0c9 to 0x39e0ea);
     * the first and the last read as floats (0x3a65df, 0x39a60d) */
    float unknown340;
    float unknown344;   /* +0x344 */
    float unknown348;   /* +0x348 */
    float unknown34c;   /* +0x34c */
    Float4A unknown350; /* +0x350 */
    int unknown360;     /* +0x360 */
    u8 unknown364[0xc];
    Float4A unknown370;                           /* +0x370 */
    Array01343a80<Element016a8e30_380> values380; /* +0x380 */
    Array01343a80<Element016a8e30_30> values398;  /* +0x398 */
    Ref00503fb0<Object016b9108> reference3b0;     /* +0x3b0 */
    Ref00503fb0<Object016b9108> reference3b8;     /* +0x3b8 */
    Float4A unknown3c0;                           /* +0x3c0: VECTOR_W when the two are emptied */
    Ref00503fb0<Object016b9108> reference3d0;     /* +0x3d0 */
    Ref00503fb0<Object016b9108> reference3d8;     /* +0x3d8 */
    Float4A unknown3e0;                           /* +0x3e0: VECTOR_W when the two are emptied */
    Ref00503fb0<Object016b9108> reference3f0;     /* +0x3f0 */
    Ref00503fb0<Object016b9108> reference3f8;     /* +0x3f8 */
    Float4A unknown400;                           /* +0x400: VECTOR_W when the two are emptied */
    Ref00503fb0<Object016b9108> reference410;     /* +0x410 */
    Ref00503fb0<Object016b9108> reference418;     /* +0x418 */
    Float4A unknown420;                           /* +0x420: VECTOR_W when the two are emptied */
    float unknown430;                             /* +0x430 */
    float unknown434;                             /* +0x434 */
    u8 unknown438[0x18];
    int unknown450;   /* +0x450 */
    float unknown454; /* +0x454 */
    u8 unknown458[0x18];
    float unknown470; /* +0x470 */
    int unknown474;   /* +0x474 */
    u8 unknown478[0x18];
    int unknown490; /* +0x490 */
    u8 unknown494[0x1c];
    int unknown4b0; /* +0x4b0 */
    u8 unknown4b4[0x1c];
    int unknown4d0; /* +0x4d0 */
    int unknown4d4; /* +0x4d4 */
    int unknown4d8; /* +0x4d8 */
    u8 unknown4dc[0x4];
    Array01343a80<u32> values4e0;     /* +0x4e0 */
    Array01343a80<u32> values4f8;     /* +0x4f8 */
    Array01343a80<u32> values510;     /* +0x510 */
    Array01343a80<u32> values528;     /* +0x528 */
    Array01343a80<u32> values540;     /* +0x540 */
    Array01343a80<u32> values558;     /* +0x558 */
    Array01343a80<u32> values570;     /* +0x570 */
    Array01343a80<Float4A> values588; /* +0x588 */
    int unknown5a0;                   /* +0x5a0 */
    int reqResetPath;                 /* +0x5a4: registered */
    int reqBuildStraight;             /* +0x5a8: registered */
    int unknown5ac;                   /* +0x5ac */
    int dynamicFitPath;               /* +0x5b0: registered */
    float wallRadiusMulMin;           /* +0x5b4: registered */
    float wallSepForceMin;            /* +0x5b8: registered */
    float pillarAreaWallRadiusMulMin; /* +0x5bc: registered */
    float pillarAreaWallSepForceMin;  /* +0x5c0: registered */
    float biasWallSensorRadius;       /* +0x5c4: registered */
    float biasWallSepForce;           /* +0x5c8: registered */
    u8 unknown5cc[0x14];
    float biasTurnMargin;            /* +0x5e0: registered */
    int isCrossAprVol;               /* +0x5e4: registered */
    float toCrossAprVolDist;         /* +0x5e8: registered */
    int unknown5ec;                  /* +0x5ec */
    int buildRevPathStart;           /* +0x5f0: registered */
    int buildRevPathIsFinish;        /* +0x5f4: registered */
    float buildRevPathStraightAngle; /* +0x5f8: registered */
    int buildRevPathOnTurnEdge;      /* +0x5fc: registered */
    int unknown600;                  /* +0x600 */
    int buildWbPathStart;            /* +0x604: registered */
    int buildWbPathIsFinish;         /* +0x608: registered */
    u8 unknown60c[0x4];
    Float4A walkbackGoal;     /* +0x610: registered */
    int useWalkbackPath;      /* +0x620: registered */
    int readyBuildActionPath; /* +0x624: registered */
    float pathLen;            /* +0x628: registered */
    float toGoalPathLen;      /* +0x62c: registered */
    int relaxLevel;           /* +0x630: registered */
    u8 unknown634[0x4];
    Ref00503fb0<Object016b9108> reference638; /* +0x638: registered "DetailPath" */
    Ref00503fb0<Object016b9108> reference640; /* +0x640: registered "DetailPath" */
    int useDestDP;                            /* +0x648: registered */
    int reqUseGoalDP;                         /* +0x64c: registered */
    int reqDisableGoalControl;                /* +0x650: registered */
    int unknown654;                           /* +0x654 */
    int isActionArea;                         /* +0x658: registered */
    int isSpApproach;                         /* +0x65c: registered */
    int isSpAprArea;                          /* +0x660: registered */
    int isSpCounterApr;                       /* +0x664: registered */
    int unknown668;                           /* +0x668 */
    int isOnAwkeFromEscape;                   /* +0x66c: registered */
    int isOnTurnEdge;                         /* +0x670: registered */
    u8 unknown674[0xc];
    Float4A frontTransitionOffset;        /* +0x680: registered */
    Float4A unknown690;                   /* +0x690 */
    int enabledControlFrontGoal;          /* +0x6a0: registered */
    int selectPrioBehaviorPath;           /* +0x6a4: registered */
    int disableKeepBodyLengthUntilXZAnim; /* +0x6a8: registered */
    float poseLimitScale;                 /* +0x6ac: registered */
    void *unknown6b0;                     /* +0x6b0 */
    float lastPoseLimitScale;             /* +0x6b8: registered */
    u8 unknown6bc[0x4];
    Array01343a80<Name> names6c0; /* +0x6c0 */
    int interpolateRotDir;        /* +0x6d8: registered */
    u8 unknown6dc[0x4];
    Array01343a80<Name> freemovePredictAnims;     /* +0x6e0: registered */
    Array01343a80<Name> names6f8;                 /* +0x6f8 */
    Array01343a80<u32> freemovePredictCmds;       /* +0x710: registered */
    int freemoveFrontMove;                        /* +0x728: registered */
    int freemoveAlongBhvPath;                     /* +0x72c: registered */
    int freemoveAlongLinePath;                    /* +0x730: registered */
    int lastFreemoveAlongLinePath;                /* +0x734: registered */
    int freemoveWanderingBack;                    /* +0x738: registered */
    int reqFreemoveWanderingBack;                 /* +0x73c: registered */
    float freemoveBackRotFrontSmplRate;           /* +0x740: registered */
    float freemoveLimitScaleRatio;                /* +0x744: registered */
    float freemoveCurvFixCutLen;                  /* +0x748: registered */
    float freemoveCurvMaxTurnRadius;              /* +0x74c: registered */
    float freemoveCurvProgressRate;               /* +0x750: registered */
    float freemoveCurvFixRotSclThr;               /* +0x754: registered */
    float freemoveSclAmp;                         /* +0x758: registered */
    float curAnimZProgress;                       /* +0x75c: registered */
    float tmpZProgress;                           /* +0x760: registered */
    float paramSetsMaxDistnace;                   /* +0x764: registered */
    Array01343a80<u32> wallSensorRadiusParamSets; /* +0x768: registered */
    Array01343a80<u32> values780;                 /* +0x780 */
    float dbgWallSensorRadius;                    /* +0x798: registered */
    float dbgWallSensorRadiusMul;                 /* +0x79c: registered */
    int processState;                             /* +0x7a0: registered */
    int unknown7a4;                               /* +0x7a4 */
    int unknown7a8;                               /* +0x7a8 */
    int unknown7ac;                               /* +0x7ac */
    u8 unknown7b0[0x10];
    int reqWalkTurnProcessPathLock;       /* +0x7c0: registered */
    int reqCancelWalkTurnProcessPathLock; /* +0x7c4: registered */
    int walkTurnProcessPathLock;          /* +0x7c8: registered */
    int unknown7cc;                       /* +0x7cc */
    Relay016a8e30 relay7d0;               /* +0x7d0 */
    int useJunctionRelay;                 /* +0x820: registered */
    int foundTurnRelayPoint;              /* +0x824: registered */
    u8 unknown828[0x8];
    Float4A toRelayRouteDir;  /* +0x830: registered */
    Float4A junctionRelayPos; /* +0x840: registered */
    u8 unknown850[0x20];
    Scan016a8e30 scan870;                         /* +0x870 */
    Array01343a80<Element016a8e30_30> values34c0; /* +0x34c0 */
    Array01343a80<WallSample005229a0> values34d8; /* +0x34d8: FUN_005229a0 (0x3d767e) */
    float scanWallRayLength;                      /* +0x34f0: registered */
    float scanWallStep;                           /* +0x34f4: registered */
    u8 unknown34f8[0x38];
    int unknown3530;        /* +0x3530 */
    int unknown3534;        /* +0x3534 */
    float wallInflSmplIntv; /* +0x3538: registered */
    int unknown353c;        /* +0x353c */
    u8 unknown3540[0x10];
    float wallInflSrchArea; /* +0x3550: registered */
    u8 unknown3554[0x4];
    Member013455b0 *records3558;                     /* +0x3558: 24, made with new[] */
    Array01343a80<WallInflSpace003d6020> values3560; /* +0x3560 */
    Array01343a80<WallInflSpace003d6020> values3578; /* +0x3578 */
    int unknown3590;                                 /* +0x3590 */
    u8 unknown3594[0x1c];
    float wallInflExecSpace;         /* +0x35b0: registered */
    float wallInflReconizeArea;      /* +0x35b4: registered */
    int unknown35b8;                 /* +0x35b8 */
    int unknown35bc;                 /* +0x35bc */
    int unknown35c0;                 /* +0x35c0 */
    float wallInflGazeDstPointDist;  /* +0x35c4: registered */
    float wallInflGazePointNrmlDist; /* +0x35c8: registered */
    u8 unknown35cc[0x14];
    int unknown35e0; /* +0x35e0 */
    u8 unknown35e4[0xc];
    Float4A wallToGaze; /* +0x35f0 */       /* derived name */
    Float4A gazeWallPosition; /* +0x3600 */ /* derived name */
    int wallInflActionGazeCancel;           /* +0x3610: registered */
    int wallInflActionGazeCancelExec;       /* +0x3614: registered */
    int wallInflTurnGazeControlExec;        /* +0x3618: registered */
    float wallInflTurnGazeControlWallDist;  /* +0x361c: registered */
    float wallInflTurnGazeControlForward;   /* +0x3620: registered */
    int unknown3624;                        /* +0x3624 */
    u8 unknown3628[0x18];
    Gaze016a8e30 gaze3640; /* +0x3640 */
    int unknown3680;       /* +0x3680 */
    u8 unknown3684[0x3c];
    int wallInflGazeSuspendFlags; /* +0x36c0: registered */
    u8 unknown36c4[0xc];
    int unknown36d0; /* +0x36d0 */
    u8 unknown36d4[0xc];
    int unknown36e0; /* +0x36e0 */
    u8 unknown36e4[0x6c];
    int unknown3750; /* +0x3750 */
    int unknown3754; /* +0x3754 */
    int unknown3758; /* +0x3758 */
    u8 unknown375c[0x4];
    int unknown3760; /* +0x3760 */
    int passVerify;  /* +0x3764: registered */
    u8 unknown3768[0x8];
    Part016a8e30_3770 part3770; /* +0x3770 */
    Part016a8e30_3770 part3810; /* +0x3810 */
    Part016a8e30_3770 part38b0; /* +0x38b0 */
    Part016a8e30_3770 part3950; /* +0x3950 */
    Sets016a8e30 sets39f0;      /* +0x39f0 */
    int dbgFlags;               /* +0x3a28: registered */
    int dispFlags;              /* +0x3a2c: registered */
    u8 unknown3a30[0x20];
    int unknown3a50; /* +0x3a50 */
    u8 unknown3a54[0x2c];
    int unknown3a80; /* +0x3a80 */
    u8 unknown3a84[0xc];
    int unknown3a90; /* +0x3a90 */
    u8 unknown3a94[0xc];
    int unknown3aa0; /* +0x3aa0 */
    int unknown3aa4; /* +0x3aa4 */
    int unknown3aa8; /* +0x3aa8 */
    u8 unknown3aac[0x4];
    Indexed016a8e30 values3ab0;                       /* +0x3ab0 */
    Indexed016a8e30 values3ad0;                       /* +0x3ad0 */
    Indexed016a8e30 values3af0;                       /* +0x3af0 */
    Array01343a80<Element016a8e30_3b10> elements3b10; /* +0x3b10 */
    int dispBreadCrumbFlags;                          /* +0x3b28: registered */
    int freemoveFlags;                                /* +0x3b2c: registered */
    Crumbs016a8e30 crumbs3b30;                        /* +0x3b30 */
    Trail016a8e30 trail3b80;                          /* +0x3b80 */
    u8 unknown3ba8[0x28];
    Array01343a80<u32> values3bd0; /* +0x3bd0 */
    Array01343a80<u32> values3be8; /* +0x3be8 */
    int unknown3c00;               /* +0x3c00 */
    u8 unknown3c04[0x4];
    Array01343a80<u32> values3c08; /* +0x3c08 */
    Array01343a80<u32> values3c20; /* +0x3c20 */
    Array01343a80<u32> values3c38; /* +0x3c38 */
};

#endif
