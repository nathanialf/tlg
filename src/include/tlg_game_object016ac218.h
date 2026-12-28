/* src/include/tlg_game_object016ac218.h: the class whose vtable is at 0x016ac218 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AC218_H
#define TLG_GAME_OBJECT016AC218_H

#include "tlg_game_object016aed28.h"

/* the filter the constructor sets (func_00685a40.cpp builds it) */
extern Name D_58136b8;

/* derived names: the class whose vtable is at 0x16ac218
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00681b50
 * and its complete destructor FUN_00684c00), over Object016aed28 (its slot
 * 45 is its own, FUN_00684ea0). Its fields are traced where the destructor
 * tears them down: five names and a reference another thread may replace
 * at +0x5e0. */
class Object016ac218 : public Object016aed28 /* derived name */
{
  public:
    /* inlined into the creator FUN_00681b50 after the base's 0x83dcb0: the
     * fields from +0x580 to +0x5dc zero (three overlapping 32-byte stores)
     * and the shared reference empty, then the filter and the shape mark set
     * as slot 25 does, and the colour and its scale (0x681c97 to 0x681d0b) */
    Object016ac218(const Name &name)
        : Object016aed28(name), priority(0.0f), validFlags(0), command(0), lifetime(0.0f),
          approachAngle(0.0f), enterCt(0), enableFuncValidTime(0.0f), enableFuncResult(0),
          pulseViewRatio(0.0f), status(0), relativeAngle(0.0f), ratio(0.0f), previousRatio(0.0f),
          refRatio(0.0f), distance(0.0f), timer(0.0f), validTimer(0.0f), ct(0)
    {
        name540 = D_58136b8;
        flags |= 0x10;
        unknown4fc.color = 0xffffb010;
        unknown4fc.scale = 1.0f;
    }

    virtual ~Object016ac218();

    /* called by FUN_00645d80 (0x64956e) */
    void FUN_006854d0();

    Name name580;              /* +0x580: registered "id" */
    float priority;            /* +0x584: registered */
    int validFlags;            /* +0x588: registered */
    int command;               /* +0x58c: registered */
    Name name590;              /* +0x590: registered "directNarrowWarpObjName" */
    float lifetime;            /* +0x594: registered */
    float approachAngle;       /* +0x598: registered */
    unsigned enterCt;          /* +0x59c: registered */
    Name name5a0;              /* +0x5a0: registered "param" */
    Name name5a4;              /* +0x5a4: registered "enableFuncName" */
    Name name5a8;              /* +0x5a8: registered "enableFuncArg" */
    float enableFuncValidTime; /* +0x5ac: registered */
    int enableFuncResult;      /* +0x5b0: registered */
    float pulseViewRatio;      /* +0x5b4: registered */
    int status;                /* +0x5b8: registered */
    float relativeAngle;       /* +0x5bc: registered */
    float ratio;               /* +0x5c0: registered */
    float previousRatio;       /* +0x5c4: refRatio of the step before (derived name; 0x6854fa) */
    float refRatio;            /* +0x5c8: registered */
    float distance;            /* +0x5cc: registered */
    float timer;               /* +0x5d0: registered */
    float validTimer;          /* +0x5d4: registered */
    unsigned ct;               /* +0x5d8: registered */

  private:
    u8 unknown5dc[0x4];

  public:
    AtomicRef0045c470<Object016b9108> shared5e0; /* +0x5e0 */
};

/* derived name: the type of Object016ac218, registered "GameCameraVolume"
 * (0x5f0 bytes, parent Volume, FUN_00681d50 0x6848e5) */
extern Type00503fb0 *D_58136c0;

#endif
