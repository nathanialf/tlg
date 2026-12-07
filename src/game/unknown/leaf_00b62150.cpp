/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b4ce0.h"
#include "tlg_game_object016b6b30.h"

/* derived names: what the spells hold at +0x48e10, as far as the name of
 * the guide's entry at +0x94; the class is not traced */
struct Spell00b62150 : Object016b9108 { /* derived name */
    u8 unknown24[0x70];
    Name guide94; /* +0x94 */
};

/* derived names: the spells' guide started (FUN_00a5e250's object calls it
 * three times): when the held object names a guide's entry with a count
 * left, the entry is shown where the guide's level reaches the entry's,
 * the name is kept at +0x48e00 and every "SpellSystem" taken out of the
 * guide's fade (remove(), inlined: FUN_00b61f90's fadeOut() is its
 * converse) */
// NONMATCHING: in a mini with leaf_00b16a90.cpp the code up to the fade's names is the base's
// (5/119 counted, 382 bytes for 481): remove() stays a call; the base has it inlined with every
// true (one loop, last first, FUN_002db3e0 out of line, +0xb8 cleared when none are left). What
// lets the link's inliner take its 318 bytes here and not at 0x8755a2 is the lead (not compiled).
void Object016b6b30::startGuide()
{
    const Name &name = static_cast<Spell00b62150 *>(held48e10.get())->guide94;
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
    D_581e3a8->remove(Name("SpellSystem"), true);
}
