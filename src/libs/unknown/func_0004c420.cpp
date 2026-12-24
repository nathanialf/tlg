/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

void hknpWorld::FUN_0004c420(hknpBody *body)
{
    hknpMotion &motion = getMotion(body->motionId);
    const int motionId = body->motionId;
    const int bodyId = body->id;
    if (body->nextAttachedBodyId == u32(bodyId)) {
        signals.motionDestroyedSignal.fire(this, motionId);
        motion.firstAttachedBodyId = 0x7fffffff;
        motionManager.FUN_000476a0(motionId);
    } else {
        int prevId = body->nextAttachedBodyId;
        /* The storage is read once ahead of the walk (0x4c485) and again for the
         * second one (0x4c502). That the first read is a statement of its own is
         * inferred from the registers of the walk (rsi, edx, ebx). */
        hknpBody *bodies = bodyManager.bodies.data;
        while (bodies[prevId].nextAttachedBodyId != u32(bodyId)) {
            prevId = bodies[prevId].nextAttachedBodyId;
        }
        hknpBody &prev = bodies[prevId];
        if (&prev == body) {
            motion.firstAttachedBodyId = 0x7fffffff;
        } else {
            prev.nextAttachedBodyId = body->nextAttachedBodyId;
            motion.firstAttachedBodyId = prevId;
        }
        body->nextAttachedBodyId = bodyId;

        if (body->motionId != 0) {
            hknpMotion &oldMotion = motionManager.motions[body->motionId];
            if (oldMotion.solverId != 0x7fffffff) {
                const int firstId = oldMotion.firstAttachedBodyId;
                int id = firstId;
                for (;;) {
                    if (bodyManager.bodies[id].broadPhaseId != 0xffffffff) {
                        break;
                    }
                    id = bodyManager.bodies[id].nextAttachedBodyId;
                    if (id == firstId) {
                        /* Back at the first: no body of the motion is in the broad phase. */
                        motionManager.FUN_00047790(oldMotion, body->motionId);
                        break;
                    }
                }
            }
        }
    }
    body->motionId = 0x7fffffff;
}
