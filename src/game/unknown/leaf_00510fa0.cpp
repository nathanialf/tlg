/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab140.h"

/* derived name: the constructor (FUN_00510fa0, called by the creator
 * FUN_00510b30): the base's constructor inlined, then the three types and
 * the folder set in the body */
Object016ab140::Object016ab140(const Name &name) : Object016c7948(name)
{
    graphType = D_57dac00;
    nodeType = D_57dabf0;
    edgeType = D_57dabf8;
    folder = Name("ai", false);
}
