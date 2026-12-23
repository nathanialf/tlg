/* src/include/tlg_game_object016a8650.h: the class whose vtable is at 0x16a8650
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8650_H
#define TLG_GAME_OBJECT016A8650_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_fieldvector.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_part0134af20.h"
#include "tlg_math.h"

struct Object003319f0; /* func_00332190.cpp */

/* derived names: an element of the array at +0x2618 of Object016a8650,
 * 0x20 bytes aligned 16 (the constructor's clear(27) asks for 0x360 bytes
 * aligned 0x10): the point's four lanes, a float and an int, stored one
 * by one where FUN_0032faa0 appends one (0x3312a3 to 0x3312bb) */
struct Point0032faa0 /* derived name */
{
    Float4A point0;  /* +0x0 */
    float unknown10; /* +0x10: compared with 0.0 (0x331306) */
    int unknown14;   /* +0x14 */
};

/* derived names: the class whose vtable is at 0x16a8650
 * (config/vtables.derived.base.txt, stored by FUN_0032e7e0 FUN_0032ed50), 0x27b0 bytes
 * (`mov edi, 0x27b0` before operator new in its creator FUN_00326ab0),
 * derived from Object016b9108 (its creator leaves the type's record for
 * that constructor); the classes between are not traced. Its constructor
 * FUN_0032e7e0 (leaf_0032ed50.cpp) sets its fields; its destructor
 * FUN_0032ed50, the key function (leaf_0032ed50.cpp), tears them down,
 * last first. */
class Object016a8650 : public Object016b9108 /* derived name */
{
  public:
    Object016a8650(const Name &name); /* FUN_0032e7e0 */
    virtual ~Object016a8650();

    void reset(); /* derived name: FUN_0032f0b0, leaf_0032f0b0.cpp */

    /* derived name: reset(), then what a pulse was asked for and stopped at
     * put back too. In line in FUN_00301810 (0x3019f8 to 0x301a83), its one
     * site: that it is a member is inferred from the condor's other parts,
     * whose resets are functions of their own */
    void resetAll()
    {
        reset();
        finishedElapsedTime = -1.0f;
        reqFreeMode = 0;
        reqBattleMode = 0;
        suspendFatigue = 0;
        overwriteTailDstPos = FieldVector(0.0f, 0.0f, 0.0f, 0.0f);
        overwriteBaseStartCmd = Name();
        targetPosAtCancel = FieldVector(0.0f, 0.0f, 0.0f, 0.0f);
        aiPosAtCancel = FieldVector(0.0f, 0.0f, 0.0f, 0.0f);
    }

    /* derived name: FUN_00331ba0, func_00332190.cpp */
    void placeAhead(const Object003319f0 *holder);

    /* whether the holder is linked (nonzero), func_00332190.cpp; not
     * written, so it keeps its address for a name */
    int FUN_0032f230(const Object003319f0 *holder) const;

    /* derived name: FUN_0032f430, func_00332190.cpp */
    void release(Object003319f0 *holder);

  private:
    /* The fields' names and offsets are the type's registration's
     * ("CondorAi2TailPulse", 0x27b0 bytes, FUN_00326c10 at 0x32e630); its
     * records' kinds give the types: 0 an int, 4 a float, 7 a vector,
     * 10 a name. */
    int state;         /* +0x24: the stage of the pulse; release() keeps the target when it is 2 */
    int mode;          /* +0x28 */
    int mode2;         /* +0x2c */
    int reqFreeMode;   /* +0x30 */
    int reqBattleMode; /* +0x34 */
    float shotWaitElapesedTime;          /* +0x38 */
    float afterShotLoopElapesedTime;     /* +0x3c */
    float finishedElapsedTime;           /* +0x40: -1.0 from the constructor */
    int isStartEffect;                   /* +0x44 */
    int repeatCount;                     /* +0x48 */
    int isPlayingPulseAnim;              /* +0x4c */
    int isPlayingPulseAllowAnim;         /* +0x50 */
    int isPlayingPulseStandbyLoopAnim;   /* +0x54 */
    int isPlayingPulseAfterShotLoopAnim; /* +0x58 */
    int isPlayingStopAnim;               /* +0x5c */
    float liftTailElapsedTime;           /* +0x60 */
    int isAimComplete;                   /* +0x64 */
    float aimCompleteRatio;              /* +0x68 */
    float aimElapesedTime;               /* +0x6c */
    int motionType;                      /* +0x70 */
    int isAfterStandby;                  /* +0x74 */
    int requestFatigue;                  /* +0x78 */
    int suspendFatigue;                  /* +0x7c */
    float fatigueElapsedTime;            /* +0x80 */
    Name overwriteBaseStartCmd;          /* +0x84 */
    float tailDstSearchExtent;           /* +0x88 */
    FieldVector tailDstPos;              /* +0x90 */
    FieldVector
        tailSrcPos; /* +0xa0: placeAhead() sets it, reset() clears it (`vmovaps` at 0x32f11d) */
    int tailDstId;  /* +0xb0: -1 from the constructor and reset() */

  public:
    /* +0xc0: a script sets it, its w 1 (FUN_00331f60: `vmovaps xmmword
     * [r12+0xc0]` at 0x332135) */
    FieldVector overwriteTailDstPos;

  private:
    int isTailDstSwitching;       /* +0xd0 */
    int isTailDstLock;            /* +0xd4 */
    int isCheck2ndRayWithRagdoll; /* +0xd8 */
    float aimSearchRemainingTime; /* +0xdc */
    float tailDstFailureTime;     /* +0xe0 */
    int rayCastState;             /* +0xe4 */
    /* +0xf0 and +0x1380: two sets of 27 members, each made by
     * FUN_013455b0 (the constructor's 54 calls, 0xb0 apart), each one's
     * reference at +0x98 dropped by the destructor, last first */
    Member013455b0 entriesF0[27];
    Member013455b0 entries1380[27];
    int secondRaysNum; /* +0x2610: registered as "2ndRaysNum" */
    /* +0x2618: the points FUN_0032faa0 appends; the constructor empties
     * it with a capacity of 27 (clear(27), inline: 0x32ec01) */
    Array01343a80<Point0032faa0> points2618;
    int isPenetrationBasePoint; /* +0x2630 */
    /* +0x2640: made by FUN_013455b0, then reset again at the end of the
     * constructor and by reset() (+0x2670 -1.0, the reference at +0x26d8
     * emptied by compare-and-swap, +0x26c0 0, +0x2674 -1, +0x26e0 0) */
    Member013455b0 member2640;
    FieldVector
        targetPos; /* +0x26f0: cleared unaligned by the constructor (0x32eb7a), copied aligned by release() (0x32f4b0) */
    Name targetEntName;        /* +0x2700 */
    FieldVector lastTargetPos; /* +0x2710 */
    FieldVector
        targetPosAtCancel; /* +0x2720: targetPos when release() finds the holder linked, else zero */
    FieldVector aiPosAtCancel;             /* +0x2730: the holder's position then, else zero */
    float param_afterShotLoopTime;         /* +0x2740 */
    float param_fatigueTime;               /* +0x2744 */
    float param_fatigueShotNum;            /* +0x2748 */
    float param_selectFrontMotionAngle;    /* +0x274c */
    float param_selectSideMotionAngle;     /* +0x2750 */
    float param_selectColumnMotionAngle;   /* +0x2754 */
    float param_navmeshSpChkExtent;        /* +0x2758 */
    float param_navmeshAllowingFrontSpace; /* +0x275c */
    float param_navmeshAllowingRearSpace;  /* +0x2760 */
    float param_aimLimitTime;              /* +0x2764 */
    float param_srcOriginOffsetY;          /* +0x2768 */
    float param_searchExtentShort;         /* +0x276c */
    float param_searchExtentMiddle;        /* +0x2770 */
    float param_searchExtentLong;          /* +0x2774 */
    float param_tailSrcZOffsetShort;       /* +0x2778 */
    float param_tailSrcZOffsetMiddle;      /* +0x277c */
    float param_tailSrcZOffsetLong;        /* +0x2780 */
    float param_raycastTgtOffset;          /* +0x2784 */
    float param_aimCancelTime;             /* +0x2788 */
    float param_aimCalcintervalTime;       /* +0x278c */
    float param_marginOfWall;              /* +0x2790 */
    float param_marginOfCondor;            /* +0x2794 */
    float param_marginOfTarget;            /* +0x2798 */
    float param_effectDispDelayTime;       /* +0x279c */
    float param_furBristleTime;            /* +0x27a0 */
    float param_repeatShotReserveTime;     /* +0x27a4 */
    int param_isEnableChkPlayerIntersect;  /* +0x27a8 */
    float param_freePulseIntervalTime;     /* +0x27ac */
};

#endif
