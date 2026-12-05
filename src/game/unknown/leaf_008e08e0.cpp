/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0581f4b8.h"
#include "tlg_libc.h"

/* derived name: the list a record's path names read in (not traced) */
void FUN_008d8ed0(const char *path, Object0581f4b8::List *list);

/* derived names: the check list's list for a name: one the set before held
 * under that name is carried into the set in use, else the list of the
 * record "F:<name> | EXT_REC:RigidBodyExt" is read in and added under the
 * name; either way the set's newest list is copied to `out`, and `out` is
 * kept among the lists handed out */
// NONMATCHING: in the module (round 811D) the build calls the local list's destructor (0x134f620)
// where the base holds it in line (0x8e0b5c to 0x8e0c70), the registers following from it; the
// rest is the base's. The question of the containers' members the base calls (tree e's census).
void FUN_008e08e0(Object0581f4b8 *list, const Name &name, Object0581f4b8::List *out)
{
    const int found = list->names[list->previous].indexOf(name);
    if (found >= 0) {
        list->names[list->current].add(list->names[list->previous].at(found));
        FUN_008e36c0(&list->lists[list->current], list->lists[list->previous].at(found));
        *out = list->lists[list->current].at(list->lists[list->current].size() - 1);
    } else {
        char path[0x200];
        sprintf(path, "F:%s | EXT_REC:RigidBodyExt", name.string());
        Object0581f4b8::List loaded;
        FUN_008d8ed0(path, &loaded);
        list->names[list->current].add(name);
        FUN_008e36c0(&list->lists[list->current], loaded);
        *out = list->lists[list->current].at(list->lists[list->current].size() - 1);
    }
    FUN_008e36c0(&list->handedOut, *out);
}
