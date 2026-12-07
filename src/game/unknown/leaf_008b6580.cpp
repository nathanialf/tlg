/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bda38.h"
#include "tlg_game_owner008b6090.h"

/* derived name: the object an entry names found, or made, in the record
 * (not traced; leaf_00caaf40.cpp) */
int FUN_00d44120(Member05938c40_38 *record, Object016b9108 **found, const Name &entry, int mode);

/* derived names: whether the owner holds its object: with a name, the
 * object held already, else the one the name names (of the type the
 * pointer at 0x581f038 holds) taken, else one made for the name; with no
 * name, an owner that held one lets everything go (its names, its lists,
 * its groups through FUN_008b6090 and the reference at +0x70) and gives 0 */
// NONMATCHING: in the module (round 811D) 996 bytes against 998, registers the base's: the base
// tests the reference after each set with `cmp qword [r14], 0` and returns through one block of
// `mov r15d, 1` (0x8b693e) and one of 0; the build ends in `setne` and loads the reference into rbx
// at 0x8b6864. Round 816D: early `return 1` after each test, the last as `!= 0` or as `if (get())
// return 1; return 0;`, still ends in `setne` (single unit): the select is formed whatever the
// spelling; next: what keeps the return block's phi of constants (another value live into it).
int FUN_008b6580(Owner008b6090 *owner)
{
    if (owner->name94.index != 0) {
        if (!owner->object98.get()) {
            owner->object98.set(findNamed<Object008b6090>(owner->name94, D_581f038));
            if (!owner->object98.get()) {
                Object016b9108 *made = 0;
                FUN_00d44120(D_5938c40->unknown38, &made, owner->name94, 0);
                owner->object98.set(static_cast<Object008b6090 *>(made));
            }
        }
        return owner->object98.get() != 0;
    }
    if (owner->unknown4c == 0)
        return 0;
    owner->unknown4c = 0;
    owner->unknown50 = -1;
    owner->name7c.release();
    owner->name78.release();
    owner->refsA8.clear(0);
    owner->namesC0.clear(0);
    owner->unknown198 = 0;
    FUN_008b6090(owner);
    owner->held70.clear();
    return 0;
}
