/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived name: records a local variable of a name in the function on top,
 * live from no pc yet; returns its index (Lua's registerlocalvar) */
static inline u16 registerLocal(Object016bb0c0 *self, HksString *name)
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    HksLocalVariable local = {name, 0, 0};
    fs->locals.push(local);
    return fs->locals.count - 1;
}

/* derived names: declares a local at an index past the active ones (Lua's
 * new_localvar): the limit of 200 checked, the active indexes and the
 * locals' declared types grown by one when the index is past them, then
 * the local recorded and its declared type kept (the structure only for
 * type 12, -1 for none) */
void FUN_00daba60(Object016bb0c0 *self, HksString *name, int index, int type,
                  void *structure) /* derived name */
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    checkLimit(self, fs->activeCount + index + 1, 200, "local variables");
    if (fs->activeIndexes.count <= fs->activeCount + index) {
        fs->activeIndexes.push();
        fs->parameterTypes.push();
    }
    fs->activeIndexes.at(fs->activeCount + index) = registerLocal(self, name);
    Slot016bb0c0 declared(-1, 0, 0);
    if (type != -1) {
        if (type == 12)
            declared.structure = static_cast<HksStructurePrototype *>(structure);
        declared.type = type;
        declared.unknown10 = 1;
    }
    fs->parameterTypes.at(fs->activeCount + index) = declared;
}
