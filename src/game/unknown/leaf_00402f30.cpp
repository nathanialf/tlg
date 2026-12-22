/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016a96d0.h"

/* derived names: with the source's list, +0x1b0 says whether its first item's
 * kind is 0x24 to 0x26 and +0x1b8 whether it is 1 (both cleared first, and
 * left clear without a list); +0x1b4 whether +0x1b0 was set before and no
 * longer is. Then slot 28. */
void Object016a96d0::slot24(const Source00a8fd10 *source)
{
    const int was = isDemoPlaying;
    isDemoPlaying = 0;
    unknown1b8 = 0;
    if (const Holder00a8fd10 *holder = source->holder) {
        isDemoPlaying = holder->isDemoPlaying();
        unknown1b8 = holder->isKind1();
    }
    onDemoEnd = was && !isDemoPlaying;
    slot28(source);
}
