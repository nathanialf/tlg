/* src/include/tlg_game_object016c79e0.h: the class whose vtable is at
 * 0x16c79e0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C79E0_H
#define TLG_GAME_OBJECT016C79E0_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the objects the class below holds at +0x258, +0x260 and
 * +0x268 (typed in leaf_009250f0.cpp, where Object016b0d90 uses them) */
class Member009250f0; /* derived name */
class Source00925490; /* derived name */
struct Made00925490;  /* derived name */

/* derived name: the class of the objects the array at +0x240 holds
 * references to (released through the root's slot 2); not traced */
class Held016c79e0_240; /* derived name */

/* derived names: the class whose vtable is at 0x16c79e0
 * (config/vtables.derived.base.txt, stored by the constructor FUN_00924230
 * and the destructor FUN_0092a190), a scene node: Object016b0d90 derives
 * from it (its destructor FUN_0137c320 ends in a call of this one). Slots 8
 * and 9 are its own (FUN_0092ac30, FUN_0092ac50: the node handed to the
 * registry at +0xa8 of the object at 0x57c9390). The fields are typed from
 * the destructor (leaf_0092a190.cpp, the class's key function): the node
 * taken out of that registry's list of its name, then the members
 * released, last first, and Object016b85e0's destructor (`jmp 0xc55550`).
 * FUN_0092ac10, slot 1, is the deleting destructor. */
class Object016c79e0 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined into the creator of the class below it (FUN_00924230, 0x92434d
     * to 0x9249b5), the node appended to the registry at +0xa8 of the
     * object at 0x57c9390 at its end */
    Object016c79e0(const Name &name);
    virtual ~Object016c79e0();
    virtual void slot8(); /* derived name; FUN_0092ac30 */
    virtual void slot9(); /* derived name; FUN_0092ac50 */

  protected:
    int unknown238; /* +0x238: "Version": 10004 from the constructor, for a node whose components are kept (FUN_00925490) */
    u8 unknown23c[0x4];
    Array01343a80<AtomicRef0045c470<Held016c79e0_240>> references240; /* +0x240 */
    AtomicRef0045c470<Member009250f0> unknown258;                     /* +0x258 */
    AtomicRef0045c470<Source00925490> source260; /* +0x260: "TricoParticleParameterSet" */
    AtomicRef0045c470<Made00925490> made268;     /* +0x268 */
    Name name270;        /* +0x270: "Tag": the key of the registry's list the node is in */
    unsigned flags274;   /* +0x274: "RuntimeFlags" */
    unsigned flags278;   /* +0x278: bit 0 tested by FUN_0092ac70 */
    unsigned StartFlags; /* +0x27c: "StartFlags": 8 from the constructor */
    int unknown280;      /* +0x280: "EndFlags": bit 0 tested by slot 20 */
    int unknown284;      /* +0x284: cleared first by the destructor */
    int unknown288;      /* +0x288 */
    u8 unknown28c[0x4];
    AtomicRef0045c470<Object016b9108> reference290;           /* +0x290: "Entity" */
    Array01343a80<Ref00503fb0<Object016b9108>> references298; /* +0x298 */
    Array01343a80<Ref00503fb0<Object016b9108>> references2b0; /* +0x2b0 */
    float unknown2c8;                                         /* +0x2c8: 100 from the constructor */
    float CheckLightRange;                                    /* +0x2cc: "CheckLightRange": 100 */
    /* +0x2d0 and +0x2f0: emptied by compare-and-swap in two loops of the
     * constructor's body (0x924670, 0x9245b0), released one by one by the
     * destructor */
    AtomicRef0045c470<Object016b9108> references2d0[4];
    AtomicRef0045c470<Object016b9108> references2f0[4];
    AtomicRef0045c470<Object016b9108> reference310;           /* +0x310 */
    Array01343a80<Ref00503fb0<Object016b9108>> references318; /* +0x318 */
    int unknown330;
    int unknown334;                                 /* +0x334: tested by FUN_0092ac70 */
    AtomicRef0045c470<Object016b9108> reference338; /* +0x338 */
    u8 unknown340[0x8];
    int unknown348; /* +0x348 */
    u8 unknown34c[0x4];
    int unknown350; /* +0x350 */
    u8 unknown354[0xc];
    u64 unknown360[5]; /* +0x360: zero from the constructor (0x924509, 0x924511) */
    u8 unknown388[0x8];
    Float4 unknown390; /* +0x390: (0, -1, 0, 1) from the constructor */
    int unknown3a0;    /* +0x3a0 */
    u8 unknown3a4[0xc];
    float matrix3b0[4][4]; /* +0x3b0: the identity, set by the constructor's body */
    u8 unknown3f0[0x40];
    int unknown430; /* +0x430: 1 from the constructor */
    int unknown434; /* +0x434 */
    int unknown438; /* +0x438 */
    u8 unknown43c[0x4];
    u64 unknown440[4];       /* +0x440 */
    unsigned sortFlags;      /* +0x460: "sortFlags" */
    int sortID;              /* +0x464: "sortID" */
    int collisionYType;      /* +0x468: "collisionYType" */
    float collisionY;        /* +0x46c: "collisionY" */
    float collisionYAngle;   /* +0x470: "collisionYAngle" */
    int unknown474;          /* +0x474 */
    int caseOfOverspeed2Cmd; /* +0x478: "caseOfOverspeed2Cmd" */
    float speedLimitter;     /* +0x47c: "speedLimitter" */
    float emitterSpeed;      /* +0x480: "emitterSpeed", not set by the constructor */
    float cloneFirstTime;    /* +0x484: "cloneFirstTime": -1 */
    float cloneTime;         /* +0x488: "cloneTime": -1 */
    int unknown48c;          /* +0x48c */
    int unknown490;          /* +0x490 */
    int unknown494;          /* +0x494: 1 once slot 27 has run */
    unsigned lightingOption; /* +0x498: "lightingOption" */
    Name name49c;            /* +0x49c: "targetEntityName" */
    Name name4a0;            /* +0x4a0: "targetAssetName" */
    float unknown4a4;        /* +0x4a4: 1 */
    float pauseDelayTime;    /* +0x4a8: "pauseDelayTime" */
    float unknown4ac;        /* +0x4ac */
    float drawSafeLength;    /* +0x4b0: "drawSafeLength": 10000 */
    float unknown4b4;        /* +0x4b4: 1 */
    int unknown4b8;          /* +0x4b8 */
    int opState;             /* +0x4bc: "opState" */
    int unknown4c0; /* +0x4c0: 1 from the constructor; 1 while FUN_0092ac70 sets neither flag of the registry */
    int checkDemoAnimLights; /* +0x4c4: "checkDemoAnimLights" */
    unsigned aliveCounter;   /* +0x4c8: "aliveCounter" */
};

/* the append to the registry's array (FUN_00951e70, its only caller the
 * constructor above), an instance of leaf_00951e70.cpp */
extern template void
Array05943280<Ref00503fb0<Object016c79e0>>::push(const Ref00503fb0<Object016c79e0> &);

#endif
