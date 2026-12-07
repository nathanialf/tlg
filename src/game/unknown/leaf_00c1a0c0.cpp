/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_module00cb57e0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b8040.h"

void FUN_00c1a850(Object016b8040 *object); /* derived name; not traced */

/* derived names: FUN_00c1a0c0. With no name, the behaviour is closed
 * (FUN_00c1a850, a tail call). A behaviour made for another module (its
 * slot 7's name not the object's) is closed first; then, with no module
 * open, the module of the name is opened from the game's pool (FUN_00cb58b0)
 * and its "BhvModuleInitialize" called with the behaviour held so far, the
 * one it leaves taken as the object's own; no module drops the name. */
void Object016b8040::openBehavior()
{
    if (unknown28.index == 0) {
        FUN_00c1a850(this);
        return;
    }
    if (module48) {
        Behavior00c1a0c0 *behavior = behavior50.get();
        if (!behavior || strcmp(unknown28.string(), behavior->moduleName()) != 0)
            FUN_00c1a850(this);
        if (module48)
            return;
    }
    module48 = FUN_00cb58b0(D_5938c40->modules, unknown28.string(), 1);
    if (!module48) {
        unknown28.release();
        return;
    }
    const Module00cb57e0 *module = module48->module;
    void (*initialize)(Behavior00c1a0c0 **) = 0;
    for (size_t i = 0; i < module->functionCount; i++) {
        if (strcmp("BhvModuleInitialize", module->functions[i].name) == 0) {
            initialize =
                reinterpret_cast<void (*)(Behavior00c1a0c0 **)>(module->functions[i].function);
            break;
        }
    }
    Behavior00c1a0c0 *behavior = behavior50.get();
    initialize(&behavior);
    if (behavior)
        behavior->owner28 = this;
    behavior50.set(behavior);
}
