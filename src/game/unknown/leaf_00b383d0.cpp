/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_multibase.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016cefb0.h"

/* derived name: the type "ParticleGenerateObjectInformation" (regs.txt:
 * FUN_00b389c0 0xb3d0ca, 0x118 bytes: Object016b5860) the request's target is
 * asked for (0xb384dd) */
extern Type00503fb0 *D_5832ff8;

/* derived names: slot 9 of the vtable at 0x16b57c0 (TricoCollisionNormal):
 * under the lock at +0x48, the request's target kept once as the linked
 * object when it is a ParticleGenerateObjectInformation; then a particle
 * object (Object016cefb0, 0xa0 bytes) made for this information object and
 * the request, and returned */
// NONMATCHING: 626 bytes for 627, 142/157 in a mini (round 2730C). Left: the eight zero bytes at +0x80
// (0xb38600), stored here ahead of the zeros from +0x64 (0xb385f3), in the base behind them; the lock's
// address in r15 and the queue in r12, where the base has r12 and r15 (0xb3840d, 0xb38464)
void *Object016b57c0::slot9(void *context)
{
    const Request016cefb0 *request = static_cast<const Request016cefb0 *>(context);
    lock48.lock();
    if (!linked) {
        Object016b9108 *target = request->target;
        linked = target && isA(target, D_5832ff8) ? static_cast<Class137ba70 *>(target) : 0;
    }
    lock48.unlock();
    return new Object016cefb0(this, *request);
}
