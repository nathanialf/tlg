/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7880.h"

/* 0x7a9a40: lets the node at +0xb0 go, then the base's destructor 0x7a7960
 * as a tail call */
RagdollNodeConstraintParent::~RagdollNodeConstraintParent()
{
    unknownb0.get()->clearUnknown68();
    unknownb0.get()->clearUnknown70();
    if (unknownb0.get()->node)
        FUN_00c5a160(unknownb0.get());
}

/* 0x7abcb0: the same body */
RagdollNodeConstraintDirect::~RagdollNodeConstraintDirect()
{
    unknownb0.get()->clearUnknown68();
    unknownb0.get()->clearUnknown70();
    if (unknownb0.get()->node)
        FUN_00c5a160(unknownb0.get());
}
