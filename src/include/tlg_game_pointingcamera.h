/* src/include/tlg_game_pointingcamera.h: PointingCamera (game region;
 * docs/TARGETS.md). */
#ifndef TLG_GAME_POINTINGCAMERA_H
#define TLG_GAME_POINTINGCAMERA_H

#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0135e680.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_object016cb428.h"
#include "tlg_game_object016cb5f0.h"
#include "tlg_game_playerai2instruction.h"

/* "PointingCameraParam" (FUN_00685ef0 registers it at 0x6903b3, the type
 * D_5813f48, 0x2e0 bytes): "Common_collRadius" at +0x24, the first of its
 * fields; the others are not traced. PointingCamera's Init makes one
 * (leaf_006910d0.cpp). */
class PointingCameraParam : public Object016b9108
{
  public:
    float Common_collRadius; /* +0x24 */
};

/* PointingCamera (the class's name from its messages
 * "PointingCamera(%s)::Init" and "PointingCamera(%s)::Term"; derived names
 * otherwise), its vtable at 0x16ac538 (config/vtables.derived.base.txt),
 * 0xb00 bytes (`mov edi, 0xb00` before operator new in its creator
 * FUN_006908d0). Its constructor FUN_00690a30 (func_0069b090.cpp, the unit
 * whose VECTOR_W it reads) builds Object016c7d08 with index 3, then the
 * members in their order (the objects of the family of Object016cb3e8 in
 * line, the three at +0x530 by their constructor), and calls slot 5, Init
 * (FUN_006910d0, leaf_006910d0.cpp, with the destructors). mode, step,
 * isChasePulse and isImpactPulse are the type's registration's names
 * (FUN_005fb1d0, 0x60199d). The other fields are not traced. The name at +0xc is the root class's, through
 * Object016c7d08 (tlg_game_object016c7d08.h). */
class PointingCamera : public Object016c7d08
{
  public:
    PointingCamera(const Name &name); /* 0x690a30 */
    virtual ~PointingCamera();
    virtual void Init();                               /* slot 5: FUN_006910d0 */
    virtual void slot6();                              /* FUN_00691220: empty */
    virtual void slot7(const Source0061aeb0 *source);  /* FUN_00691230: empty */
    virtual void slot8(const Source0061aeb0 *source);  /* FUN_00691240; not traced */
    virtual void slot10(const Source0061aeb0 *source); /* FUN_006996b0; not traced */
    virtual void slot11(Object016b85e0 *node);         /* FUN_00699e20; not traced */
    virtual void slot12();                             /* FUN_0069af80; not traced */

    /* derived names: the neck of the player's model (the cameras' slot 0)
     * as the point the third object at +0x530 follows, its sphere set to
     * the parameters' radius, and +0x280 of +0x190 the point it gives
     * back (FUN_00691240 calls it after it has found +0x528) */
    void FUN_00691620();
    /* derived name: goes to another step, 1 where it is taken */
    int FUN_00699e30(int newStep);

    /* the parameters Init made, held by the root's reference */
    PointingCameraParam *param() const /* derived name */
    {
        return static_cast<PointingCameraParam *>(held60.get());
    }

    AtomicRef0045c470<Object016b9108> held60; /* +0x60: "PointingCameraParam" */
    u8 unknown68[0x8];
    Ref00503fb0<Object016b9108> held70; /* +0x70 */
    Ref00503fb0<Object016b9108> held78; /* +0x78 */
    Ref00503fb0<Object016b9108> held80; /* +0x80 */
    u8 unknown88[0x8];
    Object016cb3e8 object90;             /* +0x90 */
    Object016cb448 object110;            /* +0x110 */
    Object016cb5f0 object190;            /* +0x190 */
    int mode;                            /* +0x300 */
    int step;                            /* +0x304: 1, 3, 4 (0x692de1, 0x691950, 0x691526) */
    int unknown308;                      /* +0x308: compared with the step (0x69196d) */
    float unknown30c;                    /* +0x30c: a time, clamped (0x693bb5) */
    int unknown310;                      /* +0x310: a count (`inc` at 0x693ce3) */
    float unknown314;                    /* +0x314 */
    float unknown318;                    /* +0x318 */
    float unknown31c;                    /* +0x31c */
    float unknown320;                    /* +0x320 */
    float unknown324;                    /* +0x324 */
    int unknown328;                      /* +0x328: 0, 2, 3, 4 (0x691384) */
    float unknown32c;                    /* +0x32c */
    Float4 unknown330;                   /* +0x330: four-byte aligned (0x690cf2, 0x698721) */
    float unknown340;                    /* +0x340 */
    int unknown344;                      /* +0x344 */
    int unknown348;                      /* +0x348 */
    int isChasePulse;                    /* +0x34c */
    int isImpactPulse;                   /* +0x350 */
    Ref00503fb0<Object016b9108> held358; /* +0x358 */
    Object016cb448 object360;            /* +0x360 */
    Object016cb3e8 object3e0;            /* +0x3e0 */
    Object016cb3e8 object460;            /* +0x460 */
    Float4A unknown4e0;                  /* +0x4e0 */
    Float4A unknown4f0;                  /* +0x4f0 */
    Float4A unknown500;                  /* +0x500 */
    u64 unknown510;                      /* +0x510 */
    u8 unknown518[0x10];
    PlayerAi2Instruction *instruction528; /* +0x528: the player's (FUN_00691240) */
    Object016cb358 members530[3];         /* +0x530 */
};

#endif
