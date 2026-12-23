/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_57d4a68; /* derived name: the soldier component's type */

/* derived names: the two actions the request names (func_00470450.cpp
 * defines them) */
extern Name D_57d57f0;
extern Name D_57d57f4;

/* derived name: the distance of two points on the ground plane (the script
 * function "Ai2GetDistanceXZ", FUN_002a50a0, works out the same) */
static inline float distanceXZ(const Float4A &a, const Float4A &b)
{
    const float dx = a.x - b.x;
    const float dz = a.z - b.z;
    return sqrtf(dx * dx + dz * dz);
}

/* the script C function "Soldier_RequestAction" (FUN_002212a0 registers it):
 * for a node of the type D_5939080 points to (or one derived from it) with a
 * component of the type D_57d4a68 points to, the action the third argument
 * names is requested of the component: D_57d57f0 asks for action 1 toward the
 * soldier's own position (kept when the request's state is 1 and the point
 * it is at lies within 0.5 of it, on the ground plane), D_57d57f4 for action
 * 2 toward the vector the third argument gives. Pushes whether an action was
 * requested and returns 1. */
int FUN_0046b140(lua_State *state) /* derived name */
{
    int requested = 0;
    if (Object016b9108 *object = nodeArgument(state)) {
        Object01343880 *component = static_cast<Object016b85e0 *>(object)->findComponent(D_57d4a68);
        if (component) {
            SimpleSoldierAi2Ext *soldier = static_cast<SimpleSoldierAi2Ext *>(component);
            Name action = nameArgument(state, 2);
            if (action == D_57d57f0) {
                Part0043c0c0_348 *request = soldier->unknown348;
                const Float4A &position = soldier->pos;
                request->action = 1;
                if (request->unknownd0 != 1 || distanceXZ(request->at, position) > 0.5f)
                    request->target = position;
                requested = 1;
            } else if (action == D_57d57f4) {
                Float4A target;
                ArgumentReader00c8c290 third(state, 2);
                FUN_00c8edb0(&third, &target);
                Part0043c0c0_348 *request = soldier->unknown348;
                request->action = 2;
                request->target = target;
                requested = 1;
            }
        }
    }
    pushBoolean(state, requested);
    return 1;
}
