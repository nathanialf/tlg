/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016a8bc8.h"
#include "tlg_game_vector.h"

/* derived names: FUN_003711a0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57cfe90(D_15cb5dd, false);
Name D_57cfe94(D_15cb5e6, false);
Name D_57cfe98(D_15ca420, false);

/* derived name: FUN_0036c540: the object's state put back: the ints
 * cleared and 3 at +0x50, the aligned vectors zeroed, this file's VECTOR_W
 * and VECTOR_Z copied lane by lane (each through a copy of its four
 * floats: two 8-byte loads, four stores), the name emptied, the entries at
 * +0x100 emptied (their names released, the block kept), +0x118 cleared,
 * the reference at +0x28 emptied by compare-and-swap, then +0x54, +0x30
 * and +0x40 cleared */
void Object016a8bc8::reset()
{
    unknown44 = 0.0f;
    unknown48 = 0.0f;
    unknown4c = 0.0f;
    unknown50 = 3;
    unknown60 = 0;
    unknown70.set(0.0f, 0.0f, 0.0f, 0.0f);
    const Float4Data w = reinterpret_cast<const Float4Data &>(VECTOR_W);
    unknown80 = w;
    unknown90 = 0;
    unknown94 = 0;
    unknown98 = 0;
    unknownA0 = 0;
    unknownB0.set(0.0f, 0.0f, 0.0f, 0.0f);
    const Float4Data z = reinterpret_cast<const Float4Data &>(VECTOR_Z);
    unknownC0 = z;
    nameD0 = Name();
    entries100.removeAll();
    unknown118 = 0;
    held28.clear();
    unknown54 = 0;
    unknown30 = Float4(0.0f, 0.0f, 0.0f, 0.0f);
    unknown40 = 0;
}
