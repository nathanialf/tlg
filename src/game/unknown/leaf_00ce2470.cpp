/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_collector00ce2470.h"

/* derived names: a shape in no queue (neither link set) is taken into the queue at
 * +0x148 when it is a compound (type 7), with each of its shapes after it (their
 * count read once), into the one at +0x110 otherwise */
void FUN_00ce2470(Collector00ce2470 *collector, const Ref00503fb0<PhysicsShape> &shape)
{
    if (shape.get()->next || shape.get()->pprev)
        return;
    if (shape.get()->shapeType != 7) {
        FUN_013b0c60(&collector->queue110, shape.get());
        return;
    }
    FUN_013b0c60(&collector->queue148, shape.get());
    const PhysicsShapeCompound *compound = static_cast<const PhysicsShapeCompound *>(shape.get());
    const unsigned count = compound->shapes.size();
    for (unsigned i = 0; i < count; ++i)
        FUN_00ce2470(collector, compound->shapes.at(i));
}
