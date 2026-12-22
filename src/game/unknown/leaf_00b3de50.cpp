/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cf260.h"

/* derived name: the type "ParticleGenerateObjectInformation" (regs.txt:
 * FUN_00b389c0 0xb3d0ca, 0x118 bytes: Object016b5860) the request's target is
 * asked for (0xb3df5d) */
extern Type00503fb0 *D_5832ff8;

/* derived names: slot 9 of the vtable at 0x16b59a0, FUN_00b383d0's shape:
 * under the lock at +0x50, the request's target kept once as the linked
 * object when it is a ParticleGenerateObjectInformation; then a swung
 * particle object (Object016cf260, 0xe8 bytes) made for this set and the
 * request, its levels taken from the set (as its slot 7 takes them again,
 * FUN_01395df0), and returned */
void *TricoParticleSwingSetNormal::slot9(void *context)
{
    const Request016cf260 *request = static_cast<const Request016cf260 *>(context);
    lock50.lock();
    if (!linked) {
        Object016b9108 *target = request->target;
        linked = target && isA(target, D_5832ff8) ? static_cast<Class137ba70 *>(target) : 0;
    }
    lock50.unlock();
    Object016cf260 *object = new Object016cf260(this, *request);
    object->FUN_00b3e370(this);
    return object;
}
