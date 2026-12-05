/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016c19c8.h"
#include "tlg_game_vector.h"

/* derived names: FUN_011b60f0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad6370(D_15ca420, false);
Name D_5ad6374(D_15cb5dd, false);
Name D_5ad6378(D_15cb5e6, false);

/* derived name: the name the object is made under (22 characters) */
extern const char D_15c8d1c[23];

/* derived name: the complete constructor (called by the creator
 * FUN_011b1df0): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the fields after the part, then the name set and the pointers
 * after it cleared (FUN_00f6f220's form) */
Object016c19c8::Object016c19c8(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1c0(1), unknown1c4(0), unknown1e0(0),
      unknown1e4(0), unknown260()
{
    unknown1ec = false;
    unknown1f0 = -1;
    unknown1f4 = -1;
    active1f8 = 0;
    unknown1fc = 0;
    name1e8 = Name(D_15c8d1c, false);
    registry = 0;
    unknown218 = 0;
    unknown220 = 0;
}
