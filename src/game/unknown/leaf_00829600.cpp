/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_log.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016aeb28.h"

/* slot 5 of the manager of the graphs (tlg_game_object016aeb28.h): run once
 * a frame */
void Object016aeb28::slot5()
{
    const float elapsed = D_5938c40->edt;
    if (!(flags98 & 1)) {
        if (flags98 & 2) {
            FUN_008293f0(namec0.string());
            FUN_00c831d0(this, "reserveName = %s\n", namec0.string());
            flags98 &= ~2;
        }
        flags98 |= 1;
    }
    paths.lock.lock();
    for (int i = paths.size(); i > 0; --i) {
        Object016c7948 *path = paths.at(i - 1).get();
        if (!(path->unknown24 & 1))
            paths.removeUnordered(i - 1);
        else
            path->slot11(elapsed);
    }
    paths.lock.unlock();
    timed0 += elapsed;
}
