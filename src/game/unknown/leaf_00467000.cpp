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
// NONMATCHING: 922 bytes for 961 in a mini with func_00503fb0.cpp (round 1860C, 5 compiles; every
// block and call the base's but these). The clamps of the offset are the base's branches now
// (statements `if (d < -reach) d = -reach; else if (d > reach) d = reach;`, one join for both arms
// as 0x467273..0x46729b). Left: (a) the switch after resting() is ONE table over 3..13 here; the base
// has it twice with the same targets (0x15582e0: 3..13, 13 the loop's next soldier, reached where
// the state plus one is above 11; 0x155830c: 3..7, reached where resting()'s bit test failed), so on
// the in-range path the range is known and the switch is a copy of its own; not a second source
// switch (both copies hold the same three actions); what makes the copy is not found; (b) the
// registers that follow from it (the base's two table bases in r12 and r14, the soldiers' cursor in
// rbx and the guard's address made again after the loop, 0x4671a9).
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
    Object00431030 *chosen = 0;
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
        Object00431030 *taken = 0;
        for (int i = 0; i < count; ++i) {
            Object00431030 *soldier = holder->soldiers[i].get();
            if (!soldier)
                continue;
            const Record00431030 *record = soldier->unknown370;
            if (record->resting())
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
            case 13:
                continue;
            default:
                break;
            }
            flagged += soldier->unknown390->unknown36 || soldier->unknown390->unknown3c;
            ++counted;
            sumX += soldier->position50.x;
            sumY += soldier->position50.y;
            sumZ += soldier->position50.z;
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
                    const Float4A &position = chosen->position50;
                    const float extent = navmesh->extent.z < navmesh->extent.x ? navmesh->extent.z
                                                                               : navmesh->extent.x;
                    const float reach = extent * (close ? 0.25f : 0.375f);
                    float dx = x - position.x;
                    float dz = z - position.z;
                    if (dx < -reach)
                        dx = -reach;
                    else if (dx > reach)
                        dx = reach;
                    if (dz < -reach)
                        dz = -reach;
                    else if (dz > reach)
                        dz = reach;
                    const Float4A point(dx + position.x, position.y, dz + position.z, position.w);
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
        if (target.x != chosen->position50.x || target.y != chosen->position50.y ||
            target.z != chosen->position50.z) {
            target = chosen->position50;
            navmesh->flags |= 1;
        }
    }
    return 0;
}
