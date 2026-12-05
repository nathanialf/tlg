/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016c2fc0.h"
#include "tlg_game_vector.h"

/* derived names: FUN_01299ce0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 8 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca27a[9];
extern const char D_15ca283[10];
extern const char D_15ca28d[10];
extern const char D_15cb21f[8];
extern const char D_15cb254[8];
extern const char D_15cb266[10];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad8700(D_15cb5dd, false);
Name D_5ad8704(D_15cb5e6, false);
Name D_5ad85b0(D_15ca27a, false);
Name D_5ad85b4(D_15ca283, false);
Name D_5ad85b8(D_15ca28d, false);
Name D_5ad85bc(D_15cb266, false);
Name D_5ad85c0(D_15cb254, false);
Name D_5ad85c4(D_15cb21f, false);

/* derived name: the name the object is made under (19 characters) */
extern const char D_15ca246[20];

/* derived name: the complete constructor (called by the creator
 * FUN_01295d00): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the fields after the part, then the name set and the pointers
 * after it cleared (FUN_00f6f220's form) */
Object016c2fc0::Object016c2fc0(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1d8(1), unknown240(0),
      unknown260(_mm_setzero_ps()), unknown270(VECTOR_W.v), unknown280(_mm_setzero_ps()),
      unknown290(VECTOR_W.v), unknown2a8(0), unknown2b0(0), unknown2d0(_mm_setzero_ps()),
      unknown2e0(VECTOR_W.v), unknown2f0(_mm_setzero_ps()), unknown300(VECTOR_W.v), unknown318(0)
{
    unknown1e0 = false;
    unknown1e4 = -1;
    unknown1e8 = -1;
    active1ec = 0;
    unknown1f0 = 0;
    name1dc = Name(D_15ca246, false);
    registry = 0;
    unknown210 = 0;
    unknown218 = 0;
}
