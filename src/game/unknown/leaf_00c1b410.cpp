/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_hook00c1b410.h"
#include "tlg_game_object00c19c80.h"
#include "tlg_game_type.h"

/* derived name: the list of hooks kept under a type's name, null for none */
static inline HookList00c1b410 *findHooks(HookMap00c1b410 *map, const Type00503fb0 *type)
{
    void *list = 0;
    map->find(type->name.string(), &list);
    return static_cast<HookList00c1b410 *>(list);
}

/* derived names: the hooks of the step's type and of each type it derives
 * from, found in the map of the holder's phase under the type's name, told
 * before the step runs: the step's own type first, each list in order */
void FUN_00c1b410(Holder00c19e60 *holder, Object016b9108 *step, Item0138e140 *state)
{
    HookMap00c1b410 *hooks = 0;
    if (holder->phase >= 0)
        hooks = holder->hooks[holder->phase];
    for (const Type00503fb0 *type = step->type; type; type = type->parent) {
        if (!hooks)
            continue;
        HookList00c1b410 *list = findHooks(hooks, type);
        if (list) {
            for (unsigned i = 0; i < list->size(); ++i)
                list->at(i)->before(holder, step, state);
        }
    }
}

/* derived names: the same lists (at most 16) told after the step has run,
 * in the reverse order: the most basic type first, each list from its last */
void FUN_00c1b520(Holder00c19e60 *holder, Object016b9108 *step, Item0138e140 *state)
{
    if (holder->phase < 0)
        return;
    HookMap00c1b410 *hooks = holder->hooks[holder->phase];
    if (!hooks)
        return;
    HookList00c1b410 *lists[16] = {};
    int found = 0;
    for (const Type00503fb0 *type = step->type; type; type = type->parent) {
        HookList00c1b410 *list = findHooks(hooks, type);
        if (list)
            lists[found++] = list;
    }
    for (int j = found - 1; j >= 0; --j) {
        HookList00c1b410 *list = lists[j];
        for (int i = int(list->size()) - 1; i >= 0; --i)
            list->at(i)->after(holder, step, state);
    }
}
