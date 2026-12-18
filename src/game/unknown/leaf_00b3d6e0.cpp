/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_multibase.h"

/* derived name: what TricoParticleSwingNormal adds to ParticleObject, its registered fields named
 * as registered (regs FUN_0092ddb0 0x94363c): a base with no virtual function, constructed
 * before the class's vptr stores, so the creator clears it with the reference at +0x38 in one
 * run (0xb3d806, 0xb3d80c, 0xb3d816: +0x38 to +0x7b, to isRandom) and stores the vptrs after; the
 * fields registered with kind 6 are three floats */
struct Params016cf090 /* derived name */
{
    Params016cf090()
        : amplitude(), amplitudeRange(), cycle(), cycleRange(), bootTime(), isRandom(1),
          cycleOffset(), cycleOffsetRange()
    {
    }

    float amplitude[3];        /* +0x40 */
    float amplitudeRange[3];   /* +0x4c */
    float cycle[3];            /* +0x58 */
    float cycleRange[3];       /* +0x64 */
    float bootTime[3];         /* +0x70 */
    int isRandom;              /* +0x7c */
    float cycleOffset[3];      /* +0x80 */
    float cycleOffsetRange[3]; /* +0x8c */
};

/* derived names: the class whose vtable is at 0x16cf090
 * (config/vtables.derived.base.txt, stored by FUN_00b3d6e0): "TricoParticleSwingNormal" (regs
 * FUN_0092ddb0 0x94363c: 0x98 bytes, parent ParticleObject, Class137ba70). Slots 0 and 1 are
 * the destructors folded with Object016b10c8's (0x1397860, 0x1397980); slots 5 to 8
 * Class137ba70's. */
class Object016cf090 : public Class137ba70, public Params016cf090 /* derived name */
{
  public:
    Object016cf090(const Name &name) : Class137ba70(name) {}

    virtual ~Object016cf090();
};

/* derived name: the type of Object016cf090 (TricoParticleSwingNormal) */
extern Type00503fb0 *D_58331d8;

/* derived name: the creator of Object016cf090 (TricoParticleSwingNormal), of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x98 bytes are allocated, the
 * creation lock taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax`
 * at 0xb3d7e1) and the object constructed in place: Object016b9108's constructor (0xcb6310)
 * out of line, the rest inlined */
Object016b9108 *FUN_00b3d6e0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cf090));
    D_59458a4.lock();
    D_59458a8 = D_58331d8;
    return new (memory) Object016cf090(name);
}

/* derived names: the class whose vtable is at 0x16cf128
 * (config/vtables.derived.base.txt, stored by FUN_00b3d890): "ParticlePositionSwing" (regs
 * FUN_0092ddb0 0x943a15: 0x98 bytes, parent TricoParticleSwingNormal), nothing of its own.
 * Slots 0 and 1 are the destructors folded with Object016b10c8's (0x1397860, 0x1397980); slots 5
 * to 8 Class137ba70's. */
class Object016cf128 : public Object016cf090 /* derived name */
{
  public:
    Object016cf128(const Name &name) : Object016cf090(name) {}

    virtual ~Object016cf128();
};

/* derived name: the type of Object016cf128 (ParticlePositionSwing) */
extern Type00503fb0 *D_58331e0;

/* derived name: the creator of Object016cf128 (ParticlePositionSwing), as FUN_00b3d6e0 (the
 * type stored at 0xb3d991) */
Object016b9108 *FUN_00b3d890(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cf128));
    D_59458a4.lock();
    D_59458a8 = D_58331e0;
    return new (memory) Object016cf128(name);
}
