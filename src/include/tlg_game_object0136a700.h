/* src/include/tlg_game_object0136a700.h: the records FUN_01360fd0,
 * FUN_01364e80 and FUN_0136a700 reset, and the object FUN_0136a700 resets
 * (game region; docs/TARGETS.md). The members' registered names are those of
 * CharacterSensorExt's registration (FUN_0069d690), which holds the object
 * twice; every other name here is derived. */
#ifndef TLG_GAME_OBJECT0136A700_H
#define TLG_GAME_OBJECT0136A700_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_pair01364660.h"
#include "tlg_game_result013685a0.h"
#include "tlg_math.h"
#include "tlg_game_value004af700.h"

/* derived names: a record FUN_01360fd0, FUN_01364e80 and FUN_0136a700
 * reset (their bodies not traced): the movement's and the tracking point's values, two points, a
 * pointer, a counted reference, a name, two pairs of ints, a point, an int and
 * two more pairs */
struct Record01364660 { /* derived name */

    /* the three fields' numbers appended in this order, then the reset
     * (0x13610db, 0x136118c, 0x1361240, the call at 0x1361247) */
    Record01364660()
    {
        bitFields.pushOwned(0);
        bitFields.pushOwned(2);
        bitFields.pushOwned(1);
        reset();
    }

    float velocityXZ;        /* +0x0: registered "Move_velocityXZ" */
    float velocityXZAngleMS; /* +0x4: "Move_velocityXZAngleMS" */
    float velocityY;         /* +0x8: "Move_velocityY" */
    float animationVelocity; /* +0xc: "Animation_Velocity" */
    float velocityNorm;      /* +0x10: "TrackingPoint_VelocityNorm" */
    int type;                /* +0x14: "TrackingPoint_Type" */
    u8 unknown18[0x8];
    Float4A trackingPointVelocity;            /* +0x20: "TrackingPoint_Velocity" */
    Float4 point30;                           /* +0x30 */
    Float4 point40;                           /* +0x40 */
    void *unknown50;                          /* +0x50 */
    AtomicRef0045c470<Object016b9108> held58; /* +0x58 */
    Name name60;                              /* +0x60 */
    Pair01364660 pair64;                      /* +0x64 */
    int unknown6c;                            /* +0x6c: two ints, each stored alone (no
                                               * vector with +0x64), the DAG joins them */
    int unknown70;                            /* +0x70 */
    u8 unknown74[0xc];
    Float4 point80;      /* +0x80 */
    int unknown90;       /* +0x90 */
    Pair01364660 pair94; /* +0x94 */
    int unknown9c;       /* +0x9c: two ints stored alone, joined by the DAG */
    int unknowna0;       /* +0xa0 */

    /* derived name: FUN_01364660 (func_006dbd70.cpp: the points are that
     * file's VECTOR_W) */
    void reset();

    /* +0xa8: which of the six bit fields of D_57ca430 a consumer reads from
     * the object's word, in this order (FUN_00742080 at 0x7505d0) */
    Array01343a80<int> bitFields; /* derived name */
};

/* derived names: a record FUN_01360fd0, FUN_01364e80 and FUN_0136a700
 * reset by FUN_01364830 (leaf_01364830.cpp); every field below is one that
 * reset stores, typed from its store's width and constant, but for the two
 * points and the int its owner's FUN_01364e80 sets after it (0x1364ebe,
 * 0x1364ef0, 0x1364f1b) */
struct GroundAngles01364830 { /* derived name */
    float Angle;              /* +0x0: registered "Ground_Angle" */
    float PitchAngle;         /* +0x4: "Ground_PitchAngle"; FUN_00719c40 turns by it (0x71ce03) */
    float RollAngle;          /* +0x8: "Ground_RollAngle" */
    float AngleToSlope;       /* +0xc: "Ground_AngleToSlope" */
};

struct Record01364830 { /* derived name */
    Record01364830();   /* in FUN_01360fd0 (func_006dbd70.cpp) */

    int isDetect;                             /* +0x0: registered "Ground_IsDetect" */
    int isDetectForward;                      /* +0x4: "Ground_IsDetectForward" */
    int isDetectLanding;                      /* +0x8: "Ground_IsDetectLanding" */
    float heightDiff;                         /* +0xc: "Ground_HeightDiff" */
    Value004af700 point10;                    /* +0x10 */
    Value004af700 point20;                    /* +0x20 */
    Value004af700 point30;                    /* +0x30 */
    Float4 point40;                           /* +0x40 */
    Float4 point50;                           /* +0x50 */
    GroundAngles01364830 groundAngles;        /* +0x60 (derived name): cleared whole by reset */
    AtomicRef0045c470<Object016b9108> held70; /* +0x70 */
    AtomicRef0045c470<Object016b9108> held78; /* +0x78 */
    Pair01364660 pair80;                      /* +0x80 */
    u8 unknown88[0x8];
    Result013685a0 hit90;     /* +0x90 */
    Name detectObjectType;    /* +0x100: registered "Ground_DetectObjectType" */
    int unknown104;           /* +0x104 */
    void *unknown108;         /* +0x108 */
    Name rigidBodyObjectType; /* +0x110 (derived name): "RigidBodyObjectType" */
    u8 cleared114[0x10];      /* +0x114 */
    int unknown124;           /* +0x124 */
    int index128;             /* +0x128 */
    u8 unknown12c[0x4];
    Value004af700 point130;                    /* +0x130 */
    Value004af700 point140;                    /* +0x140 */
    AtomicRef0045c470<Object016b9108> held150; /* +0x150 */
    u8 unknown158[0x8];
    Result013685a0 hit160; /* +0x160 */
    GroundAngles01364830
        angles1d0;    /* +0x1d0 (derived name): cleared whole by reset, as +0x60 is (0x1364bb5) */
    int unknown1e0;   /* +0x1e0 */
    float best1e4;    /* +0x1e4 */
    float unknown1e8; /* +0x1e8 */
    float unknown1ec; /* +0x1ec */
    int unknown1f0;   /* +0x1f0 */
    /* +0x1f4: registered "Ground_ContinuationDirectionTime" */
    float continuationDirectionTime;
    u8 cleared1f8[0x10]; /* +0x1f8 */
    /* +0x208: registered "Ground_CondorLandingPlaceSensorAngle"; FUN_00719c40 stores it, 0 to 360
     * (0x71db64) */
    float condorLandingPlaceSensorAngle;
    int unknown20c[4]; /* +0x20c */

    void reset(); /* derived name: FUN_01364830 */
};

/* derived names: a record of an impulse received, reset by its constructor
 * (FUN_01360fd0, FUN_01364e80 and FUN_0136a700): three points, a pointer, a
 * fourth point, two counted references, an index and two names. 0x6c bytes:
 * a class derived from it puts its own member at +0x6c */
struct Record01364c20 { /* derived name */

    Record01364c20()
    {
        reset();
    }

    /* the four points are set alike (0x1364c2a to 0x1364cca); +0x40 is read by an aligned move
     * (0x724016). INFERRED: the other three are aligned as it is */
    Float4A point0;  /* +0x0 */
    Float4A point10; /* +0x10 */
    Float4A point20; /* +0x20 */
    void *unknown30; /* +0x30 */
    u8 unknown38[0x8];
    Float4A point40;                          /* +0x40 */
    AtomicRef0045c470<Object016b9108> held50; /* +0x50 */
    AtomicRef0045c470<Object016b9108> held58; /* +0x58 */
    int index60;                              /* +0x60 */
    Name name64;                              /* +0x64 */
    Name name68;                              /* +0x68 */

    /* derived name: FUN_01364c20 (func_006dbd70.cpp: the points are that
     * file's VECTOR_W, 0x5814c80) */
    void reset();
};

/* derived names: the record of the fields registered "Collider_...": its
 * constructor resets the base's part a second time, then its own member
 * (0x13615e9, 0x13615f1, 0x1361601) */
struct ColliderSensor : Record01364c20 { /* derived name */

    ColliderSensor()
    {
        reset();
    }

    void reset() /* derived name */
    {
        Record01364c20::reset();
        capturePivotDistance = 0.0f;
    }

    float capturePivotDistance; /* +0x6c: registered "Collider_CapturePivotDistance" */
};

/* derived names: the same of the fields registered "Impactor_..."
 * (0x136165d, 0x1361665, 0x136166e) */
struct ImpactorSensor : Record01364c20 { /* derived name */

    ImpactorSensor()
    {
        reset();
    }

    void reset() /* derived name */
    {
        Record01364c20::reset();
        impulseSenderPushable = 0;
    }

    int impulseSenderPushable; /* +0x6c: registered "Impactor_ImpulseSenderPushable" */
};

/* derived names: the record of the fields registered "Wall_...",
 * "WallFront_..." and "Impulse_...", the members at the registered offsets
 * under their registered names. Every plain field but the points is emptied
 * by clearDetection(), the ten marks to the two angles in one memset
 * (0x136144b, 0x1364f26: the overlapping 32-byte stores at +0x0, +0x20 and
 * +0x38) */
struct WallSensor { /* derived name */
    WallSensor();   /* in FUN_01360fd0 (func_006dbd70.cpp) */

    void clearDetection() /* derived name */
    {
        isDetectFront = 0;
        isDetectFront2 = 0;
        isDetectRear = 0;
        isDetectRear2 = 0;
        isDetectLeft = 0;
        isDetectLeft2 = 0;
        isDetectRight = 0;
        isDetectRight2 = 0;
        isDetectTop = 0;
        isDetectBottom = 0;
        distanceToFront = 0.0f;
        distanceToFront2 = 0.0f;
        distanceToRear = 0.0f;
        distanceToRear2 = 0.0f;
        distanceToLeft = 0.0f;
        distanceToLeft2 = 0.0f;
        distanceToRight = 0.0f;
        distanceToRight2 = 0.0f;
        distanceToTop = 0.0f;
        distanceToBottom = 0.0f;
        angleToFront = 0.0f;
        angleToFront2 = 0.0f;
        materialAttributeFront = -1;
        materialAttributeFront2 = -1;
        bgFront = 0;
        bgFront2 = 0;
        rigidTypeFront = 0;
        entity.clear();
    }

    int isDetectFront;           /* +0x0 */
    int isDetectFront2;          /* +0x4 */
    int isDetectRear;            /* +0x8 */
    int isDetectRear2;           /* +0xc */
    int isDetectLeft;            /* +0x10 */
    int isDetectLeft2;           /* +0x14 */
    int isDetectRight;           /* +0x18 */
    int isDetectRight2;          /* +0x1c */
    int isDetectTop;             /* +0x20 */
    int isDetectBottom;          /* +0x24 */
    float distanceToFront;       /* +0x28 */
    float distanceToFront2;      /* +0x2c */
    float distanceToRear;        /* +0x30 */
    float distanceToRear2;       /* +0x34 */
    float distanceToLeft;        /* +0x38 */
    float distanceToLeft2;       /* +0x3c */
    float distanceToRight;       /* +0x40 */
    float distanceToRight2;      /* +0x44 */
    float distanceToTop;         /* +0x48 */
    float distanceToBottom;      /* +0x4c */
    float angleToFront;          /* +0x50 */
    float angleToFront2;         /* +0x54 */
    int materialAttributeFront;  /* +0x58 */
    int materialAttributeFront2; /* +0x5c */
    int bgFront;        /* +0x60 (derived name): the bits of "WallFront_BgMaterial" and on */
    int bgFront2;       /* +0x64 (derived name): of "WallFront2_BgMaterial" and on */
    int rigidTypeFront; /* +0x68 */
    u8 pad6c[0x4];
    AtomicRef0045c470<Object016b9108> entity; /* +0x70: registered "Entity" */
    u8 pad78[0x18];
    Float4 point90;          /* +0x90: not registered */
    Float4 impulseRawMS;     /* +0xa0: registered "Impulse_RawMS" */
    Float4 impulseAppliedMS; /* +0xb0: registered "Impulse_AppliedMS" */
};

/* derived names: the record of the fields registered "DirectionVolume_...",
 * "CrouchVolume_...", "AimVolume_..." and "Misc_...", under those names */
struct VolumeSensor { /* derived name */
    VolumeSensor();   /* in FUN_01360fd0 (func_006dbd70.cpp) */

    int directionIsDetect; /* +0x0 */
    float directionAngle;  /* +0x4 */
    int crouchIsDetect;    /* +0x8 */
    float crouchAngle;     /* +0xc */
    int aimIsDetect;       /* +0x10 */
    u8 pad14[0xc];
    Float4 point20; /* +0x20: not registered */
    /* +0x30: "AimVolume_Bias", a float: FUN_00742080 resets its owner's sensor
     * at +0x2020 (0x7421bf, the call at 0x74234b) and stores a virtual
     * call's float result here with `vmovss` (0x74f0f5, the owner's +0x2540) */
    float aimBias;
    u8 pad34[0xc];
    int nearestSensor;           /* +0x40: registered as an int (0x6a3f58) */
    float nearestSensorDistance; /* +0x44 */
};

/* derived names: the member at +0x2020 of the objects FUN_00732d20 and
 * FUN_00742080 reset and of Object016ac7c8 (0x7052a5), and twice in
 * CharacterSensorExt (Object016ac670: 0x6d2d93, 0x6d45b6), whose
 * registration names its fields: seven records, each built and reset before
 * the next, then the two arrays */
struct Object0136a700 { /* derived name */
    Object0136a700();   /* 0x1360fd0, its row named after it (D15) */

    Record01364660 record0;                             /* +0x0 */
    Record01364830 recordC0;                            /* +0xc0: "Ground", "Aerial" and on */
    WallSensor wall;                                    /* +0x2e0 */
    ColliderSensor collider;                            /* +0x3a0 */
    Record01364c20 captureCollider;                     /* +0x410 */
    ImpactorSensor impactor;                            /* +0x480 */
    VolumeSensor volume;                                /* +0x4f0 */
    Array01343a80<Ref00503fb0<Object016b9108>> held538; /* +0x538: registered "Volume" */
    Array01343a80<Name> names550;                       /* +0x550: "Volume_DetectTags" */

    void reset(); /* derived name: FUN_0136a700 (func_00751590.cpp) */

    /* derived name: FUN_01364e80 (func_006dbd70.cpp), called at 0x733484 on
     * the member at +0x2020 and at the end of FUN_01360fd0 (0x1361753) */
    void restart();
};

#endif
