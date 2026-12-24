/* src/include/tlg_game_touchwallparam.h: the class registered as "TouchWallParam"
 * (its type's record at 0x5822348), whose vtable is at 0x016cdee8. */
#ifndef TLG_GAME_TOUCHWALLPARAM_H
#define TLG_GAME_TOUCHWALLPARAM_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_vector00fdab40.h"
#include "tlg_math.h"

/* the class registered as "TouchWallParam" (0x3b0 bytes, its fields' names and kinds),
 * whose vtable is at 0x016cdee8 (config/vtables.derived.base.txt), derived from Object016b9108: its
 * slots 2 to 4 are the base's. The constructor is inlined in its creator
 * FUN_009a5ec0 (the constant stores after the call to 0xcb6310, each field at
 * its registered type); a "_DF" field follows each value. FUN_010532f0 reads it
 * as what its blends move toward (0x10543a5 to 0x10594c7): the fields are
 * public, the vectors read lane by lane in a loop. */
class TouchWallParam : public Object016b9108
{
  public:
    TouchWallParam(const Name &name)
        : Object016b9108(name), defaultName(), paramInterpTime(0.1f), paramInterpTime_DF(0),
          diskHeight(0.8f), diskHeight_DF(0), raycastStartHeight(0.825f), raycastStartHeight_DF(0),
          applySlopeStandOffset(0.0f), applySlopeStandOffset_DF(0),
          handOffset(0.0f, 0.0f, 0.0f, 1.0f), handOffset_DF(0),
          basePosOffset(0.0f, 0.0f, 0.0f, 1.0f), basePosOffset_DF(0),
          diskOffsetsVec(0.0f, 0.0f, 0.0f, 0.0f), diskOffsetsVec_DF(0),
          diskSlopeAnglesVec(0.0f, 0.0f, 0.0f, 0.0f), diskSlopeAnglesVec_DF(0),
          testHeightIn(0.56f, 1.14f, 0.0f, 1.0f), testHeightIn_DF(0),
          testHeightOut(0.55f, 1.15f, 0.0f, 1.0f), testHeightOut_DF(0), testBehindIn(0.05f),
          testBehindIn_DF(0), testBehindOut(0.02f), testBehindOut_DF(0),
          testBehindAngleIn(1.8e+02f), testBehindAngleIn_DF(0), testBehindAngleOut(1.6e+02f),
          testBehindAngleOut_DF(0), testDistanceFrontMinMax(0.23f, 0.3f, 0.0f, 1.0f),
          testDistanceFrontMinMax_DF(0), testDistanceSideMinMax(0.25f, 0.5f, 0.0f, 1.0f),
          testDistanceSideMinMax_DF(0), testDistanceBackMinMax(0.25f, 0.5f, 0.0f, 1.0f),
          testDistanceBackMinMax_DF(0), testMarginFrontMinMax(0.05f, 0.05f, 0.0f, 1.0f),
          testMarginFrontMinMax_DF(0), testMarginSideMinMax(0.05f, 0.05f, 0.0f, 1.0f),
          testMarginSideMinMax_DF(0), testMarginBackMinMax(0.05f, 0.05f, 0.0f, 1.0f),
          testMarginBackMinMax_DF(0), testTangentFrontMinMax(0.0f, 0.0f, 0.0f, 1.0f),
          testTangentFrontMinMax_DF(0), testTangentSideMinMax(0.0f, 0.0f, 0.0f, 1.0f),
          testTangentSideMinMax_DF(0), testTangentBackMinMax(0.0f, 0.0f, 0.0f, 1.0f),
          testTangentBackMinMax_DF(0), testAnglerVelocity(3.6e+02f), testAnglerVelocity_DF(0),
          testOpposite(0.1f), testOpposite_DF(0), maxTwistAngle(6e+01f), maxTwistAngle_DF(0),
          twistStartAngle(2e+01f), twistStartAngle_DF(0), twistEndAngle(1.5e+02f),
          twistEndAngle_DF(0), twistWeightRoot(0.3f), twistWeightRoot_DF(0), twistWeightSpine(0.5f),
          twistWeightSpine_DF(0), twistWeightSpine1(0.7f), twistWeightSpine1_DF(0),
          twistWeightSpine2(1.0f), twistWeightSpine2_DF(0), twistWeightSpine3(0.0f),
          twistWeightSpine3_DF(0), twistForceCloseToWall(0.0f), twistForceCloseToWall_DF(0),
          rollStartAngle(0.0f), rollStartAngle_DF(0), rollMidAngle(2e+01f), rollMidAngle_DF(0),
          rollEndAngle(4e+01f), rollEndAngle_DF(0), rollStartDistance(0.1f),
          rollStartDistance_DF(0), rollMidDistance(0.7f), rollMidDistance_DF(0),
          rollEndDistance(1.1f), rollEndDistance_DF(0), rollWeightPelvis(0.1f),
          rollWeightPelvis_DF(0), rollWeightRoot(0.5f), rollWeightRoot_DF(0), rollWeightSpine(0.5f),
          rollWeightSpine_DF(0), rollWeightSpine1(0.5f), rollWeightSpine1_DF(0),
          rollWeightSpine2(0.8f), rollWeightSpine2_DF(0), rollWeightSpine3(0.8f),
          rollWeightSpine3_DF(0), rollStartHeight(0.5f), rollStartHeight_DF(0), rollMidHeight(0.8f),
          rollMidHeight_DF(0), rollEndHeight(1.1f), rollEndHeight_DF(0), rollHeightRatioStart(0.5f),
          rollHeightRatioStart_DF(0), rollHeightRatioMid(1.0f), rollHeightRatioMid_DF(0),
          rollHeightRatioEnd(1.5f), rollHeightRatioEnd_DF(0), rootSlideHorizontalStartOffset(0.0f),
          rootSlideHorizontalStartOffset_DF(0), rootSlideVerticalStartOffset(0.0f),
          rootSlideVerticalStartOffset_DF(0), rootSlideHorizontalMidOffset(-0.015f),
          rootSlideHorizontalMidOffset_DF(0), rootSlideVerticalMidOffset(0.01f),
          rootSlideVerticalMidOffset_DF(0), rootSlideHorizontalEndOffset(0.1f),
          rootSlideHorizontalEndOffset_DF(0), rootSlideVerticalEndOffset(0.02f),
          rootSlideVerticalEndOffset_DF(0), rootSlideStartDistance(0.2f),
          rootSlideStartDistance_DF(0), rootSlideMidDistance(0.35f), rootSlideMidDistance_DF(0),
          rootSlideEndDistance(0.65f), rootSlideEndDistance_DF(0), rollLegStartOffset(0.0f),
          rollLegStartOffset_DF(0), rollLegMidOffset(0.3f), rollLegMidOffset_DF(0),
          rollLegEndOffset(0.5f), rollLegEndOffset_DF(0), rollLegStartDistance(0.4f),
          rollLegStartDistance_DF(0), rollLegMidDistance(0.6f), rollLegMidDistance_DF(0),
          rollLegEndDistance(0.85f), rollLegEndDistance_DF(0)
    {
    }

    virtual ~TouchWallParam();

    Name
        defaultName; /* +0x24: registered as "default", a C++ keyword; released by the destructor */
    float paramInterpTime;        /* +0x28 */
    int paramInterpTime_DF;       /* +0x2c */
    float diskHeight;             /* +0x30 */
    int diskHeight_DF;            /* +0x34 */
    float raycastStartHeight;     /* +0x38 */
    int raycastStartHeight_DF;    /* +0x3c */
    float applySlopeStandOffset;  /* +0x40 */
    int applySlopeStandOffset_DF; /* +0x44 */
    u8 unknown48[0x8];
    Vector4Loop handOffset; /* +0x50 */
    int handOffset_DF;      /* +0x60 */
    u8 unknown64[0xc];
    Vector4Loop basePosOffset; /* +0x70 */
    int basePosOffset_DF;      /* +0x80 */
    u8 unknown84[0xc];
    Vector4Loop diskOffsetsVec; /* +0x90 */
    int diskOffsetsVec_DF;      /* +0xa0 */
    u8 unknowna4[0xc];
    Vector4Loop diskSlopeAnglesVec; /* +0xb0 */
    int diskSlopeAnglesVec_DF;      /* +0xc0 */
    u8 unknownc4[0xc];
    Vector4Loop testHeightIn; /* +0xd0 */
    int testHeightIn_DF;      /* +0xe0 */
    u8 unknowne4[0xc];
    Vector4Loop testHeightOut; /* +0xf0 */
    int testHeightOut_DF;      /* +0x100 */
    float testBehindIn;        /* +0x104 */
    int testBehindIn_DF;       /* +0x108 */
    float testBehindOut;       /* +0x10c */
    int testBehindOut_DF;      /* +0x110 */
    float testBehindAngleIn;   /* +0x114 */
    int testBehindAngleIn_DF;  /* +0x118 */
    float testBehindAngleOut;  /* +0x11c */
    int testBehindAngleOut_DF; /* +0x120 */
    u8 unknown124[0xc];
    Vector4Loop testDistanceFrontMinMax; /* +0x130 */
    int testDistanceFrontMinMax_DF;      /* +0x140 */
    u8 unknown144[0xc];
    Vector4Loop testDistanceSideMinMax; /* +0x150 */
    int testDistanceSideMinMax_DF;      /* +0x160 */
    u8 unknown164[0xc];
    Vector4Loop testDistanceBackMinMax; /* +0x170 */
    int testDistanceBackMinMax_DF;      /* +0x180 */
    u8 unknown184[0xc];
    Vector4Loop testMarginFrontMinMax; /* +0x190 */
    int testMarginFrontMinMax_DF;      /* +0x1a0 */
    u8 unknown1a4[0xc];
    Vector4Loop testMarginSideMinMax; /* +0x1b0 */
    int testMarginSideMinMax_DF;      /* +0x1c0 */
    u8 unknown1c4[0xc];
    Vector4Loop testMarginBackMinMax; /* +0x1d0 */
    int testMarginBackMinMax_DF;      /* +0x1e0 */
    u8 unknown1e4[0xc];
    Vector4Loop testTangentFrontMinMax; /* +0x1f0 */
    int testTangentFrontMinMax_DF;      /* +0x200 */
    u8 unknown204[0xc];
    Vector4Loop testTangentSideMinMax; /* +0x210 */
    int testTangentSideMinMax_DF;      /* +0x220 */
    u8 unknown224[0xc];
    Vector4Loop testTangentBackMinMax;     /* +0x230 */
    int testTangentBackMinMax_DF;          /* +0x240 */
    float testAnglerVelocity;              /* +0x244 */
    int testAnglerVelocity_DF;             /* +0x248 */
    float testOpposite;                    /* +0x24c */
    int testOpposite_DF;                   /* +0x250 */
    float maxTwistAngle;                   /* +0x254 */
    int maxTwistAngle_DF;                  /* +0x258 */
    float twistStartAngle;                 /* +0x25c */
    int twistStartAngle_DF;                /* +0x260 */
    float twistEndAngle;                   /* +0x264 */
    int twistEndAngle_DF;                  /* +0x268 */
    float twistWeightRoot;                 /* +0x26c */
    int twistWeightRoot_DF;                /* +0x270 */
    float twistWeightSpine;                /* +0x274 */
    int twistWeightSpine_DF;               /* +0x278 */
    float twistWeightSpine1;               /* +0x27c */
    int twistWeightSpine1_DF;              /* +0x280 */
    float twistWeightSpine2;               /* +0x284 */
    int twistWeightSpine2_DF;              /* +0x288 */
    float twistWeightSpine3;               /* +0x28c */
    int twistWeightSpine3_DF;              /* +0x290 */
    float twistForceCloseToWall;           /* +0x294 */
    int twistForceCloseToWall_DF;          /* +0x298 */
    float rollStartAngle;                  /* +0x29c */
    int rollStartAngle_DF;                 /* +0x2a0 */
    float rollMidAngle;                    /* +0x2a4 */
    int rollMidAngle_DF;                   /* +0x2a8 */
    float rollEndAngle;                    /* +0x2ac */
    int rollEndAngle_DF;                   /* +0x2b0 */
    float rollStartDistance;               /* +0x2b4 */
    int rollStartDistance_DF;              /* +0x2b8 */
    float rollMidDistance;                 /* +0x2bc */
    int rollMidDistance_DF;                /* +0x2c0 */
    float rollEndDistance;                 /* +0x2c4 */
    int rollEndDistance_DF;                /* +0x2c8 */
    float rollWeightPelvis;                /* +0x2cc */
    int rollWeightPelvis_DF;               /* +0x2d0 */
    float rollWeightRoot;                  /* +0x2d4 */
    int rollWeightRoot_DF;                 /* +0x2d8 */
    float rollWeightSpine;                 /* +0x2dc */
    int rollWeightSpine_DF;                /* +0x2e0 */
    float rollWeightSpine1;                /* +0x2e4 */
    int rollWeightSpine1_DF;               /* +0x2e8 */
    float rollWeightSpine2;                /* +0x2ec */
    int rollWeightSpine2_DF;               /* +0x2f0 */
    float rollWeightSpine3;                /* +0x2f4 */
    int rollWeightSpine3_DF;               /* +0x2f8 */
    float rollStartHeight;                 /* +0x2fc */
    int rollStartHeight_DF;                /* +0x300 */
    float rollMidHeight;                   /* +0x304 */
    int rollMidHeight_DF;                  /* +0x308 */
    float rollEndHeight;                   /* +0x30c */
    int rollEndHeight_DF;                  /* +0x310 */
    float rollHeightRatioStart;            /* +0x314 */
    int rollHeightRatioStart_DF;           /* +0x318 */
    float rollHeightRatioMid;              /* +0x31c */
    int rollHeightRatioMid_DF;             /* +0x320 */
    float rollHeightRatioEnd;              /* +0x324 */
    int rollHeightRatioEnd_DF;             /* +0x328 */
    float rootSlideHorizontalStartOffset;  /* +0x32c */
    int rootSlideHorizontalStartOffset_DF; /* +0x330 */
    float rootSlideVerticalStartOffset;    /* +0x334 */
    int rootSlideVerticalStartOffset_DF;   /* +0x338 */
    float rootSlideHorizontalMidOffset;    /* +0x33c */
    int rootSlideHorizontalMidOffset_DF;   /* +0x340 */
    float rootSlideVerticalMidOffset;      /* +0x344 */
    int rootSlideVerticalMidOffset_DF;     /* +0x348 */
    float rootSlideHorizontalEndOffset;    /* +0x34c */
    int rootSlideHorizontalEndOffset_DF;   /* +0x350 */
    float rootSlideVerticalEndOffset;      /* +0x354 */
    int rootSlideVerticalEndOffset_DF;     /* +0x358 */
    float rootSlideStartDistance;          /* +0x35c */
    int rootSlideStartDistance_DF;         /* +0x360 */
    float rootSlideMidDistance;            /* +0x364 */
    int rootSlideMidDistance_DF;           /* +0x368 */
    float rootSlideEndDistance;            /* +0x36c */
    int rootSlideEndDistance_DF;           /* +0x370 */
    float rollLegStartOffset;              /* +0x374 */
    int rollLegStartOffset_DF;             /* +0x378 */
    float rollLegMidOffset;                /* +0x37c */
    int rollLegMidOffset_DF;               /* +0x380 */
    float rollLegEndOffset;                /* +0x384 */
    int rollLegEndOffset_DF;               /* +0x388 */
    float rollLegStartDistance;            /* +0x38c */
    int rollLegStartDistance_DF;           /* +0x390 */
    float rollLegMidDistance;              /* +0x394 */
    int rollLegMidDistance_DF;             /* +0x398 */
    float rollLegEndDistance;              /* +0x39c */
    int rollLegEndDistance_DF;             /* +0x3a0 */
    u8 unknown3a4[0xc];
};

#endif
