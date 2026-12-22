/* src/include/tlg_game_object016a8a90.h: the class whose vtable is at 0x16a8a90
 * (game region; docs/TARGETS.md), the registered "CondorEyeControl". The
 * names of its registered fields are the registration's (FUN_0035bad0);
 * every other name here is derived. */
#ifndef TLG_GAME_OBJECT016A8A90_H
#define TLG_GAME_OBJECT016A8A90_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_node.h"
#include "tlg_game_name.h"
#include "tlg_game_color0134a530.h"
#include "tlg_game_float2.h"
#include "tlg_game_object016a8ac8.h"

/* derived names: the class whose vtable is at 0x16a8a90
 * (config/vtables.derived.base.txt, stored by FUN_00361000 FUN_003615d0), derived from
 * Object016b9108: its slots 2 to 4 are the base's.
 * The creator FUN_0035b970 allocates 0x1b0 bytes (`mov edi, 0x1b0` before operator new). */
class Object016a8a90 : public Object016b9108 /* derived name */
{
  public:
    Object016a8a90(const Name &name); /* FUN_00361000, its row named after it (D15) */
    virtual ~Object016a8a90();

  private:
    Float2 shiftTime;                   /* +0x24 */
    int eyeColorType;                   /* +0x2c */
    int tapetumReflect;                 /* +0x30 */
    int tapetumForceExec;               /* +0x34 */
    float tapetumThreshold;             /* +0x38 */
    Float2 tapetumCheckTime;            /* +0x3c */
    float tapetumThresholdIrrad;        /* +0x44 */
    Ref00503fb0<Object016b9108> held48; /* +0x48: registered "Entity" */
    Ref00503fb0<Object016b9108> held50; /* +0x50: the default environment */
    float exciteTime;                   /* +0x58 */
    float trustCall;                    /* +0x5c */
    float trustStroke;                  /* +0x60 */
    float attenExcite;                  /* +0x64 */
    float attenAnimation;               /* +0x68 */
    float followSpeed;                  /* +0x6c */
    Float2 callIntervalTime;            /* +0x70 */
    Float2 strokeIntervalTime;          /* +0x78 */
    int boyActionFlag;                  /* +0x80 */
    int unknown84;                      /* +0x84 */
    int pauseAutoExcite;                /* +0x88 */
    float forceExciteEndTime;           /* +0x8c */
    float unknown90;                    /* +0x90: -1 from the constructor */
    int unknown94;                      /* +0x94 */
    int unknown98;                      /* +0x98 */
    int unknown9c;                      /* +0x9c */
    /* +0xa0 to +0xe0: registered "CondorEyeColor", nine references; the
     * constructor makes the last one's object */
    Ref00503fb0<Object016b9108> helda0;
    Ref00503fb0<Object016b9108> helda8;
    Ref00503fb0<Object016b9108> heldb0;
    Ref00503fb0<Object016b9108> heldb8;
    Ref00503fb0<Object016b9108> heldc0;
    Ref00503fb0<Object016b9108> heldc8;
    Ref00503fb0<Object016b9108> heldd0;
    Ref00503fb0<Object016b9108> heldd8;
    Ref00503fb0<Object016a8ac8> helde0;
    int unknowne8;              /* +0xe8: 9 from the constructor, the count of the colours above */
    Value0134a530 unknownec[4]; /* +0xec */
    int unknown10c;             /* +0x10c */
    u8 unknown110[0x4];
    int unknown114; /* +0x114: these five zero from the constructor; not traced */
    int unknown118; /* +0x118 */
    int unknown11c; /* +0x11c */
    int unknown120; /* +0x120 */
    int unknown124; /* +0x124 */
    Ref00503fb0<Object016b9108> held128; /* +0x128: registered "MaterialDefinition" */
    Ref00503fb0<Object016b9108> held130; /* +0x130: registered "MaterialDefinition" */
    float tapetumReflectVal;             /* +0x138 */
    u8 unknown13c[0x4];
    /* +0x140 to +0x158: registered "Light" */
    Ref00503fb0<Object016b9108> held140;
    Ref00503fb0<Object016b9108> held148;
    Ref00503fb0<Object016b9108> held150;
    Ref00503fb0<Object016b9108> held158;
    int unknown160;                      /* +0x160 */
    int unknown164;                      /* +0x164 */
    float defaultPointLightIntensityMin; /* +0x168 */
    float defaultPointLightIntensityMax; /* +0x16c */
    float defaultSpotLightIntensityMin;  /* +0x170 */
    float defaultSpotLightIntensityMax;  /* +0x174 */
    int enableDefaultColorControl;       /* +0x178 */
    float defaultColorShiftStart;        /* +0x17c */
    float defaultColorShiftEnd;          /* +0x180 */
    Value0134a530 tapetumReflectColor;   /* +0x184 */
    Value0134a530 ocularColorInDark;     /* +0x18c */
    int unknown194;                      /* +0x194 */
    int debugDisp;                       /* +0x198 */
    int debugEditColor;                  /* +0x19c */
    int enableIrradianceTapetum;         /* +0x1a0 */
    int unknown1a4;                      /* +0x1a4 */
    int unknown1a8;                      /* +0x1a8 */
    int forceShiftFlag;                  /* +0x1ac */
};

static_assert(sizeof(Object016a8a90) == 0x1b0, "Object016a8a90: the registered 0x1b0 bytes");

#endif
