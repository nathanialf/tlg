/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aecc8.h"

/* derived names: the base's constructor (in line, its zeros stored apart
 * because it is defined out of line in leaf_0082f900.cpp), the arrays and
 * the reference made, then emptied again (0x83d068 to 0x83d2b5) */
Object016aecc8::Object016aecc8(const Name &name) : Object0082f900(name)
{
    actionType = 0;
    references50.clear();
    MaterialDefinition.clear();
    intensityMax = 0.0f;
    elevator_assets.clear(0);
    elevator_points.clear();
}
