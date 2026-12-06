/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aea40.h"
#include "tlg_game_object016aeab0.h"

/* derived names: FUN_00822250 (called at 0x8221a7 and 0x822387, the node's
 * destructors) and FUN_00822600 (called at 0x822457, the edge's destructor,
 * and by 0x823bb0's removal of an edge) each give up the pool their
 * object's reference at +0x240 or +0x250 holds (PoolRef01343090::shutdown(),
 * inlined), then pass the object to FUN_00c57220 (a tail call). */
void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

void Object016aea40::FUN_00822250() /* derived name */
{
    pool240.shutdown();
    FUN_00c57220(this);
}

void Object016aeab0::FUN_00822600() /* derived name */
{
    pool250.shutdown();
    FUN_00c57220(this);
}
