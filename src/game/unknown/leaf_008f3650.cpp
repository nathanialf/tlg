/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_renderable008f3650.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_581fa40; /* derived name: the water target's class (leaf_008f3510.cpp) */

/* the script C function "CustomWaterTarget_SetupRenderable" (registered at
 * 0x9007c1 with its usage "CustomWaterTarget_SetupRenderable(waterTarget,
 * renderable)"): with at least two arguments, the first of the water
 * target's class and the second of the renderable's, the water target is
 * given the renderable and the renderable the water target; pushes true and
 * returns 1, else 0. The C function's own name is unknown. */
// NONMATCHING: the build has a third zero of the result after the second read; the base zeroes
// r15d at entry and after the first read only (0x8f36ba) and holds it across the second call.
// Single-unit the result is in eax (43/172, 673 B for 669); round 1659E measured this form in a
// mini with func_00503fb0.cpp at 669 B, all but the one extra zero. The mechanism, the two forms measured equal (one refused, one not shown by
// the bytes) and what remains are in leaf_008f3510.cpp's note (the same shape); round 1661E.
int FUN_008f3650(lua_State *state) /* derived name */
{
    int results = 0;
    if (argumentCount(state) >= 2) {
        Object016b9108 *object;
        ArgumentReader00c8c290 first(state);
        FUN_00c8c290(&first, &object);
        if (object && object->isKindOfInLine(D_581fa40)) {
            WaterTarget008f3650 *waterTarget = static_cast<WaterTarget008f3650 *>(object);
            ArgumentReader00c8c290 second(state, 1);
            FUN_00c8c290(&second, &object);
            if (object && object->isKindOfInLine(D_5948180)) {
                Renderable008f3650 *renderable = static_cast<Renderable008f3650 *>(object);
                waterTarget->setRenderable(Ref00503fb0<Renderable008f3650>(renderable));
                renderable->waterTarget.set(waterTarget);
                pushBoolean(state, true);
                results = 1;
            }
        }
    }
    return results;
}
