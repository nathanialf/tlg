/* src/include/tlg_game_object016b3c10.h: the class whose vtable is at
 * 0x16b3c10 (game region; docs/TARGETS.md). The type is registered
 * as "AnimationAssociationData"; names not registered are derived. */
#ifndef TLG_GAME_OBJECT016B3C10_H
#define TLG_GAME_OBJECT016B3C10_H

#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived name: no rotation, and the origin as a point: a constant each unit
 * sees, so a copy of it is four integers when the unit is compiled: the
 * vector at +0x110 is one 32-byte constant with the four ints after it
 * (0xae5d0b), those at +0x30, +0x1a0 and +0x1d0 are never joined with the
 * floats beside them (0xae5c59, 0xae5b32, 0xae5b56) */
static const Float4Data ASSOCIATION_IDENTITY = {0.0f, 0.0f, 0.0f, 1.0f}; /* derived name */

/* derived names: a capsule of the class below, 0x30 bytes, its four fields
 * registered one by one ("Proxy_Rotation", "Proxy_Translation",
 * "Proxy_halfHeight", "Proxy_Radius"), made by the constructor before the
 * body: the rotation stored unaligned, the point aligned */
struct Sensor016b3c10 { /* derived name */

    Sensor016b3c10(float y, float z, float halfHeight, float radius)
        : Rotation(ASSOCIATION_IDENTITY), Translation(0.0f, y, z, 1.0f), halfHeight(halfHeight),
          Radius(radius)
    {
    }

    Float4 Rotation;     /* +0x0 */
    Float4A Translation; /* +0x10 */
    float halfHeight;    /* +0x20 */
    float Radius;        /* +0x24 */
};

/* derived names: the class whose vtable is at 0x16b3c10
 * (config/vtables.derived.base.txt, stored by FUN_00ae5ad0 FUN_00ae5de0), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its own fields
 * from +0x24 are traced only where its destructor FUN_00ae5de0 tears them down
 * (the Names at +0x208, +0x16c, +0x154, +0x150, +0x8c, +0x24); the rest are not traced. */
class Object016b3c10 : public Object016b9108 /* derived name */
{
  public:
    Object016b3c10(const Name &name); /* FUN_00ae5ad0 */
    virtual ~Object016b3c10();

  private:
    /* the fields' names, offsets and kinds are the type's registration's
     * ("AnimationAssociationData", 0x210 bytes, FUN_00ad9d20 at 0xae5919) */
    Name ControlMode;                                   /* +0x24 */
    int ProxyState;                                     /* +0x28 */
    float DynamicsTransitTime;                          /* +0x2c */
    Float4A GroundDetectRayOffsetMs;                    /* +0x30 */
    float GroundDetectRayStartOffset;                   /* +0x40 */
    float GroundDetectRayEndOffset;                     /* +0x44 */
    float YawRotationValidThreshold;                    /* +0x48 */
    int YawRotationSpace;                               /* +0x4c */
    int YawRotateOperation;                             /* +0x50 */
    int YawRotationDirection;                           /* +0x54 */
    float YawRotationLimitAngularVelocity;              /* +0x58 */
    float YawRotationInertialDumper;                    /* +0x5c */
    float YawRotationAngularAcceleration;               /* +0x60 */
    float YawRotationInitialAngularVelocity;            /* +0x64 */
    float PitchRotationValidThreshold;                  /* +0x68 */
    float PitchRotationLimitAngularVelocity;            /* +0x6c */
    float PitchLimitAngle;                              /* +0x70 */
    float SlopeSlipLimitVelocity;                       /* +0x74 */
    float SlopeSlipDamping;                             /* +0x78 */
    int IsSlopeSlipScaleByInput;                        /* +0x7c */
    int IsSlopeUseTrackingPointYAxis;                   /* +0x80 */
    float AttractedHelmetSlipVelocity;                  /* +0x84 */
    int GeneralSensorOffsetByBoneUseSampledPose;        /* +0x88 */
    Name GeneralSensorOffsetByBoneName;                 /* +0x8c */
    unsigned Ledge_ValidAttribute;                      /* +0x90 */
    unsigned Ledge_Valid2ndAttribute;                   /* +0x94 */
    int Ledge_SelectedSensor;                           /* +0x98 */
    int Ledge_EnableContactSolve;                       /* +0x9c */
    int Ledge_EnableStabilizeBaseCoord;                 /* +0xa0 */
    float terrainDifferenceOffset;                      /* +0xa4 */
    float terrainDifferenceHeight;                      /* +0xa8 */
    unsigned terrainDifferenceDiv;                      /* +0xac */
    Float4A Aerial_InheritMaxVelocityMs;                /* +0xb0 */
    float Aerial_InheritVelocityHorizontalRatio;        /* +0xc0 */
    float Aerial_InheritVelocityVerticalRatio;          /* +0xc4 */
    float Aerial_InheritLerpTime;                       /* +0xc8 */
    float Aerial_GravityAccelerationConvergeToZeroTime; /* +0xcc */
    float Aerial_GravityLerpTime;                       /* +0xd0 */
    Float4A Aerial_FallMaxVelocityMs;                   /* +0xe0 */
    Float4A Aerial_ProxyCommandXzTranslationVelocityMs; /* +0xf0 */
    float ForceMove_LimitYawAngle;                      /* +0x100 */
    float Deformable_SearchAngle;                       /* +0x104 */
    int Chain_SelectedSensor;                           /* +0x108 */
    Float4A Chain_ImpulseOffsetMs;                      /* +0x110 */
    int Rope_SelectedSensor;                            /* +0x120 */
    int Hang_SelectedSensor;                            /* +0x124 */
    int Hang_EnableStabilizeBaseCoord;                  /* +0x128 */
    int Hang_StabilizeAxis;                             /* +0x12c */
    int Hang_EnableUpdateNonContact;                    /* +0x130 */
    int Hang_CorrectPosDeltaImmediateApply;             /* +0x134 */
    int Hang_EnableContactSolveOfMeshSection;           /* +0x138 */
    int XzFitSlip_GrabbableOnlyAtRigidBody;             /* +0x13c */
    float Swim_InheritVelocityHorizontalRatio;          /* +0x140 */
    float Swim_InheritVelocityVerticalRatio;            /* +0x144 */
    int Lift_SelectedSensor;                            /* +0x148 */
    unsigned Ladder_FeatureFlags;                       /* +0x14c */
    Name Attach_BindBone;                               /* +0x150 */
    Name Attach_ParentBoneName;                         /* +0x154 */
    int Attach_ParentType;                              /* +0x158 */
    unsigned Attach_FeatureFlags;                       /* +0x15c */
    int Ragdoll_TrunkTarget;                            /* +0x160 */
    int XZProgress;                                     /* +0x164 */
    int CameraMode;                                     /* +0x168 */
    Name DetectSpace_ReferenceBoneName;                 /* +0x16c */
    int DetectSpace_UpAxis;                             /* +0x170 */
    int DetectSpace_FrontAxis;                          /* +0x174 */
    int ValidWindForce;                                 /* +0x178 */
    int ValidWaterForce;                                /* +0x17c */
    float EaseImpulseStart;                             /* +0x180 */
    float EaseImpulseTime;                              /* +0x184 */
    float EaseImpulseOutStart;                          /* +0x188 */
    float EaseImpulseOutTime;                           /* +0x18c */
    int CarryConstraintUseLowerSensor;                  /* +0x190 */
    Sensor016b3c10 Proxy;       /* +0x1a0: "Proxy_Rotation" to "Proxy_Radius" */
    Sensor016b3c10 FrontSensor; /* +0x1d0: "FrontSensor_Rotation" to "FrontSensor_Radius" */
    float ColliderRigidBodyShapeInterpolateTime; /* +0x200 */
    unsigned Collider_FeatureFlags;              /* +0x204 */
    Name GlobalDemo_RegionName;                  /* +0x208 */
    unsigned Demo_FeatureFlags;                  /* +0x20c */
};

#endif
