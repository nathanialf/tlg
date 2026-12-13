/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b4ed0.h"

/* FUN_00b1e630 */
Object016b4ed0::Object016b4ed0(const Name &name) : Object016aed28(name)
{
    name54c = Name("GuideVolume", true);
    name540 = Name("player", true);
    unknown4f8 |= 0x1c;
    unknown4fc.color = 0xfffaafbe;
    unknown4fc.scale = 1.0f;
    name588 = Name("default", true);
}

Object016b4ed0::~Object016b4ed0()
{
    pool.shutdown();
}
