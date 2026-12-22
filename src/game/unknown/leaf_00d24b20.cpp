/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00d24b20.h"
#include "tlg_libc.h"

/* 0xd24b20: the arrays, the names and the reference empty, then every field
 * as at the start of a frame (FUN_00d26810 stores the same for each of the
 * frame's blocks) */
Object00d24b20::Object00d24b20()
{
    view290 = 0;
    held.clear();
    pointer410 = 0;
    items418.removeAll();
    count334 = 0;
    count310 = 0;
    records2c8.removeAll();
    items2b0.removeAll();
    records2e0.removeAll();
    records2f8.removeAll();
    memset(rows370, 0, sizeof(rows370));
    items430.removeAll();
    items3b0.removeAll();
    items3c8.removeAll();
    items3e0.removeAll();
    items3f8.removeAll();
    for (int i = 0; i < 21; ++i)
        passes478[i].removeAll();
    items6b8.removeAll();
    items6d0.removeAll();
    items6e8.removeAll();
    items700.removeAll();
    items718.removeAll();
    for (int i = 0; i < 2; ++i) {
        sorted760[i].removeAll();
        keys730[i].removeAll();
    }
    pointer448 = 0;
    pointer458 = 0;
    items460.removeAll();
    items670.removeAll();
    items688.removeAll();
    items6a0.removeAll();
    flags = 0;
    layerCount = 0;
    unknowna49 = 0;
    unknowna4c = -1;
    unknowna50 = 0xff;
    index794 = -1;
    memset(light7d0, 0, sizeof(light7d0));
    pointer798 = 0;
    next = 0;
    for (int i = 0; i < 4; ++i)
        cascades[i] = 0;
    memset(layers, 0xff, sizeof(layers));
    name790.release();
}

/* 0x13b5a10 */
Object00d24b20::~Object00d24b20() {}
