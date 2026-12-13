/* src/include/tlg_game_object016ae370.h: the class whose vtable is at
 * 0x16ae370 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered fields'. */
#ifndef TLG_GAME_OBJECT016AE370_H
#define TLG_GAME_OBJECT016AE370_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_vector.h"

/* derived names: the class whose vtable is at 0x16ae370
 * (config/vtables.derived.base.txt, stored by FUN_0080ab20 FUN_0080b220),
 * registered as "AreaFxPlane" (type record 0x581abe8, 0x340 bytes, parent
 * "Entity", the field names below: regs.txt). Its destructor FUN_0080b220
 * (leaf_0080b220.cpp) is the key function. */
class Object016ae370 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator FUN_0080ab20 (func_0080fa00.cpp, the unit of
     * the VECTOR_Y copy it reads, 0x581ac00): the base's constructor
     * 0xc55320 a call, the vptr, the members in order, customDirection the
     * up axis reversed (two 64-bit loads, x, y and z negated by `xor
     * 0x80000000`, w as it is), then bit 4 of the base's flags (`or byte
     * [rbx+0x20], 0x10` at 0x80ad16) */
    Object016ae370(const Name &name)
        : Object016b85e0(name), held238(), waitCounter(0.0f), fireRest(0), fireCounter(0.0f),
          fireLv(0), lastAlpha(0.0f), autoFire(0.0f), autoFireReduce(0.0f), autoFireCurrent(0.0f),
          autoFireCounter(0.0f), EffectProcedure(), volumeTag(), collisionYType(0),
          collisionY(0.0f), collisionYAngle(0.0f), lightingOption(0), drawSafeLength(0.0f)
    {
        flags = 1;
        fireMin.set(1.0f, 1.0f, 1.0f, 1.0f);
        fireMax.set(1.0f, 1.0f, 1.0f, 1.0f);
        startMin.set(0.0f, 0.0f, 0.0f, 0.0f);
        startMax.set(0.0f, 0.0f, 0.0f, 0.0f);
        delayMin.set(0.0f, 0.0f, 0.0f, 0.0f);
        delayMax.set(0.0f, 0.0f, 0.0f, 0.0f);
        const Float4A up(VECTOR_Y);
        customDirection.set(-up.x, -up.y, -up.z, up.w);
        curveX.set(0.0f, 0.0f, 0.0f, 0.0f);
        curveZ.set(0.0f, 0.0f, 0.0f, 0.0f);
        curveArea.set(1.0f, 1.0f, 1.0f, 1.0f);
        maxNum = 1;
        maxWait = 0.0f;
        probability = 1.0f;
        Object016b9108::flags |= 0x10;
    }

    virtual ~Object016ae370();

  private:
    /* +0x238: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held238;
    float waitCounter;     /* +0x240 */
    int fireRest;          /* +0x244 */
    float fireCounter;     /* +0x248 */
    int fireLv;            /* +0x24c */
    float lastAlpha;       /* +0x250 */
    float autoFire;        /* +0x254 */
    float autoFireReduce;  /* +0x258 */
    float autoFireCurrent; /* +0x25c */
    float autoFireCounter; /* +0x260 */
    u32 flags;             /* +0x264 */
    /* +0x268: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> EffectProcedure;
    Float4A fireMin;         /* +0x270 */
    Float4A fireMax;         /* +0x280 */
    Float4A startMin;        /* +0x290 */
    Float4A startMax;        /* +0x2a0 */
    Float4A delayMin;        /* +0x2b0 */
    Float4A delayMax;        /* +0x2c0 */
    Float4A customDirection; /* +0x2d0 */
    Float4A curveX;          /* +0x2e0 */
    Float4A curveZ;          /* +0x2f0 */
    Float4A curveArea;       /* +0x300 */
    int maxNum;              /* +0x310 */
    float maxWait;           /* +0x314 */
    float probability;       /* +0x318 */
    /* +0x31c: released by the destructor (`mov eax, [rbx+0x31c]; shl 5`) */
    Name volumeTag;
    /* +0x320: registered of kind 0 (a flag), four bytes zeroed with its
     * neighbours (`vmovups [rbx+0x31c], xmm1` at 0x80ac68) */
    int collisionYType;
    float collisionY;      /* +0x324 */
    float collisionYAngle; /* +0x328 */
    int lightingOption;    /* +0x32c */
    float drawSafeLength;  /* +0x330 */
    u8 unknown334[0xc];    /* the rest of the 0x340 bytes; not traced */
};

#endif
