/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_links002e1b30.h"
#include "tlg_game_mesh00912740.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_soldiers00481ec0.h"
#include "tlg_hks.h"
#include "tlg_lua_bindings.h"
#include "tlg_math.h"

extern Type00503fb0 *D_581fe00; /* derived name: the navigation mesh's type (leaf_003e7120.cpp) */

/* derived names: the script C function "Soldier_SetNavmeshPosition"
 * (FUN_002212a0 registers it through FUN_00c89b70, 0x222f2d): on a
 * navigation mesh (the first argument), the point at +0xf0 set from the
 * soldiers, the flags' bit 0 with it when it changes. One soldier: its
 * position. Else the soldiers whose kind (+0x84 of the record at +0x370)
 * is not -1, 0, 10 or 13 (resting) are averaged; one of kind 5 is taken as it is;
 * otherwise the soldier at +0x10 of the holder (when every soldier counted
 * has a flag of +0x36 or +0x3c set), the one at +0x8, or with a soldier of
 * kind 7 the one at +0x10, and the average is held within the smaller of
 * the mesh's extent's x and z (times 0.25 with a soldier of kind 3 or 6,
 * else 0.375) of it; with none of them the average itself. Returns 0 */
// NONMATCHING: 977 bytes for 961 in a mini (round 2732B). The two switches, the chosen soldier's
// position and the point made of it stand as in the base. Left: the soldiers' holder is kept in the
// frame over the loop here and in r15 in the base (0x46709d), which has the cursor in rbx and reads
// the guard's address again behind the loop (0x4671a9, 0x4671c6); the sums' registers are the other
// way round (0x467186); the test of the kinds 3 and 6 is turned over there (0x467245).
int FUN_00467000(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_581fe00))
        return 0;
    Mesh00912740 *navmesh = static_cast<Mesh00912740 *>(object);
    Object00481ec0 *holder = D_57c9390->world38->soldiers900;
    const int count = holder->soldiers.size();
    if (count == 0)
        return 0;
    SimpleSoldierAi2Ext *chosen = 0;
    if (count == 1) {
        chosen = holder->soldiers[0].get();
    } else {
        float sumX = 0.0f;
        float sumY = 0.0f;
        float sumZ = 0.0f;
        int counted = 0;
        int flagged = 0;
        bool close = false;  /* derived name */
        bool follow = false; /* derived name */
        SimpleSoldierAi2Ext *taken = 0;
        for (int i = 0; i < count; ++i) {
            SimpleSoldierAi2Ext *soldier = holder->soldiers[i].get();
            if (!soldier)
                continue;
            const Handle00acd950 *record = soldier->modes;
            if (record->passedOver())
                continue;
            switch (record->state84) {
            case 3:
            case 6:
                close = true;
                break;
            case 5:
                taken = soldier;
                break;
            case 7:
                follow = true;
                break;
            default:
                break;
            }
            flagged += soldier->state390->unknown36 || soldier->state390->unknown3c;
            ++counted;
            sumX += soldier->pos.x;
            sumY += soldier->pos.y;
            sumZ += soldier->pos.z;
        }
        if (taken) {
            chosen = taken;
        } else {
            if (counted == flagged)
                chosen = holder->unknown10;
            if (!chosen)
                chosen = holder->unknown8;
            if (!chosen)
                chosen = follow ? holder->unknown10 : 0;
            if (counted > 0) {
                const float scale = 1.0f / counted;
                const float x = sumX * scale;
                const float z = sumZ * scale;
                Float4A &target = navmesh->unknownf0;
                if (chosen) {
                    Float4A point(chosen->pos);
                    const float extent = navmesh->extent.z < navmesh->extent.x ? navmesh->extent.z
                                                                               : navmesh->extent.x;
                    const float reach = extent * (close ? 0.25f : 0.375f);
                    float dx = x - point.x;
                    float dz = z - point.z;
                    if (dx < -reach)
                        dx = -reach;
                    else if (dx > reach)
                        dx = reach;
                    if (dz < -reach)
                        dz = -reach;
                    else if (dz > reach)
                        dz = reach;
                    point.x += dx;
                    point.z += dz;
                    if (point.x == target.x && point.y == target.y && point.z == target.z)
                        return 0;
                    target = point;
                } else {
                    const Float4A point(x, sumY * scale, z, 1.0f);
                    if (point.x == target.x && point.y == target.y && point.z == target.z)
                        return 0;
                    target = point;
                }
                navmesh->flags |= 1;
                return 0;
            }
            if (count > 0 && !chosen)
                chosen = holder->soldiers[0].get();
        }
    }
    if (chosen) {
        Float4A &target = navmesh->unknownf0;
        if (target.x != chosen->pos.x || target.y != chosen->pos.y || target.z != chosen->pos.z) {
            target = chosen->pos;
            navmesh->flags |= 1;
        }
    }
    return 0;
}
