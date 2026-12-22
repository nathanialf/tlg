/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object016c3120.h"

/* derived names: FUN_012a73d0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad8d80(D_15cb5dd, false);
Name D_5ad8d84(D_15cb5e6, false);

/* derived name: the name the object is made under */
extern const char D_15ca344[24];

/* FUN_0129ea30: the members made, the tail's track with ten keys, then the
 * object's own state and its name */
Object016c3120::Object016c3120(const Name &name)
    : Object00c1b7f0(name), unknown194(), Disp2D(0), Disp3D(0), DispPose(0),
      _pulse_sight_chase_level(4.0f)
{
    unknown1d4 = false;
    unknown1d8 = -1;
    unknown1dc = -1;
    active1e0 = 0;
    unknown1e4 = 0;
    name1d0 = Name(D_15ca344, false);
    registry = 0;
    unknown200 = 0;
    unknown208 = 0;
}
