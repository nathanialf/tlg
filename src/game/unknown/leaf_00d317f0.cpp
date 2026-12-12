/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_object00d317f0.h"
#include "tlg_libc.h"

/* FUN_00d317f0: the constructor: the arrays and the sixty-four records
 * made empty, the counts and the cursors cleared, the block at +0x20 made
 * and the last block cleared */
Object00d317f0::Object00d317f0()
    : unknown0(0), unknown8(nullptr), unknown268(0), unknown1bb28(0), unknown1bb30(0),
      unknown1bb38(0), unknown1bb40(0)
{
    unknown4 = 0;
    recordCount = 0;
    unknown10 = 0;
    unknown18 = 0;
    unknown1bb48 = 0;
    unknown1bb50 = 0;
    unknown1bb58 = 0;
    unknown20 = new u64(0);
    memset(&tail, 0, sizeof(tail));
}
