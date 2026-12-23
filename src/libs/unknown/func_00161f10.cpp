/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* Posts what the solver found of a body pair's contact to the world's event
 * dispatcher (both posts of 0x161cc0). derived name. */
static void postContactImpulses(CommandOwner00171180 *context, /* derived name */
                                const SolverCallbackInput001623a0 *input, u8 typeA, u32 idA,
                                u8 typeB, u32 idB, u8 status, const Vec4 *contactImpulses,
                                float frictionFactor)
{
    BodyPairEvent00161f10 event(typeA, idA, typeB, idB);
    event.record = input->record;
    event.status = status;
    event.frictionFactor = frictionFactor;
    event.impulses = *contactImpulses;
    context->dispatcher->exec(event);
}

void Modifier16a4fa0::FUN_00161cc0(CommandOwner00171180 *context,
                                   const SolverCallbackInput001623a0 *input,
                                   const Vec4 *contactImpulses, float frictionFactor) const
{
    hknpManifoldCollisionCache *cache = input->collisionCache;
    const int numPoints = FUN_000348c0(input->record);
    const u32 bodyIdA = FUN_00010650(input->record);
    const u32 bodyIdB = FUN_00034840(input->record);
    if (FUN_00034890(input->record)) {
        return;
    }
    const int pointMask = (1 << numPoints) - 1;
    const int pushing =
        _mm_movemask_ps(_mm_cmplt_ps(_mm_setzero_ps(), *contactImpulses)) & pointMask;
    if (cache) {
        const u16 flags = cache->flags22;
        const bool wasPushing = (flags & 1) != 0;
        const u16 newFlags = pushing ? (flags | 1) : (flags & ~1);
        cache->flags22 = newFlags;
        const int change = wasPushing * 2 + (pushing != 0);
        switch (change) {
        case 0:
            return;
        case 1:
            cache->flags22 = newFlags & ~6;
            break;
        case 2:
            if (!(newFlags & 4)) {
                return;
            }
            break;
        case 3:
            if (!(newFlags & 2)) {
                return;
            }
            break;
        }
        const hknpBody *bodies = context->bodyView->bodies;
        postContactImpulses(context, input, bodies[bodyIdA].byte7f, bodies[bodyIdA].id,
                            bodies[bodyIdB].byte7f, bodies[bodyIdB].id, u8(change), contactImpulses,
                            frictionFactor);
    } else if (pushing) {
        const hknpBody *bodies = context->bodyView->bodies;
        postContactImpulses(context, input, bodies[bodyIdA].byte7f, bodies[bodyIdA].id,
                            bodies[bodyIdB].byte7f, bodies[bodyIdB].id, 4, contactImpulses,
                            frictionFactor);
    }
}

void Modifier16a4fa0::FUN_00161f10(CommandOwner00171180 *context, const void *sharedData,
                                   const hknpCdBody *cdBodyA, const hknpCdBody *cdBodyB,
                                   const hknpManifoldCollisionCache *cache) const
{
    if ((cache->flags22 & 5) == 5) {
        BodyPairEvent00161f10 event(cdBodyA->body->byte7f, cdBodyA->body->id, cdBodyB->body->byte7f,
                                    cdBodyB->body->id);
        context->dispatcher->exec(event);
    }
}
