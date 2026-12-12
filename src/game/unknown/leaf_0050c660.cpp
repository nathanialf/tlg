/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b85e0.h"

/* derived names: what FUN_00c57870 finds under the keys at 0x5828e18 (a
 * set, its count at +0x48) and 0x5828e10 (its members, each named at +0xc,
 * its kind at +0x238) */
struct Record0050c660 : Object016b85e0 /* derived name */
{
    int kind; /* +0x238 */
};

extern const Type00503fb0 *D_5828e18; /* derived name: the type of the set */
extern const Type00503fb0 *D_5828e10; /* derived name: the type of its members */

/* derived name: the names of the members of the object's set put in place
 * of the list's (made the set's size), those of kind 0 or 1 only when
 * `kind` asks for one of them, every one for any other value; nothing
 * done without a set or with an empty one */
void FUN_0050c660(Array05943280<Name> *names, Object016b9108 *object, int kind) /* derived name */
{
    Object016b85e0 *set = FUN_00c57870(static_cast<Object016b85e0 *>(object), D_5828e18, 0);
    if (!set || !set->children.size())
        return;
    names->clear(set->children.size());
    int cursor = 0;
    Record0050c660 *member = static_cast<Record0050c660 *>(FUN_00c57870(set, D_5828e10, &cursor));
    if (!member)
        return;
    if (kind == 0) {
        do {
            if (member->kind == 0)
                names->add(member->name);
        } while ((member = static_cast<Record0050c660 *>(FUN_00c57870(set, D_5828e10, &cursor))));
    } else if (kind == 1) {
        do {
            if (member->kind == 1)
                names->add(member->name);
        } while ((member = static_cast<Record0050c660 *>(FUN_00c57870(set, D_5828e10, &cursor))));
    } else {
        do
            names->add(member->name);
        while ((member = static_cast<Record0050c660 *>(FUN_00c57870(set, D_5828e10, &cursor))));
    }
}
