/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_multibase.h"

/* derived name: what ParticleTextureScroll adds to ParticleObject, its registered fields named
 * as registered (regs FUN_0092ddb0 0x93d54d): a base with no virtual function, constructed
 * before the class's vptr stores, so the creator clears it with the reference at +0x38 in one
 * run (0xb40996, 0xb4099c: +0x38 to +0x63) and stores the vptrs after; the fields registered with
 * kind 5 are two floats */
struct Params016cf568 /* derived name */
{
    Params016cf568()
        : unknown40(0), scrollOffset(), scrollOffsetRange(), scrollVelocity(),
          scrollVelocityRange(), scrollCoff(1.0f), scrollLowInit(0.0f)
    {
        scrollScale[0] = 1.0f;
        scrollScale[1] = 1.0f;
    }

    int unknown40;                /* +0x40 */
    float scrollOffset[2];        /* +0x44 */
    float scrollOffsetRange[2];   /* +0x4c */
    float scrollVelocity[2];      /* +0x54 */
    float scrollVelocityRange[2]; /* +0x5c */
    float scrollScale[2];         /* +0x64 */
    float scrollCoff;             /* +0x6c */
    float scrollLowInit;          /* +0x70 */
};

/* derived names: the class whose vtable is at 0x16cf568
 * (config/vtables.derived.base.txt, stored by FUN_00b40870): "ParticleTextureScroll" (regs
 * FUN_0092ddb0 0x93d54d: 0x78 bytes, parent ParticleObject, Class137ba70). Slots 0 and 1 are
 * the destructors folded with Object016b10c8's (0x1397860, 0x1397980); slots 5 to 8
 * Class137ba70's. */
class Object016cf568 : public Class137ba70, public Params016cf568 /* derived name */
{
  public:
    Object016cf568(const Name &name) : Class137ba70(name) {}

    virtual ~Object016cf568();
};

/* derived name: the type of Object016cf568 (ParticleTextureScroll) */
extern Type00503fb0 *D_5833398;

/* derived name: the creator of Object016cf568 (ParticleTextureScroll), of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x78 bytes are allocated, the
 * creation lock taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax`
 * at 0xb40971) and the object constructed in place: Object016b9108's constructor (0xcb6310)
 * out of line, the rest inlined */
Object016b9108 *FUN_00b40870(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cf568));
    D_59458a4.lock();
    D_59458a8 = D_5833398;
    return new (memory) Object016cf568(name);
}
