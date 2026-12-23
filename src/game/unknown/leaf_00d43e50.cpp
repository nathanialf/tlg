/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_libc.h"

/* derived names: registers a callback unless one of the same name is
 * there (the names compared with strcmp, the count read once before the
 * search: `mov ebx, [r12+0xd0]` serves the search and the append) */
void FUN_00d43e50(Member05938c40_38 *self, const char *name, int kind, Load00d43e50 function)
{
    const unsigned count = self->callbacks.size();
    for (unsigned i = 0; i < count; ++i)
        if (strcmp(name, self->callbacks.at(i).name) == 0)
            return;
    Callback00d43e50 callback = {name, kind, function};
    self->callbacks.push(callback);
}

/* in line where texture() is, by the link */
bool Member05938c40_38::find(const Name &name, Object016b9108 *&object)
{
    Object016b9108 *named = static_cast<Object016b9108 *>(D_17ac870[name.index].record18);
    Object016b9108 *found;
    if (named && ((named->flags16 & 4) || threadMayUse())) {
        found = named;
    } else {
        found = 0;
        if (!FUN_00d44120(this, &found, name, 0) || !found)
            return false;
    }
    object = found;
    return true;
}

/* in line at every place that asks, by the link: FUN_00c32940 (0xc34fcd,
 * 0xc35165, 0xc352f5, 0xc354c9, 0xc356d9, 0xc358d5), FUN_00c26120
 * (0xc26933) and FUN_00c67530 (0xc67a5b). The manager's own file defines it:
 * at 0xc358d5 the asking file sees a call's answer (the reference made of it
 * is raised in line and one call stands behind the raise and the released
 * mark, 0xc359be to 0xc359ff), and the link the answer's three sources (the
 * name handed on is read again after the release, 0xc35a9c) */
Object016b9108 *Member05938c40_38::texture(const Name &name)
{
    Object016b9108 *object;
    if (find(name, object))
        return object;
    return textures.whiteTexture.get();
}
