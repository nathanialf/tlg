/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_multibase.h"

/* derived names: "TricoTextureObjectFactory" (regs FUN_0092ddb0 0x9321a5: 0x40 bytes, parent
 * ParticleObject, Class137ba70): nothing of its own but slot 9, which the class below fills */
class Factory058219f8 : public Class137ba70 /* derived name */
{
  public:
    Factory058219f8(const Name &name) : Class137ba70(name) {}

    virtual int slot9() = 0; /* derived name */
};

/* derived name: what ParticleTextureInformation adds to TricoTextureObjectFactory, its registered
 * fields named as registered (regs FUN_0092ddb0 0x93b201): a base with no virtual function,
 * constructed before the class's vptr stores, so the creator clears it with the reference at
 * +0x38 in one run (0x969c66, 0x969c6c: +0x38 to +0x53) and stores the vptrs after */
struct Params016ccff8 /* derived name */
{
    Params016ccff8() : unknown40(0), unknown44(0), rotationType(0), alphaSync(0), blendOffset(0) {}

    int unknown40;     /* +0x40 */
    int unknown44;     /* +0x44 */
    int rotationType;  /* +0x48 */
    int alphaSync;     /* +0x4c */
    float blendOffset; /* +0x50 */
};

/* derived names: the class whose vtable is at 0x16ccff8
 * (config/vtables.derived.base.txt, stored by FUN_00969b40): "ParticleTextureInformation"
 * (regs FUN_0092ddb0 0x93b201: 0x58 bytes, parent TricoTextureObjectFactory). Slots 0 and 1
 * are the destructors folded with Class16b10c8's (0x1397860, 0x1397980); slots 5 to 8
 * Class137ba70's; slot 9 the library's `return 0` (FUN_000042d0). */
class Object016ccff8 : public Factory058219f8, public Params016ccff8 /* derived name */
{
  public:
    Object016ccff8(const Name &name) : Factory058219f8(name) {}

    virtual ~Object016ccff8();
    virtual int slot9();
};

/* derived name: the type of Object016ccff8 (ParticleTextureInformation) */
extern Type00503fb0 *D_5821a00;

/* derived name: the creator of Object016ccff8 (ParticleTextureInformation), of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x58 bytes are allocated, the
 * creation lock taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax`
 * at 0x969c41) and the object constructed in place: Object016b9108's constructor (0xcb6310)
 * out of line, the rest inlined */
Object016b9108 *FUN_00969b40(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ccff8));
    D_59458a4.lock();
    D_59458a8 = D_5821a00;
    return new (memory) Object016ccff8(name);
}
