/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b4ce0.h"
#include "tlg_game_object016b6b30.h"

/* derived names: the spells' guide started (FUN_00a5e250's object calls it
 * three times): when the held object names a guide's entry with a count
 * left, the entry is shown where the guide's level reaches the entry's,
 * the name is kept at +0x48e00 and the last "SpellSystem" taken out of the
 * guide's fade (remove(), in line: the loop is left behind its one removal,
 * 0xb622df; FUN_00b61f90's fadeOut() is its converse) */
// NONMATCHING: 379 vs 481 bytes (round 2920F, d1107): remove() (FUN_00b16a90, leaf_00b16a90.cpp) stays a
// call, where the base has it in line with its last argument false (0xb62258 to 0xb622fb).
void Object016b6b30::startGuide()
{
    const Name &name = held48e10.get()->enable_guide;
    if (name.index == 0)
        return;
    Entry016b4ce0 *entry = Entry016b4ce0::of(FUN_01390e90(D_581e3a8, name));
    if (!entry || entry->countC8 <= 0)
        return;
    Object016b4ce0 *guide = D_581e3a8;
    if (Entry016b4ce0 *shown = Entry016b4ce0::of(FUN_01390e90(guide, name))) {
        if (guide->level() >= shown->levelD4)
            FUN_013907f0(guide, shown, true);
    }
    name48e00 = name;
    D_581e3a8->remove(Name("SpellSystem"), false);
}
