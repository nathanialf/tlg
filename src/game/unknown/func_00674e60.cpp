/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_gcpath.h"
#include "tlg_game_jointpoint.h"
#include "tlg_game_name.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00674e60 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5812f00(D_15cb5dd, false);
Name D_5812f04(D_15cb5e6, false);

extern const char D_15c8db4[7];  /* "Condor" */
extern const char D_15ca367[8];  /* "jt_Root" */
extern const char D_15ca408[10]; /* "jt_Origin" */
extern const char D_15cb21f[8];  /* "jt_Head" */

// NONMATCHING: 17/238 in the module, 1060 bytes for 1085 (round 1628C, 1 compile): the blocks, the
// points carried in integer registers and the names' indices kept in registers across FUN_00613520 are
// the base's. Left: register assignment: the base holds this in r14 and spills the cameras' record to
// [rbp-0x58] on each path (frame 0x38), here this is r15 and the record stays in r14 (frame 0x28).
void GcPath::FUN_00674a20()
{
    Cameras057c9390 *cameras = D_57c9390->cameras40;
    if (!targetName.index) {
        top = jointPoint(cameras, 0, Name(D_15cb21f));
        origin = jointPoint(cameras, 0, Name(D_15ca408));
    } else if (strstr(targetName.string(), D_15c8db4)) {
        top = jointPoint(cameras, 1, Name(D_15ca367));
        origin = jointPoint(cameras, 1, Name(D_15ca408));
    }
    middle = origin;
    middle.y = (origin.y + top.y) * 0.5f;
}
