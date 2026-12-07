/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived name: records a local variable of a name in the function on top,
 * live from no pc yet; returns its index (Lua's registerlocalvar) */
static inline u16 registerLocal(Object016bb0c0 *self, Name016bb0c0 *name)
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    LocalVariable016bb0c0 local = {name, 0, 0};
    fs->locals.push(local);
    return fs->locals.count - 1;
}

/* derived names: declares a local at an index past the active ones (Lua's
 * new_localvar): the limit of 200 checked, the active indexes and the
 * locals' declared types grown by one when the index is past them, then
 * the local recorded and its declared type kept (the structure only for
 * type 12, -1 for none) */
// NONMATCHING: 1063/1032 in a mini with leaf_00d95b60.cpp: the declared type's branches are the base's, but the base
// keeps a phi of the type (-1 set again on the untyped path, `mov r14d, -1`) and the type in r14d throughout; the build
// spills it. A default slot of -1 with the type set on the typed path folds all three into selects (3 phis allowed).
void FUN_00daba60(Object016bb0c0 *self, Name016bb0c0 *name, int index, int type,
                  void *structure) /* derived name */
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    checkLimit(self, fs->activeCount + index + 1, 200, "local variables");
    if (fs->activeIndexes.count <= fs->activeCount + index) {
        fs->activeIndexes.push();
        fs->parameterTypes.push();
    }
    fs->activeIndexes.at(fs->activeCount + index) = registerLocal(self, name);
    Slot016bb0c0 declared(type, 0, 0);
    if (type != -1) {
        if (type == 12)
            declared.structure = static_cast<Structure016bb0c0 *>(structure);
        declared.unknown10 = 1;
    }
    fs->parameterTypes.at(fs->activeCount + index) = declared;
}
