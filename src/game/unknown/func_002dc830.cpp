/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object016a8178.h"
#include "tlg_math.h"

/* derived names: FUN_002dc830 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15638ce[19];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57cbc40(D_15cb5dd, false);
Name D_57cbc44(D_15cb5e6, false);
Name D_57cbb1c(D_15638ce, false);

/* slot 9 (FUN_002dbe30): SimpleAi2Ext's reset first, then the names
 * emptied, the demo cleared, the demo position zero and the demo direction
 * this file's z axis (VECTOR_Z, read as two eight-byte halves and stored
 * lane by lane) */
void Object016a8178::reset()
{
    Object016a9990::reset();
    playingBaseAnimState = Name();
    lastPlayingBaseAnimState = Name();
    isDemoPlaying = 0;
    aiLclDemoPos = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    aiLclDemoDir =
        Float4A(lane(VECTOR_Z.v, 0), lane(VECTOR_Z.v, 1), lane(VECTOR_Z.v, 2), lane(VECTOR_Z.v, 3));
    interestEntityName = Name();
    gazeEntityName = Name();
}
