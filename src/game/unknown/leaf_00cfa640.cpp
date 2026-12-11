/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_physicsshape.h"

void FUN_00cfa640(PhysicsShapeConvex *self, const Array05943280<Element00cfa640> &elements)
{
    self->vertexList = elements;
    self->flags |= 1;
}
