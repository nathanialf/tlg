/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_values0052c500.h"

/* derived names: the value of a name and whether there is one: in the
 * scope's own table first and then in the shared one, which a scope of
 * index 0 or one with no table goes to directly */
static int get(const ValueTable0052c500 &table, const Name &name, int *value)
{
    if (ValueEntry0052c500 *entry = table.find(name.index)) {
        *value = entry->value;
        return 1;
    }
    return 0;
}

void FUN_0052c500(const Values0052c500 *self, const Name &name, unsigned scope, int *found,
                  int *value) /* derived name */
{
    if (scope == 0) {
        *found = get(self->values, name, value);
        return;
    }
    ScopeEntry0052c500 *entry = self->scopes.find(scope);
    if (!entry) {
        *found = get(self->values, name, value);
        return;
    }
    *found = get(*entry->values, name, value);
    if (!*found)
        *found = get(self->values, name, value);
}
