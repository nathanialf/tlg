/* src/include/tlg_game_object016a7978.h: the class whose vtable is at 0x16a7978
 * (game region; docs/TARGETS.md), registered as "Ai2PulseManager". The
 * fields' names are the registration's but those that carry an address;
 * every other name here is derived. */
#ifndef TLG_GAME_OBJECT016A7978_H
#define TLG_GAME_OBJECT016A7978_H

#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_float2.h"
#include "tlg_game_forcefield00a12cb0.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016ab4e8.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c79e0.h"
#include "tlg_game_part0134af20.h"
#include "tlg_game_object016d25b0.h"

/* derived names: one 0xe0-byte entry of the array at +0x558 of the object:
 * a name at +0x0, a reference another thread may replace at +0x8 (a node
 * FUN_00c57220 takes) and a query at +0x20 of the manager's own kind, reset
 * in line where a bullet is added (0x236673 to 0x23675c: -1 at its +0x30, its
 * reference at +0x98 exchanged for none, 0 at +0x80, -1 at +0x34, 0 at
 * +0xa0); the array's block is 16-aligned for it (0x22f8ca, 0x22f8dd). Its
 * destructor is a function of its own (0x1347ab0, leaf_00231020.cpp): the
 * query's reference released, then the one at +0x8, then the name. The rest
 * is not traced. */
struct Entry00231020 {                      /* derived name */
    Name name;                              /* +0x0 */
    AtomicRef0045c470<Object016b85e0> node; /* +0x8 */
    float unknown10;                        /* +0x10: read as a float at 0x23360a */
    u8 unknown14[0xc];
    Member013455b0 query; /* +0x20 */
    u8 unknownd0[0x10];
};

static_assert(offsetof(Entry00231020, query) == 0x20 && sizeof(Entry00231020) == 0xe0,
              "Entry00231020");

/* derived names: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016a7978 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16a7978
 * (config/vtables.derived.base.txt, stored by FUN_0022f260 FUN_0022fd60), 0x670 bytes
 * (`mov edi, 0x670` before operator new in its creator FUN_00228d90),
 * derived from Object016b9108 (its creator leaves the type's record for
 * that constructor; its destructor FUN_0022fd60 ends in the root's body).
 * Registered as "Ai2PulseManager" (FUN_00228ef0, 0x22f0af). */
class Object016a7978 : public Object016b9108 /* derived name */
{
  public:
    Object016a7978(const Name &name); /* FUN_0022f260 */
    virtual ~Object016a7978();        /* FUN_0022fd60 */

    Name srcBoneName; /* +0x24 */
    /* +0x28: the name of the SimpleAi2Ext object FUN_002307d0 hands
     * FUN_00230ed0 */
    Name srcAi2ExtName;
    Name targetEntName;           /* +0x2c */
    int isStartEffect;            /* +0x30 */
    float sleepEffectElapsedTime; /* +0x34: below zero for none */
    int isAimComplete;            /* +0x38 */
    float aimCompleteRatio;       /* +0x3c */
    Member013455b0 query40;       /* +0x40 */
    /* +0xf0: a node whose Light child, and that child's, FUN_002307d0
     * switches off */
    Ref00503fb0<Object016b85e0> emblemEffect;
    int isEnableEmblemEffect;                  /* +0xf8 */
    Ref00503fb0<Object016b9108> emblemLocator; /* +0x100 */
    /* +0x108: a component; FUN_002307d0 sets bit 0 of its flags at +0x5c */
    Ref00503fb0<GameObjectExt> pulseHitGameObj;
    int isEnablePulseHitGameObj; /* +0x110 */
    /* +0x120: the tail pulse's fields, two sides of four slots (the script
     * sets one by its side and slot: FUN_00a12870) */
    ForceField00a12cb0 forceFields[4][2]; /* derived name */
    float forceFieldElapsedTime;          /* +0x520 */
    unsigned forceFieldSetIdx;            /* +0x524 */
    unsigned bulletForceFieldNum;         /* +0x528 */
    int isEnableTailLight;                /* +0x52c: set by FUN_002359b0, cleared by FUN_00230ed0 */
    Ref00503fb0<Object016b9108> srcElectricityLocatorExt; /* +0x530 */
    Ref00503fb0<Object016b9108> dstElectricityLocatorExt; /* +0x538 */
    Ref00503fb0<Object016b9108> electricityLight;         /* +0x540 */
    int isEnableElectricity;                              /* +0x548 */
    int isLockElectricity;                                /* +0x54c */
    float heatRate;                                       /* +0x550 */
    float elctShakeElapsedTime;                           /* +0x554 */
    Array01343a80<Entry00231020> entries;                 /* +0x558: derived name: the bullets' */
    int hasBullets;                                       /* +0x570 */
    int hasReserveBullets;                                /* +0x574 */
    Ref00503fb0<Object016b9108> bulletModel;              /* +0x578 */
    Ref00503fb0<Object016b9108> bulletMiddleModel;        /* +0x580 */
    Ref00503fb0<Object016b9108> bulletSmallModel;         /* +0x588 */
    int isRequestPulseHitParticle;                        /* +0x590 */
    int isStartPulseHitParticle;                          /* +0x594 */
    unsigned reqPulseHitMaterial;                         /* +0x598 */
    unsigned curPulseHitMaterial;                         /* +0x59c */
    /* +0x5a0: of "TricoEmitter", the class over this one */
    RefArray0134f620<Object016c79e0> endPulseHitEmitters;
    RefArray0134f620<Object016b85e0> endBullets;  /* +0x5b8 */
    Ref00503fb0<Object016d25b0> charaWindSendExt; /* +0x5d0 */
    Ref00503fb0<Object016d25b0> grassWindSendExt; /* +0x5d8 */
    /* +0x5e0, +0x5e4: the frames each wind has blown, counted up to its
     * param_..Life and then made 0 (0x23411c to 0x234153, 0x23416d) */
    int charaWindLife;                       /* derived name */
    int grassWindLife;                       /* derived name */
    float param_keepSleepEffectTime;         /* +0x5e8 */
    float param_forceFieldIntervalTime;      /* +0x5ec */
    float param_elctShakeIntervalTime;       /* +0x5f0 */
    float param_bulletSpeed;                 /* +0x5f4 */
    int param_bulletMinNum;                  /* +0x5f8 */
    int param_bulletMaxNum;                  /* +0x5fc */
    float param_bulletTargetExtent;          /* +0x600 */
    float param_bulletScatteringMinRate;     /* +0x604 */
    float param_bulletScatteringMaxRate;     /* +0x608 */
    float param_bulletShockBallCharaRadius;  /* +0x60c */
    float param_bulletShockBallCharaForce;   /* +0x610 */
    int param_bulletShockBallCharaLife;      /* +0x614 */
    float param_bulletShockBallGrassRadius;  /* +0x618 */
    float param_bulletShockBallGrassForce;   /* +0x61c */
    int param_bulletShockBallGrassLife;      /* +0x620 */
    float param_electricityRedhotRadius;     /* +0x624 */
    float param_electricityRedhotThickness;  /* +0x628 */
    float param_electricityHeatingColorTime; /* +0x62c */
    float param_bulletRedhotRadius;          /* +0x630 */
    float param_bulletRedhotThickness;       /* +0x634 */
    float param_bulletHeatingColorTime;      /* +0x638 */
    /* +0x63c, +0x644: each a colour, stored byte by byte (0x22f4b3 to
     * 0x22f4cb), and its scale */
    Colour005322e0 param_elctLightColor;         /* +0x63c */
    float elctLightColorScale;                   /* +0x640: derived name */
    Colour005322e0 param_bulletLightColor;       /* +0x644 */
    float bulletLightColorScale;                 /* +0x648: derived name */
    Float2 param_elctLightColorShiftTime;        /* +0x64c */
    Float2 param_bulletLightColorShiftTime;      /* +0x654 */
    int debugDisp;                               /* +0x65c */
    PoolRef01343090<Pool016a7978> debugGeometry; /* +0x660: derived name */
};

static_assert(offsetof(Object016a7978, query40) == 0x40 &&
                  offsetof(Object016a7978, emblemEffect) == 0xf0 &&
                  offsetof(Object016a7978, forceFields) == 0x120 &&
                  offsetof(Object016a7978, forceFieldElapsedTime) == 0x520 &&
                  offsetof(Object016a7978, entries) == 0x558 &&
                  offsetof(Object016a7978, param_keepSleepEffectTime) == 0x5e8 &&
                  offsetof(Object016a7978, debugGeometry) == 0x660 &&
                  sizeof(Object016a7978) == 0x670,
              "Object016a7978");

class Object002359b0; /* tlg_game_object002359b0.h */

/* derived names: the owner's state reset (leaf_002307d0.cpp) and the two
 * functions it calls: FUN_00230b40 (not written) and FUN_00230ed0
 * (leaf_002359b0.cpp) */
void FUN_002307d0(Object016a7978 *self);                          /* derived name */
void FUN_00230b40(Object016a7978 *self);                          /* derived name */
void FUN_00230ed0(Object016a7978 *owner, Object002359b0 *object); /* derived name */

#endif
