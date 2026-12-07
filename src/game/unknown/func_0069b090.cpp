/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_pointingcamera.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0069b090 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 5 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c627c[41];
extern const char D_15c62a5[40];
extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_58143b0(D_15cb5dd, false);
Name D_58143b4(D_15cb5e6, false);
Name D_58143b8(D_15c627c);
Name D_58143bc(D_15c62a5);
Name D_58143c0(D_15ca420, false);

/* PointingCamera's constructor (tlg_game_pointingcamera.h): Object016c7d08
 * with index 3, the members in their order, the three objects at +0x530 by
 * their constructor (FUN_00615670), then slot 5, Init, through the vtable */
// NONMATCHING: 82 of 139, the size equal: VECTOR_W's eight copies read each 64-bit half right
// before its two stores in the base where setLanes reads both halves first (cookbook 18022, open);
// and +0x304/+0x330 are zeroed by memsets MemCpyOpt makes in PointingCamera's constructor (placed
// before the 3 at +0x3d4) where here Object016cb5f0's own constructor makes them (before +0x350).
PointingCamera::PointingCamera(const Name &name)
    : Object016c7d08(name, 3), unknown350(0), unknown4e0(0.0f, 0.0f, 0.0f, 0.0f),
      unknown4f0(0.0f, 0.0f, 0.0f, 0.0f), unknown500(0.0f, 0.0f, 0.0f, 0.0f), unknown510(0)
{
    Init();
}
