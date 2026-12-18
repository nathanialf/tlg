/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_multibase.h"

/* derived name: what ParticleTextureRotation adds to ParticleObject, its registered fields named
 * as registered (regs FUN_0092ddb0 0x93becf): a base with no virtual function, constructed
 * before the class's vptr stores, so the creator clears it with the reference at +0x38 in one
 * run (0xb402c6, 0xb402dd: +0x38 to +0x4f) and stores the vptrs after */
struct Params016cf438 /* derived name */
{
    Params016cf438()
        : rotationOffset(0.0f), rotationOffsetRange(0.0f), rotationVelocity(0.0f),
          rotationVelocityRange(0.0f), rotationCoff(1.0f), rotationLowInitVelocity(1.0f)
    {
    }

    float rotationOffset;          /* +0x40 */
    float rotationOffsetRange;     /* +0x44 */
    float rotationVelocity;        /* +0x48 */
    float rotationVelocityRange;   /* +0x4c */
    float rotationCoff;            /* +0x50 */
    float rotationLowInitVelocity; /* +0x54 */
};

/* derived names: the class whose vtable is at 0x16cf438
 * (config/vtables.derived.base.txt, stored by FUN_00b401a0): "ParticleTextureRotation" (regs
 * FUN_0092ddb0 0x93becf: 0x58 bytes, parent ParticleObject, Class137ba70). Slots 0 and 1 are
 * the destructors folded with Object016b10c8's (0x1397860, 0x1397980); slots 5 to 8
 * Class137ba70's. */
class Object016cf438 : public Class137ba70, public Params016cf438 /* derived name */
{
  public:
    Object016cf438(const Name &name) : Class137ba70(name) {}

    virtual ~Object016cf438();
};

/* derived name: the type of Object016cf438 (ParticleTextureRotation) */
extern Type00503fb0 *D_5833360;

/* derived name: the creator of Object016cf438 (ParticleTextureRotation), of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x58 bytes are allocated, the
 * creation lock taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax`
 * at 0xb402a1) and the object constructed in place: Object016b9108's constructor (0xcb6310)
 * out of line, the rest inlined */
Object016b9108 *FUN_00b401a0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cf438));
    D_59458a4.lock();
    D_59458a8 = D_5833360;
    return new (memory) Object016cf438(name);
}
