/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mesh00912740.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016a8e30.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_request00912740.h"
#include "tlg_game_vector.h"

/* derived names: FUN_003bd310 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 4 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15680e4[9];
extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57d16f0(D_15ca420, false);
Name D_57d16f4(D_15cb5dd, false);
Name D_57d16f8(D_15cb5e6, false);
/* derived name: a vector of the file's own (pool 0x152b2c0) */
static const Vector4 D_57d15d0(12.0f, 1e+01f, 12.0f, 1.0f);
/* derived name: a vector of the file's own (pool 0x152b2d0) */
static const Vector4 D_57d15e0(0.01f, 1e+01f, 0.01f, 1.0f);
Name D_57d15f0(D_15680e4);

/* the condor's path (its own at +0x560 while debugAnimParallel is set, held
 * for the read; else the Ai2Ext's "DetailPath") moved to the navigation mesh:
 * the mesh is asked for the ground within 5 of the path's BasePos, then
 * within -5 when nothing was found, and the path is moved by the height of
 * what was found when that is more than 0.05 (FUN_00519da0 with this file's
 * VECTOR_W, the identity). Nothing at perform level 1 or without
 * dynamicFitPath. */
void Object016a8e30::fitPath(Object016a8430 *condor)
{
    if (condor->performLevel == 1 || !dynamicFitPath)
        return;
    Object016ab1d8 *path = condor->debugAnimParallel
                               ? Ref00503fb0<Object016ab1d8>(condor->part560).get()
                               : condor->held120.get();
    Object016c7458 down(path->BasePos, 5.0f, 0);
    down.unknown30 = 1;
    FUN_00912740(condor->navmesh.get(), &down);
    if (down.unknown38) {
        const float height = down.unknown40.y - path->BasePos.y;
        if ((height > 0.0f ? height : -height) > 0.05f) {
            FUN_00519da0(path,
                         Float4A(lane(VECTOR_W.v, 0), lane(VECTOR_W.v, 1), lane(VECTOR_W.v, 2),
                                 lane(VECTOR_W.v, 3)),
                         0.0f, height, 0.0f);
        }
    } else {
        Object016c7458 up(path->BasePos, -5.0f, 0);
        FUN_00912740(condor->navmesh.get(), &up);
        if (up.unknown38) {
            const float height = up.unknown40.y - path->BasePos.y;
            if ((height > 0.0f ? height : -height) > 0.05f) {
                FUN_00519da0(path,
                             Float4A(lane(VECTOR_W.v, 0), lane(VECTOR_W.v, 1), lane(VECTOR_W.v, 2),
                                     lane(VECTOR_W.v, 3)),
                             0.0f, height, 0.0f);
            }
        }
    }
}
