/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b4ce0.h"
#include "tlg_game_object016b6b30.h"

/* derived names: the spells' guide finished (FUN_00a5ede0 and FUN_00b61cc0
 * call it): when the spells hold the name of a guide's entry (+0x48e00),
 * the guide counts that entry down and hides it where the guide's level
 * reaches the entry's, fades out the entries for "SpellSystem" over half a
 * second, and the name is let go. */
void Object016b6b30::finishGuide()
{
    if (name48e00.index == 0)
        return;
    Object016b4ce0 *guide = D_581e3a8;
    guide->countDown(name48e00);
    if (Entry016b4ce0 *entry = Entry016b4ce0::of(FUN_01390e90(guide, name48e00))) {
        if (guide->level() >= entry->levelD4)
            FUN_013907f0(guide, entry, false);
    }
    guide->fadeOut(Name("SpellSystem"), 0.5f);
    name48e00.release();
}
