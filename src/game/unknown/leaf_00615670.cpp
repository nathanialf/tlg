/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0135e680.h"
#include "tlg_game_object05945a38.h"

/* derived name: the type registered "PhysicsShapeSphere" */
extern Type00503fb0 *D_5946d70;

/* FUN_00cf8120 (leaf_00cf8120.cpp): the object handed to the world's
 * collector */
void FUN_00cf8120(Object016b9108 *object);

/* 0x615670: the base built, then its sphere made, a radius of 0.1 given to
 * it, held and handed to the world's collector */
Object016cb358::Object016cb358()
{
    PhysicsShapeSphere *sphere =
        static_cast<PhysicsShapeSphere *>(D_5945a38->object(Name(), D_5946d70));
    sphere->setRadius(0.1f);
    held1e0.set(sphere);
    FUN_00cf8120(held1e0.get());
}
