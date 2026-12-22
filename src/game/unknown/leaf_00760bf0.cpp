/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_matrix01343890.h"
#include "tlg_game_matrix0134ad10.h"
#include "tlg_game_physicsshape.h"
#include "tlg_game_rotation.h"

/* derived names: a physics shape's place in the world: the matrix of a
 * body's rotation and position, the shape's own (its translation, rotation
 * and scale) carried through it, and the two rotations' product. Nothing
 * reads either here (the matrix's last stores 0x760f07 and 0x760f1a, the
 * product made by the call at 0x760f1f). Then the same for each shape of a
 * compound (type 7, 0x760f24), handed the body's rotation and position as
 * they came (0x760f4a). FUN_00786cb0 runs it over the bodies of a scene. */
void FUN_00760bf0(PhysicsShape *shape, const Float4A &rotation, const Float4A &position)
{
    Matrix01343890 world;
    FUN_01343890(&world, rotation, position);
    Matrix01343890 local;
    FUN_0134ad10(&local, shape->rotation, shape->scale, pointAt(shape->translation));
    world = local * world;
    product(rotation, shape->rotation);
    if (shape->shapeType == 7) {
        const PhysicsShapeCompound *compound = static_cast<const PhysicsShapeCompound *>(shape);
        const unsigned count = compound->shapes.size();
        for (unsigned i = 0; i < count; ++i)
            FUN_00760bf0(compound->shapes.at(i).get(), rotation, position);
    }
}
