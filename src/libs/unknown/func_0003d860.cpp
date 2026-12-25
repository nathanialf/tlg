/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

void hknpMotionWeldTOICommand::FUN_0003d7d0(const hknpWorld *world, Output0002b3b0 *out) const
{
    const int bodyA = FUN_00010650(record);
    const int bodyB = FUN_00034840(record);
    const hknpMotion *motionA =
        &world->motionManager.motions[world->bodyManager.bodies[bodyA].motionId];
    const hknpMotion *motionB =
        &world->motionManager.motions[world->bodyManager.bodies[bodyB].motionId];
    FUN_00034920(record, &world->solverInfo, motionA, motionB, out);
}

/* The distance each point closes over the step, from the two motions'
 * velocities at the points, never less than row 35 of the constant table.
 * The velocities live only here: their end stands ahead of the caller's
 * reads of the allowed distance (0x3d98e) and of the count (0x3d9a0).
 * derived name. */
static inline Vec4 closedDistances(const hknpMotionWeldTOICommand &command, const hknpWorld *world,
                                   const Output0002b3b0 &output) /* derived name */
{
    Vec4 velocities;
    FUN_00040070(&output,
                 &world->motionManager.motions[world->bodyManager.bodies[command.bodyIdA].motionId],
                 &world->motionManager.motions[world->bodyManager.bodies[command.bodyIdB].motionId],
                 &velocities);

    const Vec4 distances = output.distances;
    const Vec4 nextDistances =
        _mm_add_ps(distances, _mm_mul_ps(world->solverInfo.vector20, velocities));
    return _mm_max_ps(_mm_sub_ps(distances, nextDistances), D_14b2060[35]);
}

Vec4 hknpMotionWeldTOICommand::FUN_0003d860(const hknpWorld *world,
                                            const Vec4 &allowedDistance) const
{
    Output0002b3b0 output;
    FUN_0003d7d0(world, &output);

    const Vec4 closed = closedDistances(*this, world, output);

    /* How much of the step each point may close before it reaches the
     * allowed distance: the way to the target over the distance closed,
     * the reciprocal refined by one step. */
    const Vec4 distances = output.distances;
    const Vec4 target = _mm_min_ps(_mm_sub_ps(distances, allowedDistance), D_14b2060[2]);
    const Vec4 r = _mm_rcp_ps(closed);
    const Vec4 invClosed = _mm_mul_ps(r, _mm_sub_ps(_mm_load_ps(D_14b4380), _mm_mul_ps(closed, r)));
    const Vec4 fractions = _mm_mul_ps(_mm_sub_ps(distances, target), invClosed);

    switch (hkMath::min2(output.numEntries, 4)) {
    case 0:
        return D_14b2060[3];
    case 1:
        return horizontalMin<1>(fractions);
    case 2:
        return horizontalMin<2>(fractions);
    case 3:
        return horizontalMin<3>(fractions);
    default:
        return horizontalMin<4>(fractions);
    }
}
