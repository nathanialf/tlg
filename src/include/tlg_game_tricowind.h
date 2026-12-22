/* src/include/tlg_game_tricowind.h: the particles' wind information objects
 * (game region; docs/TARGETS.md): the types "TricoWindObjectFactory",
 * "ParticleWindObjectInformation" and "TricoWindNormal" (regs FUN_0092ddb0).
 * The classes' names and the fields' are the registrations'; every other
 * name is derived. */
#ifndef TLG_GAME_TRICOWIND_H
#define TLG_GAME_TRICOWIND_H

#include "tlg_game_multibase.h"

/* "TricoWindObjectFactory" (regs FUN_0092ddb0 0x9317b5: 0x40 bytes, parent
 * ParticleObject, Class137ba70): nothing of its own but slot 9, which the class below fills */
class TricoWindObjectFactory : public Class137ba70
{
  public:
    TricoWindObjectFactory(const Name &name) : Class137ba70(name) {}

    /* slot 9, derived name: FUN_009240a0 in the class at 0x16b0cf0 makes a
     * wind object from the request it is given (leaf_009240a0.cpp) */
    virtual void *slot9(void *context) = 0;
};

/* The class whose vtable is at 0x16cc7f8
 * (config/vtables.derived.base.txt, stored by FUN_00923d70):
 * "ParticleWindObjectInformation" (regs FUN_0092ddb0 0x935385: 0x40 bytes, parent
 * TricoWindObjectFactory), nothing of its own. Slots 0 and 1 are the destructors folded with
 * Object016b10c8's (0x1397860, 0x1397980); slots 5 to 8 Class137ba70's; slot 9 the library's
 * `return 0` (FUN_000042d0). */
class ParticleWindObjectInformation : public TricoWindObjectFactory
{
  public:
    /* inlined in the creator (0x923e7d to 0x923eb2): the vptrs at +0x0, +0x28 and +0x30 and
     * the reference at +0x38 cleared */
    ParticleWindObjectInformation(const Name &name) : TricoWindObjectFactory(name) {}

    virtual ~ParticleWindObjectInformation();
    virtual void *slot9(void *context);
};

/* derived names: three and four of the fields "TricoWindNormal" registers,
 * each group copied whole by FUN_013803d0 (12 bytes at 0x1380538 to
 * 0x1380545, 16 at 0x138054c), where windType goes by itself */
struct WindRotate0096e710 { /* derived name */

    WindRotate0096e710()
        : windRotateBeginVelocity(0.0f), windRotateCoff(0.0f), windRotateMaxCoff(0.0f)
    {
    }

    float windRotateBeginVelocity; /* +0x0 */
    float windRotateCoff;          /* +0x4 */
    float windRotateMaxCoff;       /* +0x8 */
};

struct WindScale0096e710 { /* derived name */

    WindScale0096e710()
        : windScaleBeginVelocity(0.0f), windScaleCoff(0.0f), windScaleMaxCoff(0.0f),
          windScaleMaxScale(0.0f)
    {
    }

    float windScaleBeginVelocity; /* +0x0 */
    float windScaleCoff;          /* +0x4 */
    float windScaleMaxCoff;       /* +0x8 */
    float windScaleMaxScale;      /* +0xc */
};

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
          airResistRange(0.0f)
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
    WindRotate0096e710 windRotate; /* +0x64 */
    WindScale0096e710 windScale;   /* +0x70 */
};

/* The class whose vtable is at 0x16b0cf0
 * (config/vtables.derived.base.txt, stored by FUN_00923ef0): "TricoWindNormal" (regs
 * FUN_0092ddb0 0x93708e: 0x80 bytes, parent ParticleWindObjectInformation). Slots 0 and 1 are
 * the destructors folded with Object016b10c8's (0x1397860, 0x1397980); slot 9 is FUN_009240a0
 * (leaf_009240a0.cpp, written as a free function; not declared here). */
class TricoWindNormal : public ParticleWindObjectInformation, public Params016b0cf0
{
  public:
    TricoWindNormal(const Name &name) : ParticleWindObjectInformation(name) {}

    virtual ~TricoWindNormal();
};

static_assert(sizeof(TricoWindNormal) == 0x80, "TricoWindNormal is registered with 0x80 bytes");

#endif
