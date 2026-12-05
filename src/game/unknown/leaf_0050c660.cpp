/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

/* derived names: what FUN_00c57870 finds under the keys at 0x5828e18 (a
 * set, its count at +0x48) and 0x5828e10 (its members, each named at +0xc,
 * its kind at +0x238) */
struct Record0050c660 : Object016b9108 /* derived name */
{
    u8 unknown24[0x24];
    unsigned count; /* +0x48 */
    u8 unknown4c[0x1ec];
    int kind; /* +0x238 */
};

extern u64 D_5828e18; /* derived name: the key of the set */
extern u64 D_5828e10; /* derived name: the key of its members */

Record0050c660 *FUN_00c57870(Object016b9108 *object, u64 key, int *cursor); /* derived name */

/* derived name: the names of the members of the object's set put in place
 * of the list's (made the set's size), those of kind 0 or 1 only when
 * `kind` asks for one of them, every one for any other value; nothing
 * done without a set or with an empty one */
void FUN_0050c660(Array05943280<Name> *names, Object016b9108 *object, int kind) /* derived name */
{
    Record0050c660 *set = FUN_00c57870(object, D_5828e18, 0);
    if (!set || !set->count)
        return;
    names->clear(set->count);
    int cursor = 0;
    Record0050c660 *member = FUN_00c57870(set, D_5828e10, &cursor);
    if (!member)
        return;
    if (kind == 0) {
        do {
            if (member->kind == 0)
                names->add(member->name);
        } while ((member = FUN_00c57870(set, D_5828e10, &cursor)));
    } else if (kind == 1) {
        do {
            if (member->kind == 1)
                names->add(member->name);
        } while ((member = FUN_00c57870(set, D_5828e10, &cursor)));
    } else {
        do
            names->add(member->name);
        while ((member = FUN_00c57870(set, D_5828e10, &cursor)));
    }
}
