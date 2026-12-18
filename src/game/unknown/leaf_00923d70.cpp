/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_multibase.h"

/* derived names: "TricoWindObjectFactory" (regs FUN_0092ddb0 0x9317b5: 0x40 bytes, parent
 * ParticleObject, Class137ba70): nothing of its own but slot 9, which the class below fills */
class Factory058207b0 : public Class137ba70 /* derived name */
{
  public:
    Factory058207b0(const Name &name) : Class137ba70(name) {}

    virtual int slot9() = 0; /* derived name */
};

/* derived names: the class whose vtable is at 0x16cc7f8
 * (config/vtables.derived.base.txt, stored by FUN_00923d70):
 * "ParticleWindObjectInformation" (regs FUN_0092ddb0 0x935385: 0x40 bytes, parent
 * TricoWindObjectFactory), nothing of its own. Slots 0 and 1 are the destructors folded with
 * Object016b10c8's (0x1397860, 0x1397980); slots 5 to 8 Class137ba70's; slot 9 the library's
 * `return 0` (FUN_000042d0). */
class Object016cc7f8 : public Factory058207b0 /* derived name */
{
  public:
    /* inlined in the creator (0x923e7d to 0x923eb2): the vptrs at +0x0, +0x28 and +0x30 and
     * the reference at +0x38 cleared */
    Object016cc7f8(const Name &name) : Factory058207b0(name) {}

    virtual ~Object016cc7f8();
    virtual int slot9();
};

/* derived name: the type of Object016cc7f8 (ParticleWindObjectInformation) */
extern Type00503fb0 *D_58207b8;

/* derived name: the creator of Object016cc7f8 (ParticleWindObjectInformation), of
 * FUN_002188b0's signature (the first argument is not used): the object's 0x40 bytes are
 * allocated, the creation lock taken, the type left for Object016b9108's constructor (`mov
 * [0x59458a8], rax` at 0x923e71) and the object constructed in place: Object016b9108's
 * constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00923d70(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cc7f8));
    D_59458a4.lock();
    D_59458a8 = D_58207b8;
    return new (memory) Object016cc7f8(name);
}

/* derived name: what TricoWindNormal adds to ParticleWindObjectInformation, its registered
 * fields named as registered (regs FUN_0092ddb0 0x93708e): a base with no virtual function,
 * constructed before the class's vptr stores (windType stored before them, 0x92400d) */
struct Params016b0cf0 /* derived name */
{
    /* windType 1, fixedPosRatio 8 and the three before it from one constant (0x153a0f0),
     * posRatio 1, the rest zero */
    Params016b0cf0()
        : windType(1), windLifeBeginVelocity(0.0f), windLifeCoff(0.0f), windLifeMaxCoff(0.0f),
          fixedPosRatio(8.0f), posRatio(1.0f), posRatioRange(0.0f), airResist(0.0f),
          airResistRange(0.0f), windRotateBeginVelocity(0.0f), windRotateCoff(0.0f),
          windRotateMaxCoff(0.0f), windScaleBeginVelocity(0.0f), windScaleCoff(0.0f),
          windScaleMaxCoff(0.0f), windScaleMaxScale(0.0f)
    {
    }

    int windType;                  /* +0x40 */
    float windLifeBeginVelocity;   /* +0x44 */
    float windLifeCoff;            /* +0x48 */
    float windLifeMaxCoff;         /* +0x4c */
    float fixedPosRatio;           /* +0x50 */
    float posRatio;                /* +0x54 */
    float posRatioRange;           /* +0x58 */
    float airResist;               /* +0x5c */
    float airResistRange;          /* +0x60 */
    float windRotateBeginVelocity; /* +0x64 */
    float windRotateCoff;          /* +0x68 */
    float windRotateMaxCoff;       /* +0x6c */
    float windScaleBeginVelocity;  /* +0x70 */
    float windScaleCoff;           /* +0x74 */
    float windScaleMaxCoff;        /* +0x78 */
    float windScaleMaxScale;       /* +0x7c */
};

/* derived names: the class whose vtable is at 0x16b0cf0
 * (config/vtables.derived.base.txt, stored by FUN_00923ef0): "TricoWindNormal" (regs
 * FUN_0092ddb0 0x93708e: 0x80 bytes, parent ParticleWindObjectInformation). Slots 0 and 1 are
 * the destructors folded with Object016b10c8's (0x1397860, 0x1397980); slot 9 is FUN_009240a0
 * (leaf_009240a0.cpp, written as a free function; not declared here). */
class Object016b0cf0 : public Object016cc7f8, public Params016b0cf0 /* derived name */
{
  public:
    Object016b0cf0(const Name &name) : Object016cc7f8(name) {}

    virtual ~Object016b0cf0();
};

/* derived name: the type of Object016b0cf0 (TricoWindNormal) */
extern Type00503fb0 *D_58207c0;

/* derived name: the creator of Object016b0cf0 (TricoWindNormal), as FUN_00923d70 (the type
 * stored at 0x923ff1) */
Object016b9108 *FUN_00923ef0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b0cf0));
    D_59458a4.lock();
    D_59458a8 = D_58207c0;
    return new (memory) Object016b0cf0(name);
}
