/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016a96d0.h"
#include "tlg_game_object016af2d8.h"
#include "tlg_game_object016b6b30.h"
#include "tlg_game_object016bdb18.h"

/* derived names: the spells ended (0xb61cc0), start()'s converse: nothing
 * while none run; the game's time let go again, the player no longer cursed
 * and let go, the dizziness stopped, the menu no longer held back, the guide
 * finished, the parameters let go, the receiver at +0x1b8 drained. The
 * script's "Spell_End" (leaf_00a5ebc0.cpp), FUN_00a5ede0 and FUN_00b611a0
 * call it */
void Object016b6b30::end()
{
    if (!unknown8)
        return;
    unknownc = 0;
    unknown8 = false;
    unknownb = false;
    static_cast<Object00a5e3a0_48df0 *>(held48df0.get())->unknown28 = 1.0f;
    unknown74 = 0;
    unknown70 = 0.0f;
    unknown24 = 0.0f;
    unknown54 = 0.0f;
    unknown58 = 0.0f;
    unknown5c = 0.0f;
    unknown60 = 0.0f;
    D_57c9390->setSpeed(1, 1.0f);
    if (held48e18.get()) {
        static_cast<Object016a96d0 *>(held48e18.get())->names5a8.isCursed = 0;
        held48e18.clear();
    }
    static_cast<Object00a5e3a0_48de0 *>(held48de0.get())->dizziness->unknown250 = 0.0f;
    if (Object016af2d8 *menu = static_cast<Object016af2d8 *>(D_57c9390->menu()))
        menu->unknown9c &= ~1;
    finishGuide();
    held48e10.clear();
    name48e08 = Name();
    unknown78 = 0;
    FUN_01367fa0(held1b8.get());
}
