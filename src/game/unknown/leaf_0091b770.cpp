/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_multibase.h"

/* "TricoParticleGeneratorNormal": the class whose vtable is at 0x16b0c50
 * (config/vtables.derived.base.txt, stored by FUN_0091b770): its destructor
 * is its base's (slots 0 and 1 0x137bac0 and 0x137bbe0, as in 0x16b5860),
 * slot 9 its own (FUN_009232e0, which takes Object016cc758's lock at
 * +0x58) */
class Object016b0c50 : public Object016b5860, public Params016b0c50 /* derived name */
{
  public:
    Object016b0c50(const Name &name) : Object016b5860(name) {}

    void *slot9(void *context); /* FUN_009232e0, not traced */
};

/* derived name: the type of Object016b0c50 (TricoParticleGeneratorNormal),
 * left for Object016b9108's constructor (`mov rax, [0x5820440]; mov
 * [0x59458a8], rax` at 0x91b860) */
extern Type00503fb0 *D_5820440;

/* derived name: the creator of Object016b0c50 (TricoParticleGeneratorNormal),
 * FUN_00b386f0's shape (FUN_0091bb60 passes its address to the type registry,
 * lea at 0x923118) */
Object016b9108 *FUN_0091b770(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b0c50));
    D_59458a4.lock();
    D_59458a8 = D_5820440;
    return new (memory) Object016b0c50(name);
}
