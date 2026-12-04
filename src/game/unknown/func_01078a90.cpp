/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_module00cb57e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016c11a8.h"
#include "tlg_game_vector.h"

/* derived names: FUN_01078a90 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). Then the
 * file's module (tlg_game_module00cb57e0.h) is made under the name at
 * 0x15c6b41 with the table of five named functions at 0x16c1230
 * ("ModuleInitialize" to "BhvModuleInitialize"), its destructor registered
 * last (a tail call). The table is not defined here: its function slots
 * hold functions of different types (docs/DECISIONS.md D18). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad0be0(D_15cb5dd, false);
Name D_5ad0be4(D_15cb5e6, false);

/* derived name: the name the object is made under (10 characters) */
extern const char D_15c6b41[11];

/* derived name: the table of the module's named functions */
extern const ModuleFunction00cb57e0 D_16c1230[5];

Module00cb57e0 D_5ad0a90(D_15c6b41, D_16c1230, 5); /* derived name: the file's module */

/* derived name: the complete constructor (called by the creator
 * FUN_010682c0): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the members, then the ints and the name set and the pointers
 * after it cleared */
Object016c11a8::Object016c11a8(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1c4(false)
{
    active1d0 = 0;
    unknown1d4 = 0;
    unknown1c8 = -1;
    name1c0 = Name(D_15c6b41, false);
    registry = 0;
    unknown1f0 = 0;
    unknown1f8 = 0;
}
