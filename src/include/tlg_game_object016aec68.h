/* src/include/tlg_game_object016aec68.h: the class whose vtable is at 0x16aec68
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AEC68_H
#define TLG_GAME_OBJECT016AEC68_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_float2.h"
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0082f900.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16aec68
 * (config/vtables.derived.base.txt, stored by FUN_008373c0 FUN_00837640), 0x280 bytes
 * (`mov edi, 0x280` before operator new in its creator FUN_00830e50),
 * derived from Object0082f900 (tlg_game_object0082f900.h: the constructor
 * 0x8373c0 holds that class's in line, the fields +0x28 to +0x40 and the
 * mark at +0x16, and the destructor ends in a jump to 0x82f900). Its fields
 * are traced where the destructor FUN_00837640 (leaf_00837640.cpp) tears
 * them down: eighteen counted references, the manager's flag at +0x1b8 and
 * an array of counted references at +0x260 (0x134f620). Its type registers
 * as "BrainControlExt" (FUN_00830fb0 0x837214: the parent TimerExt, the
 * size 0x280): the field names in the registration's records are facts,
 * the floats and ints between them are set by the constructor 0x8373c0. */
class Object016aec68 : public Object0082f900 /* derived name */
{
  public:
    Object016aec68(const Name &name); /* 0x8373c0, its row named after it (D15) */
    virtual ~Object016aec68();

  private:
    Ref00503fb0<Object016b9108> held48; /* +0x48 */
    Ref00503fb0<Object016b9108> held50; /* +0x50 */
    Ref00503fb0<Object016b9108> held58; /* +0x58 */
    Ref00503fb0<Object016b9108> held60; /* +0x60 */
    void *unknown68;
    float hitWaveNear;  /* +0x70 */
    float hitWaveFar;   /* +0x74 */
    float hitWaveSpeed; /* +0x78 */
    float hitWaveScale; /* +0x7c */
    float unknown80[6];
    float damageMax;    /* +0x98 */
    float damageMin;    /* +0x9c */
    float damageRate;   /* +0xa0 */
    float spikeExp;     /* +0xa4 */
    Float2 spikeWave;   /* +0xa8 */
    Float2 spikeScroll; /* +0xb0 */
    float pointAmount;  /* +0xb8 */
    float pointSpeed;   /* +0xbc */
    float pointLo;      /* +0xc0 */
    float pointHi;      /* +0xc4 */
    float pointExp;     /* +0xc8 */
    u8 unknowncc[0x4];
    float unknownd0[4];
    float pointRate; /* +0xe0 */
    float unknowne4;
    float blobInterval; /* +0xe8 */
    float blobRate;     /* +0xec */
    float blobApply;    /* +0xf0 */
    u8 unknownf4[0xc];
    Float4 specDir;                      /* +0x100 */
    float specExp;                       /* +0x110 */
    float rimExp;                        /* +0x114 */
    Ref00503fb0<Object016b9108> held118; /* +0x118 */
    Ref00503fb0<Object016b9108> held120; /* +0x120 */
    Ref00503fb0<Object016b9108> held128; /* +0x128 */
    Float2 darkDomeSize;                 /* +0x130 */
    float darkDomeWarnSize;              /* +0x138 */
    float darkDomeAttackSize;            /* +0x13c */
    float darkDomeTriggerStopTime;       /* +0x140 */
    float darkDomeHealFastSpeed;         /* +0x144 */
    float darkDomeHealSlowSpeed;         /* +0x148 */
    float darkDomeDamageSpeed;           /* +0x14c */
    float darkDomeIdlingSpeed;           /* +0x150 */
    /* +0x154: FLOAT_ZERO's copy from the constructor (an integer store
     * between the 16-byte stores at +0x144 and +0x158, 0x837501); not
     * traced */
    float unknown154;
    float darkDomeScale; /* +0x158 */
    float unknown15c;
    float unknown160;
    float darkDomeRotSpeed; /* +0x164 */
    int darkDomeStatus;     /* +0x168 */
    int darkDomeMode;       /* +0x16c */
    float darkDomeTransMin; /* +0x170 */
    float darkDomeTransMax; /* +0x174 */
    float darkDomeTransExp; /* +0x178 */
    int attackPhase;        /* +0x17c */
    u8 unknown180[0x8];
    float attackOutVelo; /* +0x188 */
    u8 unknown18c[0x14];
    Ref00503fb0<Object016b9108> held1a0; /* +0x1a0 */
    Ref00503fb0<Object016b9108> held1a8; /* +0x1a8 */
    Ref00503fb0<Object016b9108> held1b0; /* +0x1b0 */
    /* +0x1b8: set while the manager (tlg_game_target004ad600.h) holds a
     * count for the object; the destructor gives both counts back */
    int managerHeld;
    unsigned needlerFirstAttack; /* +0x1bc */
    unsigned needlerFirstMax;    /* +0x1c0 */
    /* +0x1c4: 0.0 from the constructor, a float: not one 16-byte store with
     * the two ints before it (0x8374cd: `movabs rax, 0x600000005` stored at
     * +0x1bc, then +0x1c4 and +0x1c8 one zero quadword); not traced */
    float unknown1c4;
    int unknown1c8;
    float needlerHzAttack; /* +0x1cc */
    float needlerHzBreak;  /* +0x1d0 */
    u8 unknown1d4[0x4];
    Ref00503fb0<Object016b9108> held1d8; /* +0x1d8: "SoldierSpellBulletConfig" */
    Ref00503fb0<Object016b9108> held1e0; /* +0x1e0: "SoldierSpellBulletConfig" */
    Ref00503fb0<Object016b9108> held1e8; /* +0x1e8 */
    Ref00503fb0<Object016b9108> held1f0; /* +0x1f0 */
    Ref00503fb0<Object016b9108> held1f8; /* +0x1f8 */
    Ref00503fb0<Object016b9108> held200; /* +0x200 */
    Ref00503fb0<Object016b9108> held208; /* +0x208 */
    Ref00503fb0<Object016b9108> held210; /* +0x210 */
    float brainCoreRot;                  /* +0x218 */
    float brainCoreRotSpeed;             /* +0x21c */
    float brainCoreScale;                /* +0x220 */
    Float2 brainCoreDieScale;            /* +0x224 */
    Float2 brainCoreDieSpeed;            /* +0x22c */
    float brainCoreDieEpsilon;           /* +0x234 */
    float unknown238;
    float brainCoreEndTime; /* +0x23c */
    /* +0x240: FLOAT_ONE's copy from the constructor (an integer store, so
     * +0x23c to +0x248 stay four stores from 0x8375ad); not traced */
    float unknown240;
    float brainCoreTriggerLight; /* +0x244 */
    float brainCoreBlink;        /* +0x248 */
    float unknown24c;
    float brainCoreBlinkHz;      /* +0x250 */
    Float2 brainCoreBlinkMinMax; /* +0x254 */
    int unknown25c;
    Array01343a80<Ref00503fb0<Object016b9108>> references260; /* +0x260 */
    u8 unknown278[0x8];
};

#endif
