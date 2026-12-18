/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_multibase.h"

/* derived name: what ParticleTextureRotationDependModel adds to ParticleObject, its registered fields named
 * as registered (regs FUN_0092ddb0 0x93c709): a base with no virtual function, constructed
 * before the class's vptr stores, so the creator clears it with the reference at +0x38 in one
 * run (0xb40466: +0x38 to +0x47) and stores the vptrs after */
struct Params016cf4d0 /* derived name */
{
    Params016cf4d0() : alphaRotateMin(0.0f), alphaRotateMax(0.0f), alphaRotateCoff(-1.0f) {}

    float alphaRotateMin;  /* +0x40 */
    float alphaRotateMax;  /* +0x44 */
    float alphaRotateCoff; /* +0x48 */
};

/* derived names: the class whose vtable is at 0x16cf4d0
 * (config/vtables.derived.base.txt, stored by FUN_00b40340): "ParticleTextureRotationDependModel" (regs
 * FUN_0092ddb0 0x93c709: 0x50 bytes, parent ParticleObject, Class137ba70). Slots 0 and 1 are
 * the destructors folded with Object016b10c8's (0x1397860, 0x1397980); slots 5 to 8
 * Class137ba70's. */
class Object016cf4d0 : public Class137ba70, public Params016cf4d0 /* derived name */
{
  public:
    Object016cf4d0(const Name &name) : Class137ba70(name) {}

    virtual ~Object016cf4d0();
};

/* derived name: the type of Object016cf4d0 (ParticleTextureRotationDependModel) */
extern Type00503fb0 *D_5833368;

/* derived name: the creator of Object016cf4d0 (ParticleTextureRotationDependModel), of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x50 bytes are allocated, the
 * creation lock taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax`
 * at 0xb40441) and the object constructed in place: Object016b9108's constructor (0xcb6310)
 * out of line, the rest inlined */
Object016b9108 *FUN_00b40340(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cf4d0));
    D_59458a4.lock();
    D_59458a8 = D_5833368;
    return new (memory) Object016cf4d0(name);
}
