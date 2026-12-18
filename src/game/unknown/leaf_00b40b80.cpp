/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016cf600.h"

/* derived name: what ParticleTextureBlenderSwing adds to ParticleTextureBlender, its registered fields named
 * as registered (regs FUN_0092ddb0 0x93e699): a base with no virtual function, constructed
 * before the class's vptr stores, so the creator clears it with the reference at +0x38 in one
 * run (0xb40ca6, 0xb40cbd: +0x38 to +0x5f) and stores the vptrs after; the pairs registered 0
 * then 1 lie interleaved */
struct Params016cf698 /* derived name */
{
    Params016cf698()
        : blenderAmplitude0(0.0f), blenderAmplitude1(0.0f), blenderAmplitudeRange0(0.0f),
          blenderAmplitudeRange1(0.0f), blenderCycle0(0.0f), blenderCycle1(0.0f),
          blenderCycleRange0(0.0f), blenderCycleRange1(0.0f), blenderCoff(1.0f)
    {
    }

    float blenderAmplitude0;      /* +0x40 */
    float blenderAmplitude1;      /* +0x44 */
    float blenderAmplitudeRange0; /* +0x48 */
    float blenderAmplitudeRange1; /* +0x4c */
    float blenderCycle0;          /* +0x50 */
    float blenderCycle1;          /* +0x54 */
    float blenderCycleRange0;     /* +0x58 */
    float blenderCycleRange1;     /* +0x5c */
    float blenderCoff;            /* +0x60 */
};

/* derived names: the class whose vtable is at 0x16cf698
 * (config/vtables.derived.base.txt, stored by FUN_00b40b80): "ParticleTextureBlenderSwing" (regs
 * FUN_0092ddb0 0x93e699: 0x68 bytes, parent ParticleTextureBlender, Object016cf600). Slots 0 and 1 are
 * the destructors folded with Object016b10c8's (0x1397860, 0x1397980); slots 5 to 8
 * Class137ba70's. */
class Object016cf698 : public Object016cf600, public Params016cf698 /* derived name */
{
  public:
    Object016cf698(const Name &name) : Object016cf600(name) {}

    virtual ~Object016cf698();
};

/* derived name: the type of Object016cf698 (ParticleTextureBlenderSwing) */
extern Type00503fb0 *D_58333a8;

/* derived name: the creator of Object016cf698 (ParticleTextureBlenderSwing), of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x68 bytes are allocated, the
 * creation lock taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax`
 * at 0xb40c81) and the object constructed in place: Object016b9108's constructor (0xcb6310)
 * out of line, the rest inlined */
Object016b9108 *FUN_00b40b80(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cf698));
    D_59458a4.lock();
    D_59458a8 = D_58333a8;
    return new (memory) Object016cf698(name);
}
