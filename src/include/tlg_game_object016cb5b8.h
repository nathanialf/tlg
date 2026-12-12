/* src/include/tlg_game_object016cb5b8.h: the class whose vtable is at 0x16cb5b8
 * (game region; docs/TARGETS.md), registered as PointingCameraParam. */
#ifndef TLG_GAME_OBJECT016CB5B8_H
#define TLG_GAME_OBJECT016CB5B8_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_float2.h"
#include "tlg_game_name.h"
#include "tlg_math.h"

/* derived names: a spring of the pointing camera: a kind (+0x0, not
 * registered: 1, or 3 for the camera's direction), then the registered
 * "_Str", "_Range" and "_Fric" (0x690560: each spring's four stores) */
struct PointingSpring { /* derived name */

    PointingSpring(float Str, float rangeX, float rangeY, float fricX, float fricY)
        : kind(1), Str(Str), Range(rangeX, rangeY), Fric(fricX, fricY)
    {
    }

    /* a spring of another kind: built as the first, then its kind set
     * (the stores of 3 at +0x60 and +0x280 follow the spring's others) */
    PointingSpring(int kind, float Str, float rangeX, float rangeY, float fricX, float fricY)
        : PointingSpring(Str, rangeX, rangeY, fricX, fricY)
    {
        this->kind = kind;
    }

    int kind;     /* +0x0 */
    float Str;    /* +0x4 */
    Float2 Range; /* +0x8 */
    Float2 Fric;  /* +0x10 */
};

/* the registered "Base_Pointing_*" fields and their three twins
 * (OnCondor, Trigger, TriggerOnCondor), 0x50 bytes each from +0x28, with
 * the same values from the constructor (0x6905bb to 0x69074c) */
struct PointingCameraBase { /* derived name */

    PointingCameraBase()
        : rodLength(0.9f), baseFov(70.0f), SpringRodPos(1.0f, 0.0f, 0.15f, 0.1f, 0.5f),
          SpringRodLength(3.0f, 0.0f, 5.0f, 0.75f, 0.5f),
          SpringCamDir(3, 10.0f, 0.0f, 0.0f, 0.0f, 0.0f)
    {
    }

    float rodLength;                /* +0x0 */
    float baseFov;                  /* +0x4 */
    PointingSpring SpringRodPos;    /* +0x8 */
    PointingSpring SpringRodLength; /* +0x20 */
    PointingSpring SpringCamDir;    /* +0x38 */
};

/* the registered "PulseView_*" fields, +0x1e0 to +0x2e0 (+0x238 to +0x23f
 * are not registered and never stored by the constructor) */
struct PointingCameraPulseView { /* derived name */

    PointingCameraPulseView()
        : flags(0), interpIn(1.0f), interpOut(1.0f), keyInputRatio(0.4f), rodLength(5.0f, 10.0f),
          rodPitchLimit(-90.0f, 90.0f), ratio(0.0f, 0.6f), range(5.0f, 10.0f),
          gazeRatio(0.0f, 0.5f), targetRatio(0.7f), gazeLimitAngle(0.0f, 0.0f), invisibleTime(3.0f),
          invisibleDist(0.5f), lengthWaitTime(0.0f), lengthWaitDist(3.0f), extraShortenLen(0.5f),
          triggerOfs(0.0f, 0.0f, 0.0f, 1.0f), springRodPos(1.0f, 0.0f, 1.0f, 0.5f, 0.5f),
          springRodLength(1.0f, 0.0f, 20.0f, 0.75f, 0.75f),
          springCamDir(3, 10.0f, 0.0f, 0.0f, 0.5f, 0.5f),
          springPosRatio(1.0f, 0.0f, 1.0f, 0.5f, 0.5f),
          springTargetPos(1.0f, 0.0f, 20.0f, 0.5f, 0.5f),
          springGazePos(5.0f, 0.0f, 20.0f, 0.0f, 0.75f)
    {
    }

    u32 flags;             /* +0x0 (+0x1e0) */
    float interpIn;        /* +0x4 (+0x1e4) */
    float interpOut;       /* +0x8 (+0x1e8) */
    float keyInputRatio;   /* +0xc (+0x1ec) */
    Float2 rodLength;      /* +0x10 (+0x1f0) */
    Float2 rodPitchLimit;  /* +0x18 (+0x1f8) */
    Float2 ratio;          /* +0x20 (+0x200) */
    Float2 range;          /* +0x28 (+0x208) */
    Float2 gazeRatio;      /* +0x30 (+0x210) */
    float targetRatio;     /* +0x38 (+0x218) */
    Float2 gazeLimitAngle; /* +0x3c (+0x21c) */
    float invisibleTime;   /* +0x44 (+0x224) */
    float invisibleDist;   /* +0x48 (+0x228) */
    float lengthWaitTime;  /* +0x4c (+0x22c) */
    float lengthWaitDist;  /* +0x50 (+0x230) */
    float extraShortenLen; /* +0x54 (+0x234) */
    u8 unknown58[0x8];
    Float4 triggerOfs;              /* +0x60 (+0x240): stored unaligned (0x6907ef) */
    PointingSpring springRodPos;    /* +0x70 (+0x250) */
    PointingSpring springRodLength; /* +0x88 (+0x268) */
    PointingSpring springCamDir;    /* +0xa0 (+0x280) */
    PointingSpring springPosRatio;  /* +0xb8 (+0x298) */
    PointingSpring springTargetPos; /* +0xd0 (+0x2b0) */
    PointingSpring springGazePos;   /* +0xe8 (+0x2c8) */
};

/* derived names: the class whose vtable is at 0x16cb5b8
 * (config/vtables.derived.base.txt, stored by FUN_00690560): its slots 2 to
 * 4 are the base's. 0x2e0 bytes (`mov edi, 0x2e0` before operator new in its
 * creator FUN_00685d90); registered as PointingCameraParam (0x6903b3 in
 * FUN_00685ef0), the field names below the registration's. */
class Object016cb5b8 : public Object016b9108 /* derived name */
{
  public:
    /* 0x690560, its row named after it (D15): every registered field's
     * default */
    Object016cb5b8(const Name &name);

    virtual ~Object016cb5b8() {}

  private:
    float Common_collRadius;                  /* +0x24 */
    PointingCameraBase Base_Pointing;         /* +0x28 */
    PointingCameraBase Base_PointingOnCondor; /* +0x78 */
    PointingCameraBase Base_Trigger;          /* +0xc8 */
    PointingCameraBase Base_TriggerOnCondor;  /* +0x118 */
    float Zoom_fovOfs;                        /* +0x168 */
    float Zoom_waitTimer;                     /* +0x16c */
    float Zoom_inTimer;                       /* +0x170 */
    float Zoom_stayTimer;                     /* +0x174 */
    float Zoom_outTimer;                      /* +0x178 */
    float GazeTrico_readyTime;                /* +0x17c */
    float GazeTrico_interpIn;                 /* +0x180 */
    float GazeTrico_time;                     /* +0x184 */
    float GazeTrico_interpOut;                /* +0x188 */
    float GazeTrico_yawOfsDeg;                /* +0x18c */
    float GazeTrico_addRodLength;             /* +0x190 */
    u32 ChasePulse_flags;                     /* +0x194 */
    float ChasePulse_gazeInterpVel;           /* +0x198 */
    float ChasePulse_gazeOfsDist;             /* +0x19c */
    float ChasePulse_gazeOfsYawDeg;           /* +0x1a0 */
    float ChasePulse_gazeRodLength;           /* +0x1a4 */
    float ChasePulse_gazeRodPitchDeg;         /* +0x1a8 */
    float ChasePulse_chaseDelay;              /* +0x1ac */
    float ChasePulse_chaseTime;               /* +0x1b0 */
    float ChasePulse_chaseRodInterp;          /* +0x1b4 */
    float ChasePulse_gazeTime;                /* +0x1b8 */
    float ChasePulse_backTime;                /* +0x1bc */
    float EyeContact_interpIn;                /* +0x1c0 */
    float EyeContact_interpOut;               /* +0x1c4 */
    float EyeContact_yawRangeDeg;             /* +0x1c8 */
    float EyeContact_addRodLength;            /* +0x1cc */
    float EyeContact_pitchMax;                /* +0x1d0 */
    u8 unknown1d4[0xc];                       /* not registered, not stored */
    PointingCameraPulseView PulseView;        /* +0x1e0 */
};

static_assert(sizeof(Object016cb5b8) == 0x2e0, "Object016cb5b8: 0x2e0 bytes (FUN_00685d90)");

#endif
