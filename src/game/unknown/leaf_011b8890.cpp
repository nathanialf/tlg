/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_item011b62f0.h"

/* derived names: a copy of FUN_010a0730 (leaf_010a0730.cpp, where it is
 * described): an empty key of 21 takes the value of the nearest set key
 * before it, then of the nearest after it. NOINLINE (D106): its one site
 * (FUN_011b6430, 0x11b666b) is a call in the base, as the copy's one is
 * (0x109e535), and this build inlines it there. */
NOINLINE void FUN_011b8890(Item011b62f0 *items) /* derived name */
{
    float last = 0.0f;
    int found = 0;
    for (int i = 0; i < 21; ++i) {
        if (items[i].state != 0) {
            last = items[i].point.y;
            found = 1;
        } else if (found) {
            items[i].state = 2;
            items[i].point.y = last;
        }
    }
    last = 0.0f;
    found = 0;
    for (int i = 20; i >= 0; --i) {
        if (items[i].state != 0) {
            last = items[i].point.y;
            found = 1;
        } else if (found) {
            items[i].state = 2;
            items[i].point.y = last;
        }
    }
}
