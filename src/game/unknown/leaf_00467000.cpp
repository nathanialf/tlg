/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_links002e1b30.h"
#include "tlg_game_object016b85e0.h"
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
 * the mesh's scale's x and z (times 0.25 with a soldier of kind 3 or 6,
 * else 0.375) of it; with none of them the average itself. Returns 0 */
// NONMATCHING: 954 bytes for 961 in a mini (round 2736B), 224 instructions for 225, all 224 the
// base's but for registers. Left: the guard's address made a third time where no soldier is walked
// (0x4671c6: the seven bytes); the mesh is in r8 here and in r11 in the base (0x467059), the
// soldiers' holder in r10 for r15 (0x46709d), the kind in r15 for r8 (0x467113), counted in r11 for
// r10 (0x4670e5), the soldier in rdx for rsi (0x467100), the countdown in esi for edx (0x4670dd).
int FUN_00467000(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_581fe00))
        return 0;
    /* the type's registered parent is an entity: a node, its position and scale the node's */
    Object016b85e0 *navmesh = static_cast<Object016b85e0 *>(object);
    Object00481ec0 *holder = D_57c9390->world38->soldiers900;
    const int count = holder->soldiers.size();
    if (count == 0)
        return 0;
    SimpleSoldierAi2Ext *chosen = 0;
    if (count == 1) {
        chosen = holder->soldiers[0].get();
    } else {
        Float4A sum(0.0f, 0.0f, 0.0f, 0.0f);
        SimpleSoldierAi2Ext *taken = 0;
        int flagged = 0;
        bool close = false;  /* derived name */
        bool follow = false; /* derived name */
        int counted = 0;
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
            sum.x += soldier->pos.x;
            sum.y += soldier->pos.y;
            sum.z += soldier->pos.z;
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
                const float x = sum.x * scale;
                const float z = sum.z * scale;
                if (chosen) {
                    const float extent =
                        navmesh->scale.z < navmesh->scale.x ? navmesh->scale.z : navmesh->scale.x;
                    const float reach = extent * (!close ? 0.375f : 0.25f);
                    Float4A point(chosen->pos);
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
                    navmesh->setPosition(point);
                } else {
                    navmesh->setPosition(Float4A(x, sum.y * scale, z, 1.0f));
                }
                return 0;
            }
            if (count > 0 && !chosen)
                chosen = holder->soldiers[0].get();
        }
    }
    if (chosen)
        navmesh->setPosition(chosen->pos);
    return 0;
}
