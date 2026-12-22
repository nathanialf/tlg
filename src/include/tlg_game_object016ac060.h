/* src/include/tlg_game_object016ac060.h: the class whose vtable is at 0x16ac060
 * (game region; docs/TARGETS.md), the registered "GameCameraParam". */
#ifndef TLG_GAME_OBJECT016AC060_H
#define TLG_GAME_OBJECT016AC060_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_axes_data.h"
#include "tlg_game_float2.h"
#include "tlg_game_name.h"
#include "tlg_game_pointing_spring.h"
#include "tlg_math.h"

/* The executable registers the type "GameCameraParam" (FUN_00657410 at
 * 0x66db17: the global D_5811608, 0x500 bytes) with its fields in nineteen
 * groups by the prefix of their names ("Base_", "Rod_", ... "Wipe_"); the
 * game camera keeps a pointer to each group of its current parameters
 * (FUN_00638080: `lea rcx, [rax+0x24]` to `add rax, 0x4b0`, stored at
 * +0x20d8 to +0x2168). A group is a struct here; the field names are the
 * registration's less the prefix (facts), the groups' type names derived.
 * A field registered with kind 5 is two floats, kind 7 a vector, kind 10 a
 * name. Each "_Str", "_Range" and "_Fric" is one spring, its kind before them.
 * Each group's constructor gives the defaults (FUN_0066dcc0, in line). */

/* the registered fields "Base_*" of GameCameraParam, +0x24 to +0xb0 */
struct GameCameraParamBase { /* derived name */

    GameCameraParamBase()
        : flags(0), fovDeg(70.0f), validTime(0.0f), activateTime(0.0f), fadeTime(0.3f),
          charaNearClip(0.25f), paramInterpIn(5.0f), paramInterpOut(0.0f),
          springBasePos(5.0f, 0.1f, 1.0f, 0.0f, 0.2f),
          springBasePosXZ(5.0f, 0.1f, 1.0f, 0.0f, 0.2f),
          springBasePosY(5.0f, 0.1f, 1.0f, 0.0f, 0.2f), springFov(1.0f, 0.0f, 90.0f, 0.5f, 0.5f)
    {
    }

    u32 flags;                      /* +0x0 (+0x24): "Base_Flags" */
    float fovDeg;                   /* +0x4 (+0x28): "Base_FovDeg" */
    float validTime;                /* +0x8 (+0x2c): "Base_ValidTime" */
    float activateTime;             /* +0xc (+0x30): "Base_ActivateTime" */
    float fadeTime;                 /* +0x10 (+0x34): "Base_FadeTime" */
    float charaNearClip;            /* +0x14 (+0x38): "Base_CharaNearClip" */
    float paramInterpIn;            /* +0x18 (+0x3c): "Base_ParamInterpIn" */
    float paramInterpOut;           /* +0x1c (+0x40): "Base_ParamInterpOut" */
    PointingSpring springBasePos;   /* +0x20 (+0x44): "Base_SpringBasePos_*" */
    PointingSpring springBasePosXZ; /* +0x38 (+0x5c): "Base_SpringBasePosXZ_*" */
    PointingSpring springBasePosY;  /* +0x50 (+0x74): "Base_SpringBasePosY_*" */
    PointingSpring springFov;       /* +0x68 (+0x8c): "Base_SpringFov_*" */
    u8 unknown80[0xc];
};

static_assert(sizeof(GameCameraParamBase) == 0x8c, "GameCameraParamBase size");

/* the registered fields "Rod_*" of GameCameraParam, +0xb0 to +0x1e0 */
struct GameCameraParamRod { /* derived name */

    GameCameraParamRod()
        : flags(32), lengthBase(2.0f), lengthMin(0.1f), lengthExtend(0.0f),
          lengthExtendPitchLimitDeg(45.0f), lengthRestoreTime(0.0f), lengthCrossExtend(0.0f),
          lengthCrossExtendRangeDeg(0.0f), lengthByPitch(0.0f), lengthExtValidFlags(0),
          pitchBaseDeg(15.0f), pitchMinDeg(-60.0f), pitchMaxDeg(80.0f), pitchHardness(1.0f),
          shortenPitchBaseDeg(0.0f), yawBasisType(0), yawBaseDeg(180.0f), yawRangeDeg(360.0f),
          yawAddGazeDeg(0.0f), yawHardness(0.0f), inertiaInterp(0.3f), rootOffset(FLOAT4_IDENTITY),
          rootOffsetBasisType(0), rootOffsetApplyType(0), rootOffsetInterp(1.0f),
          rootOfsByPitch(FLOAT4_IDENTITY), rootOfsByPitchBorderDeg(0.0f), fovByPitchDeg(70.0f),
          fovByPitchBorderDeg(0.0f), springPosXZ(5.0f, 0.0f, 3.0f, 0.8f, 0.75f),
          springPosY(1.0f, 0.1f, 1.0f, 0.5f, 0.75f), springLength(4.0f, 0.0f, 20.0f, 0.9f, 0.5f),
          springShorten(4.0f, 0.0f, 20.0f, 0.9f, 0.5f),
          springPitch(3, 1.0f, 60.0f, 180.0f, 0.5f, 0.5f),
          springYaw(3, 5.0f, 0.0f, 180.0f, 0.5f, 0.5f)
    {
    }

    u32 flags;                       /* +0x0 (+0xb0): "Rod_Flags" */
    float lengthBase;                /* +0x4 (+0xb4): "Rod_LengthBase" */
    float lengthMin;                 /* +0x8 (+0xb8): "Rod_LengthMin" */
    float lengthExtend;              /* +0xc (+0xbc): "Rod_LengthExtend" */
    float lengthExtendPitchLimitDeg; /* +0x10 (+0xc0): "Rod_LengthExtendPitchLimitDeg" */
    float lengthRestoreTime;         /* +0x14 (+0xc4): "Rod_LengthRestoreTime" */
    float lengthCrossExtend;         /* +0x18 (+0xc8): "Rod_LengthCrossExtend" */
    float lengthCrossExtendRangeDeg; /* +0x1c (+0xcc): "Rod_LengthCrossExtendRangeDeg" */
    float lengthByPitch;             /* +0x20 (+0xd0): "Rod_LengthByPitch" */
    u32 lengthExtValidFlags;         /* +0x24 (+0xd4): "Rod_LengthExtValidFlags" */
    float pitchBaseDeg;              /* +0x28 (+0xd8): "Rod_PitchBaseDeg" */
    float pitchMinDeg;               /* +0x2c (+0xdc): "Rod_PitchMinDeg" */
    float pitchMaxDeg;               /* +0x30 (+0xe0): "Rod_PitchMaxDeg" */
    float pitchHardness;             /* +0x34 (+0xe4): "Rod_PitchHardness" */
    float shortenPitchBaseDeg;       /* +0x38 (+0xe8): "Rod_ShortenPitchBaseDeg" */
    int yawBasisType;                /* +0x3c (+0xec): "Rod_YawBasisType" */
    float yawBaseDeg;                /* +0x40 (+0xf0): "Rod_YawBaseDeg" */
    float yawRangeDeg;               /* +0x44 (+0xf4): "Rod_YawRangeDeg" */
    float yawAddGazeDeg;             /* +0x48 (+0xf8): "Rod_YawAddGazeDeg" */
    float yawHardness;               /* +0x4c (+0xfc): "Rod_YawHardness" */
    Name yawTarget;                  /* +0x50 (+0x100): "Rod_YawTarget" */
    float inertiaInterp;             /* +0x54 (+0x104): "Rod_InertiaInterp" */
    u8 unknown60[0x8];
    Float4 rootOffset;       /* +0x60 (+0x110): "Rod_RootOffset" */
    int rootOffsetBasisType; /* +0x70 (+0x120): "Rod_RootOffsetBasisType" */
    int rootOffsetApplyType; /* +0x74 (+0x124): "Rod_RootOffsetApplyType" */
    float rootOffsetInterp;  /* +0x78 (+0x128): "Rod_RootOffsetInterp" */
    u8 unknown80[0x4];
    Float4 rootOfsByPitch;         /* +0x80 (+0x130): "Rod_RootOfsByPitch" */
    float rootOfsByPitchBorderDeg; /* +0x90 (+0x140): "Rod_RootOfsByPitchBorderDeg" */
    float fovByPitchDeg;           /* +0x94 (+0x144): "Rod_FovByPitchDeg" */
    float fovByPitchBorderDeg;     /* +0x98 (+0x148): "Rod_FovByPitchBorderDeg" */
    PointingSpring springPosXZ;    /* +0x9c (+0x14c): "Rod_SpringPosXZ_*" */
    PointingSpring springPosY;     /* +0xb4 (+0x164): "Rod_SpringPosY_*" */
    PointingSpring springLength;   /* +0xcc (+0x17c): "Rod_SpringLength_*" */
    PointingSpring springShorten;  /* +0xe4 (+0x194): "Rod_SpringShorten_*" */
    PointingSpring springPitch;    /* +0xfc (+0x1ac): "Rod_SpringPitch_*" */
    PointingSpring springYaw;      /* +0x114 (+0x1c4): "Rod_SpringYaw_*" */
    u8 unknown12c[0x4];
};

static_assert(sizeof(GameCameraParamRod) == 0x130, "GameCameraParamRod size");

/* the registered fields "Tight_*" of GameCameraParam, +0x1e0 to +0x210 */
struct GameCameraParamTight { /* derived name */

    GameCameraParamTight()
        : flags(15), pitchDeg(30.0f, 75.0f), length(1.0f, 0.5f), rotVelDeg(20.0f, 60.0f),
          moveDirDeg(45.0f, 0.0f), interp(1.0f)
    {
    }

    u32 flags;         /* +0x0 (+0x1e0): "Tight_Flags" */
    Float2 pitchDeg;   /* +0x4 (+0x1e4): "Tight_PitchDeg" */
    Float2 length;     /* +0xc (+0x1ec): "Tight_Length" */
    Float2 rotVelDeg;  /* +0x14 (+0x1f4): "Tight_RotVelDeg" */
    Float2 moveDirDeg; /* +0x1c (+0x1fc): "Tight_MoveDirDeg" */
    float interp;      /* +0x24 (+0x204): "Tight_Interp" */
    u8 unknown28[0x8];
};

static_assert(sizeof(GameCameraParamTight) == 0x30, "GameCameraParamTight size");

/* the registered fields "Gaze_*" of GameCameraParam, +0x210 to +0x280 */
struct GameCameraParamGaze { /* derived name */

    GameCameraParamGaze()
        : flags(0), targetType(2), pitchOfsLimitDeg(90.0f), offset(FLOAT4_IDENTITY),
          offsetBasisType(0), offsetApplyType(0), springGazePos(10.0f, 0.0f, 5.0f, 0.5f, 0.5f),
          springLookPitch(3, 5.0f, 0.0f, 180.0f, 0.0f, 0.0f),
          springLookYaw(3, 5.0f, 0.0f, 180.0f, 0.0f, 0.0f)
    {
    }

    u32 flags;                      /* +0x0 (+0x210): "Gaze_Flags" */
    int targetType;                 /* +0x4 (+0x214): "Gaze_TargetType" */
    Name targetName;                /* +0x8 (+0x218): "Gaze_TargetName" */
    float pitchOfsLimitDeg;         /* +0xc (+0x21c): "Gaze_PitchOfsLimitDeg" */
    Float4 offset;                  /* +0x10 (+0x220): "Gaze_Offset" */
    int offsetBasisType;            /* +0x20 (+0x230): "Gaze_OffsetBasisType" */
    int offsetApplyType;            /* +0x24 (+0x234): "Gaze_OffsetApplyType" */
    PointingSpring springGazePos;   /* +0x28 (+0x238): "Gaze_SpringGazePos_*" */
    PointingSpring springLookPitch; /* +0x40 (+0x250): "Gaze_SpringLookPitch_*" */
    PointingSpring springLookYaw;   /* +0x58 (+0x268): "Gaze_SpringLookYaw_*" */
};

static_assert(sizeof(GameCameraParamGaze) == 0x70, "GameCameraParamGaze size");

/* the registered fields "Key_*" of GameCameraParam, +0x280 to +0x2a0 */
struct GameCameraParamKey { /* derived name */

    GameCameraParamKey()
        : flags(0), angleVelocityDeg(120.0f), angleFadeRangeDeg(30.0f), pitchRatio(0.6f),
          cancelWaitTime(2.0f), cancelRestoreTime(5.0f), inputDeniedTime(0.0f)
    {
    }

    u32 flags;               /* +0x0 (+0x280): "Key_Flags" */
    float angleVelocityDeg;  /* +0x4 (+0x284): "Key_AngleVelocityDeg" */
    float angleFadeRangeDeg; /* +0x8 (+0x288): "Key_AngleFadeRangeDeg" */
    float pitchRatio;        /* +0xc (+0x28c): "Key_PitchRatio" */
    float cancelWaitTime;    /* +0x10 (+0x290): "Key_CancelWaitTime" */
    float cancelRestoreTime; /* +0x14 (+0x294): "Key_CancelRestoreTime" */
    float inputDeniedTime;   /* +0x18 (+0x298): "Key_InputDeniedTime" */
    u8 unknown1c[0x4];
};

static_assert(sizeof(GameCameraParamKey) == 0x20, "GameCameraParamKey size");

/* the registered fields "Target_*" of GameCameraParam, +0x2a0 to +0x2d0 */
struct GameCameraParamTarget { /* derived name */

    GameCameraParamTarget()
        : targetType(0), offset(0.0f, 0.7f, 0.0f, 1.0f), headOfsY(0.3f), quatInterp(1.0f),
          moveQuatInterp(0.05f), switchInterp(1.0f)
    {
    }

    Name targetName; /* +0x0 (+0x2a0): "Target_TargetName" */
    int targetType;  /* +0x4 (+0x2a4): "Target_TargetType" */
    Name jointName;  /* +0x8 (+0x2a8): "Target_JointName" */
    u8 unknown10[0x4];
    Float4 offset;        /* +0x10 (+0x2b0): "Target_Offset" */
    float headOfsY;       /* +0x20 (+0x2c0): "Target_HeadOfsY" */
    float quatInterp;     /* +0x24 (+0x2c4): "Target_QuatInterp" */
    float moveQuatInterp; /* +0x28 (+0x2c8): "Target_MoveQuatInterp" */
    float switchInterp;   /* +0x2c (+0x2cc): "Target_SwitchInterp" */
};

static_assert(sizeof(GameCameraParamTarget) == 0x30, "GameCameraParamTarget size");

/* the registered fields "MoveVec_*" of GameCameraParam, +0x2d0 to +0x2f0 */
struct GameCameraParamMoveVec { /* derived name */

    GameCameraParamMoveVec()
        : flags(0), baseInterp(0.0f), gazeScaleXZ(0.0f), gazeScaleY(0.0f), gazeMaxDistXZ(0.0f),
          gazeMaxDistY(0.0f), gazeMinDistXZ(0.0f), gazeMinDistY(0.0f)
    {
    }

    u32 flags;           /* +0x0 (+0x2d0): "MoveVec_Flags" */
    float baseInterp;    /* +0x4 (+0x2d4): "MoveVec_BaseInterp" */
    float gazeScaleXZ;   /* +0x8 (+0x2d8): "MoveVec_GazeScaleXZ" */
    float gazeScaleY;    /* +0xc (+0x2dc): "MoveVec_GazeScaleY" */
    float gazeMaxDistXZ; /* +0x10 (+0x2e0): "MoveVec_GazeMaxDistXZ" */
    float gazeMaxDistY;  /* +0x14 (+0x2e4): "MoveVec_GazeMaxDistY" */
    float gazeMinDistXZ; /* +0x18 (+0x2e8): "MoveVec_GazeMinDistXZ" */
    float gazeMinDistY;  /* +0x1c (+0x2ec): "MoveVec_GazeMinDistY" */
};

static_assert(sizeof(GameCameraParamMoveVec) == 0x20, "GameCameraParamMoveVec size");

/* the registered fields "AutoAvoid_*" of GameCameraParam, +0x2f0 to +0x31c */
struct GameCameraParamAutoAvoid { /* derived name */

    GameCameraParamAutoAvoid()
        : flags(0), terrain_WaitTime(0.0f), terrain_PitchVelDeg(0.0f), terrain_YawVelDeg(0.0f),
          terrain_AccInterp(1.0f), terrain_OutRatio(0.0f), condor_WaitTime(0.0f),
          condor_PitchVelDeg(0.0f), condor_YawVelDeg(0.0f), condor_AccInterp(1.0f),
          condor_OutRatio(0.0f)
    {
    }

    u32 flags;                 /* +0x0 (+0x2f0): "AutoAvoid_Flags" */
    float terrain_WaitTime;    /* +0x4 (+0x2f4): "AutoAvoid_Terrain_WaitTime" */
    float terrain_PitchVelDeg; /* +0x8 (+0x2f8): "AutoAvoid_Terrain_PitchVelDeg" */
    float terrain_YawVelDeg;   /* +0xc (+0x2fc): "AutoAvoid_Terrain_YawVelDeg" */
    float terrain_AccInterp;   /* +0x10 (+0x300): "AutoAvoid_Terrain_AccInterp" */
    float terrain_OutRatio;    /* +0x14 (+0x304): "AutoAvoid_Terrain_OutRatio" */
    float condor_WaitTime;     /* +0x18 (+0x308): "AutoAvoid_Condor_WaitTime" */
    float condor_PitchVelDeg;  /* +0x1c (+0x30c): "AutoAvoid_Condor_PitchVelDeg" */
    float condor_YawVelDeg;    /* +0x20 (+0x310): "AutoAvoid_Condor_YawVelDeg" */
    float condor_AccInterp;    /* +0x24 (+0x314): "AutoAvoid_Condor_AccInterp" */
    float condor_OutRatio;     /* +0x28 (+0x318): "AutoAvoid_Condor_OutRatio" */
};

static_assert(sizeof(GameCameraParamAutoAvoid) == 0x2c, "GameCameraParamAutoAvoid size");

/* the registered fields "ObjAvoid_*" of GameCameraParam, +0x31c to +0x354 */
struct GameCameraParamObjAvoid { /* derived name */

    GameCameraParamObjAvoid()
        : flags(3), radius(3.0f), springCenterPos(1.0f, 0.0f, 10.0f, 0.5f, 0.5f),
          springRodYaw(3, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f)
    {
    }

    u32 flags;                      /* +0x0 (+0x31c): "ObjAvoid_Flags" */
    float radius;                   /* +0x4 (+0x320): "ObjAvoid_Radius" */
    PointingSpring springCenterPos; /* +0x8 (+0x324): "ObjAvoid_SpringCenterPos_*" */
    PointingSpring springRodYaw;    /* +0x20 (+0x33c): "ObjAvoid_SpringRodYaw_*" */
};

static_assert(sizeof(GameCameraParamObjAvoid) == 0x38, "GameCameraParamObjAvoid size");

/* the registered fields "PreAvoid_*" of GameCameraParam, +0x354 to +0x394 */
struct GameCameraParamPreAvoid { /* derived name */

    GameCameraParamPreAvoid()
        : flags(0), dist(3.0f), space(0.5f), addPitch(-20.0f),
          springPitch(3, 3.0f, 0.0f, 180.0f, 0.8f, 0.75f),
          springYaw(3, 3.0f, 0.0f, 180.0f, 0.8f, 0.75f)
    {
    }

    u32 flags;                  /* +0x0 (+0x354): "PreAvoid_Flags" */
    float dist;                 /* +0x4 (+0x358): "PreAvoid_Dist" */
    float space;                /* +0x8 (+0x35c): "PreAvoid_Space" */
    float addPitch;             /* +0xc (+0x360): "PreAvoid_AddPitch" */
    PointingSpring springPitch; /* +0x10 (+0x364): "PreAvoid_SpringPitch_*" */
    PointingSpring springYaw;   /* +0x28 (+0x37c): "PreAvoid_SpringYaw_*" */
};

static_assert(sizeof(GameCameraParamPreAvoid) == 0x40, "GameCameraParamPreAvoid size");

/* the registered fields "NarrowAvoid_*" of GameCameraParam, +0x394 to +0x3b0 */
struct GameCameraParamNarrowAvoid { /* derived name */

    GameCameraParamNarrowAvoid()
        : flags(0), startRodLen(0.5f), endRodLen(1.5f), waitTime(3.0f), pitchVelDeg(-2.5f),
          yawVelDeg(10.0f), accInterp(1.0f)
    {
    }

    u32 flags;         /* +0x0 (+0x394): "NarrowAvoid_Flags" */
    float startRodLen; /* +0x4 (+0x398): "NarrowAvoid_StartRodLen" */
    float endRodLen;   /* +0x8 (+0x39c): "NarrowAvoid_EndRodLen" */
    float waitTime;    /* +0xc (+0x3a0): "NarrowAvoid_WaitTime" */
    float pitchVelDeg; /* +0x10 (+0x3a4): "NarrowAvoid_PitchVelDeg" */
    float yawVelDeg;   /* +0x14 (+0x3a8): "NarrowAvoid_YawVelDeg" */
    float accInterp;   /* +0x18 (+0x3ac): "NarrowAvoid_AccInterp" */
};

static_assert(sizeof(GameCameraParamNarrowAvoid) == 0x1c, "GameCameraParamNarrowAvoid size");

/* the registered fields "PreShorten_*" of GameCameraParam, +0x3b0 to +0x3e0 */
struct GameCameraParamPreShorten { /* derived name */

    GameCameraParamPreShorten()
        : flags(1), time(0.4f), velMinDeg(30.0f), addDist(0.25f), dampingRatio(0.1f), div(8),
          springRodLength(5.0f, 0.0f, 5.0f, 0.25f, 0.5f)
    {
    }

    u32 flags;                      /* +0x0 (+0x3b0): "PreShorten_Flags" */
    float time;                     /* +0x4 (+0x3b4): "PreShorten_Time" */
    float velMinDeg;                /* +0x8 (+0x3b8): "PreShorten_VelMinDeg" */
    float addDist;                  /* +0xc (+0x3bc): "PreShorten_AddDist" */
    float dampingRatio;             /* +0x10 (+0x3c0): "PreShorten_DampingRatio" */
    u32 div;                        /* +0x14 (+0x3c4): "PreShorten_Div" */
    PointingSpring springRodLength; /* +0x18 (+0x3c8): "PreShorten_SpringRodLength_*" */
};

static_assert(sizeof(GameCameraParamPreShorten) == 0x30, "GameCameraParamPreShorten size");

/* the registered fields "CamBackAway_*" of GameCameraParam, +0x3e0 to +0x3f0 */
struct GameCameraParamCamBackAway { /* derived name */

    GameCameraParamCamBackAway() : dist(0.0f), validMin(4.0f), restoreMax(1.0f), restoreTime(1.0f)
    {
    }

    float dist;        /* +0x0 (+0x3e0): "CamBackAway_Dist" */
    float validMin;    /* +0x4 (+0x3e4): "CamBackAway_ValidMin" */
    float restoreMax;  /* +0x8 (+0x3e8): "CamBackAway_RestoreMax" */
    float restoreTime; /* +0xc (+0x3ec): "CamBackAway_RestoreTime" */
};

static_assert(sizeof(GameCameraParamCamBackAway) == 0x10, "GameCameraParamCamBackAway size");

/* the registered fields "CamSurface_*" of GameCameraParam, +0x3f0 to +0x418 */
struct GameCameraParamCamSurface { /* derived name */

    /* the flags are not set: no store of +0x3f0 in FUN_0066dcc0 */
    GameCameraParamCamSurface()
        : size(0.4f), restoreInterp(0.1f), feedbackInterp(-1.0f),
          springCenterPos(2.0f, 0.0f, 0.1f, 0.4f, 0.6f)
    {
    }

    u32 flags;                      /* +0x0 (+0x3f0): "CamSurface_Flags" */
    float size;                     /* +0x4 (+0x3f4): "CamSurface_Size" */
    float restoreInterp;            /* +0x8 (+0x3f8): "CamSurface_RestoreInterp" */
    float feedbackInterp;           /* +0xc (+0x3fc): "CamSurface_FeedbackInterp" */
    PointingSpring springCenterPos; /* +0x10 (+0x400): "CamSurface_SpringCenterPos_*" */
};

static_assert(sizeof(GameCameraParamCamSurface) == 0x28, "GameCameraParamCamSurface size");

/* the registered fields "Notice_*" of GameCameraParam, +0x418 to +0x424 */
struct GameCameraParamNotice { /* derived name */

    GameCameraParamNotice() : flags(1), brakeRatio(0.0f), paramName("Game_Default", false) {}

    u32 flags;        /* +0x0 (+0x418): "Notice_Flags" */
    float brakeRatio; /* +0x4 (+0x41c): "Notice_BrakeRatio" */
    Name paramName;   /* +0x8 (+0x420): "Notice_ParamName" */
};

static_assert(sizeof(GameCameraParamNotice) == 0xc, "GameCameraParamNotice size");

/* the registered fields "ObjSensor_*" of GameCameraParam, +0x424 to +0x430 */
struct GameCameraParamObjSensor { /* derived name */

    GameCameraParamObjSensor() : flags(0) {}

    u32 flags; /* +0x0 (+0x424): "ObjSensor_Flags" */
    u8 unknown4[0x8];
};

static_assert(sizeof(GameCameraParamObjSensor) == 0xc, "GameCameraParamObjSensor size");

/* the registered fields "NearCondor_*" of GameCameraParam, +0x430 to +0x470 */
struct GameCameraParamNearCondor { /* derived name */

    GameCameraParamNearCondor()
        : flags(0), rodPosOfs(FLOAT4_IDENTITY), minDist(5.0f), maxDist(10.0f), gazeRatio(0.2f),
          addRodDist(1.0f), pitchDeg(0.0f), addRangePitchDeg(0.0f), addRangeYawDeg(0.0f)
    {
    }

    u32 flags; /* +0x0 (+0x430): "NearCondor_Flags" */
    u8 unknown10[0xc];
    Float4 rodPosOfs;       /* +0x10 (+0x440): "NearCondor_RodPosOfs" */
    float minDist;          /* +0x20 (+0x450): "NearCondor_MinDist" */
    float maxDist;          /* +0x24 (+0x454): "NearCondor_MaxDist" */
    float gazeRatio;        /* +0x28 (+0x458): "NearCondor_GazeRatio" */
    float addRodDist;       /* +0x2c (+0x45c): "NearCondor_AddRodDist" */
    float pitchDeg;         /* +0x30 (+0x460): "NearCondor_PitchDeg" */
    float addRangePitchDeg; /* +0x34 (+0x464): "NearCondor_AddRangePitchDeg" */
    float addRangeYawDeg;   /* +0x38 (+0x468): "NearCondor_AddRangeYawDeg" */
    u8 unknown3c[0x4];
};

static_assert(sizeof(GameCameraParamNearCondor) == 0x40, "GameCameraParamNearCondor size");

/* the registered fields "NearSoldier_*" of GameCameraParam, +0x470 to +0x4b0 */
struct GameCameraParamNearSoldier { /* derived name */

    GameCameraParamNearSoldier()
        : flags(0), rodPosOfs(FLOAT4_IDENTITY), minDist(5.0f), maxDist(10.0f), gazeRatio(0.2f),
          addRodDist(1.0f), pitchDeg(0.0f), addRangePitchDeg(0.0f), addRangeYawDeg(0.0f)
    {
    }

    u32 flags; /* +0x0 (+0x470): "NearSoldier_Flags" */
    u8 unknown10[0xc];
    Float4 rodPosOfs;       /* +0x10 (+0x480): "NearSoldier_RodPosOfs" */
    float minDist;          /* +0x20 (+0x490): "NearSoldier_MinDist" */
    float maxDist;          /* +0x24 (+0x494): "NearSoldier_MaxDist" */
    float gazeRatio;        /* +0x28 (+0x498): "NearSoldier_GazeRatio" */
    float addRodDist;       /* +0x2c (+0x49c): "NearSoldier_AddRodDist" */
    float pitchDeg;         /* +0x30 (+0x4a0): "NearSoldier_PitchDeg" */
    float addRangePitchDeg; /* +0x34 (+0x4a4): "NearSoldier_AddRangePitchDeg" */
    float addRangeYawDeg;   /* +0x38 (+0x4a8): "NearSoldier_AddRangeYawDeg" */
    u8 unknown3c[0x4];
};

static_assert(sizeof(GameCameraParamNearSoldier) == 0x40, "GameCameraParamNearSoldier size");

/* the registered fields "Wipe_*" of GameCameraParam, +0x4b0 to +0x500 */
struct GameCameraParamWipe { /* derived name */

    GameCameraParamWipe()
        : flags(0), condition(2), cond_TargetDistance(3.0f, 15.0f),
          cond_CamMoveDistance(2.0f, 10.0f), cond_CamMoveAngle(0.0f, 0.0f), cond_HitDistance(1.0f),
          cond_AfterDistance(1.0f), cond_SpaceRadius(0.0f), chk_PredictTime(1.0f),
          chk_WaitTime(0.2f), chk_DivideNum(12), eff_GradationWidth(0.25f), eff_EffectTime(0.2f),
          eff_BlackOutTime(0.1f), eff_OutVelRatio(0.8f)
    {
    }

    u32 flags;                   /* +0x0 (+0x4b0): "Wipe_Flags" */
    u32 condition;               /* +0x4 (+0x4b4): "Wipe_Condition" */
    Float2 cond_TargetDistance;  /* +0x8 (+0x4b8): "Wipe_Cond_TargetDistance" */
    Float2 cond_CamMoveDistance; /* +0x10 (+0x4c0): "Wipe_Cond_CamMoveDistance" */
    Float2 cond_CamMoveAngle;    /* +0x18 (+0x4c8): "Wipe_Cond_CamMoveAngle" */
    float cond_HitDistance;      /* +0x20 (+0x4d0): "Wipe_Cond_HitDistance" */
    float cond_AfterDistance;    /* +0x24 (+0x4d4): "Wipe_Cond_AfterDistance" */
    float cond_SpaceRadius;      /* +0x28 (+0x4d8): "Wipe_Cond_SpaceRadius" */
    float chk_PredictTime;       /* +0x2c (+0x4dc): "Wipe_Chk_PredictTime" */
    float chk_WaitTime;          /* +0x30 (+0x4e0): "Wipe_Chk_WaitTime" */
    u32 chk_DivideNum;           /* +0x34 (+0x4e4): "Wipe_Chk_DivideNum" */
    float eff_GradationWidth;    /* +0x38 (+0x4e8): "Wipe_Eff_GradationWidth" */
    float eff_EffectTime;        /* +0x3c (+0x4ec): "Wipe_Eff_EffectTime" */
    float eff_BlackOutTime;      /* +0x40 (+0x4f0): "Wipe_Eff_BlackOutTime" */
    float eff_OutVelRatio;       /* +0x44 (+0x4f4): "Wipe_Eff_OutVelRatio" */
    u8 unknown48[0x8];
};

static_assert(sizeof(GameCameraParamWipe) == 0x50, "GameCameraParamWipe size");

/* derived names: the class whose vtable is at 0x16ac060
 * (config/vtables.derived.base.txt, stored by FUN_0066dcc0 FUN_0066e340), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its destructor FUN_0066e340
 * tears down the names at +0x420, +0x2a8, +0x2a0, +0x218 and +0x100 (the
 * groups' names, last first). */
class Object016ac060 : public Object016b9108 /* derived name */
{
  public:
    Object016ac060(const Name &name); /* 0x66dcc0, its row named after it (D15) */
    virtual ~Object016ac060();

    GameCameraParamBase base;               /* +0x24 */
    GameCameraParamRod rod;                 /* +0xb0 */
    GameCameraParamTight tight;             /* +0x1e0 */
    GameCameraParamGaze gaze;               /* +0x210 */
    GameCameraParamKey key;                 /* +0x280 */
    GameCameraParamTarget target;           /* +0x2a0 */
    GameCameraParamMoveVec moveVec;         /* +0x2d0 */
    GameCameraParamAutoAvoid autoAvoid;     /* +0x2f0 */
    GameCameraParamObjAvoid objAvoid;       /* +0x31c */
    GameCameraParamPreAvoid preAvoid;       /* +0x354 */
    GameCameraParamNarrowAvoid narrowAvoid; /* +0x394 */
    GameCameraParamPreShorten preShorten;   /* +0x3b0 */
    GameCameraParamCamBackAway camBackAway; /* +0x3e0 */
    GameCameraParamCamSurface camSurface;   /* +0x3f0 */
    GameCameraParamNotice notice;           /* +0x418 */
    GameCameraParamObjSensor objSensor;     /* +0x424 */
    GameCameraParamNearCondor nearCondor;   /* +0x430 */
    GameCameraParamNearSoldier nearSoldier; /* +0x470 */
    GameCameraParamWipe wipe;               /* +0x4b0 */
};

static_assert(sizeof(Object016ac060) == 0x500 && __builtin_offsetof(Object016ac060, rod) == 0xb0 &&
                  __builtin_offsetof(Object016ac060, nearSoldier) == 0x470 &&
                  __builtin_offsetof(Object016ac060, wipe) == 0x4b0,
              "Object016ac060: the registered GameCameraParam");

#endif
