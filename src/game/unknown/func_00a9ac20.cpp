/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_locator00ab1a60.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00a9ac20 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15a70b0[15];

Name D_5829de8(D_15a70b0);
Name D_582a1bc;

/* derived name: the locator's settings put back as its constructor (0xa99d90)
 * leaves the name at +0x23c, the rest cleared, both vectors VECTOR_W (this
 * file's copy, 0x5829df0) and -1 at +0x27c; the module inlines it in
 * FUN_00ab1d60, its one caller */
void Locator00ab1a60::resetSettings()
{
    name23c = D_5829de8;
    unknown240 = 0;
    unknown244 = 0;
    name248 = Name();
    vector250 = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W));
    vector260 = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W));
    unknown270 = 0;
    unknown274 = 0;
    name278 = Name();
    unknown27c = -1;
    unknown280 = 0;
}
