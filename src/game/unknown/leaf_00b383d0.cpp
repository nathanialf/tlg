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
// NONMATCHING: 126/157, 626 bytes for 627, in a mini with func_00503fb0.cpp and leaf_0139e0d0.cpp
// (isKindOf inlined there; a call single-unit), round 2068C, 4 compiles. Left: (a) the lock's address
// in r15 and the queue in r12 where the base has r12 and r15 (0xb3840d, 0xb38464); (b) the base loads
// the request's +0x10 pair and stores it at +0x40 BEFORE the class's own vptr stores (0xb38590 to
// 0xb385b3) and stores the zeros +0x64, +0x74, +0x80 in that order (the build: +0x80 first), so its
// zero is `vpxor` after `vpunpcklqdq`. Lead for (b): whether +0x40/+0x48 belong to a base constructed
// before the vptrs (the base at +0x38 has one slot and would hold them at +0x40); not compiled.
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
