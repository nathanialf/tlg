/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_log.h"
#include "tlg_libc.h"
#include "tlg_game_module00cb57e0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_words00c90d90.h"

extern Object05938c40 *D_5938c40;

/* derived name: a debug command (FUN_013a2ee0's kind: the line cut into its
 * words): "module <name> load" opens the module of the name from the
 * game's pool (FUN_00cb58b0); any other command on an open module answers
 * 1, "unload" after giving the module back (FUN_00cb5ce0). 1 after the
 * usage with fewer than three words; 0 when the module cannot be loaded or
 * is not open (the messages are facts). */
int FUN_013ad7b0(void *self, const char *command) /* derived name */
{
    Pool00cb5ce0 *modules = D_5938c40->modules;
    Words00c90d90 line(command);
    if (line.size() < 3) {
        FUN_00c831d0(self, "module <name> <command>\n");
        FUN_00c831d0(self, "\tsupported commands are:\n");
        FUN_00c831d0(self, "\t- load   : load module\n");
        FUN_00c831d0(self, "\t- unload : unload module\n");
        FUN_00c831d0(self, "\t- reload : unload module\n");
        return 1;
    }
    const char *action = line.items[2];
    const char *name = line.items[1];
    if (strcmp("load", action) == 0) {
        if (FUN_00cb58b0(modules, name, 0))
            return 1;
        FUN_00c831d0(self, "cannot load module %s\n", name);
        return 0;
    }
    const int index = findModule(modules->used, name);
    ModuleHandle00cb57e0 *module = index >= 0 ? modules->used.at(index) : 0;
    if (!module) {
        FUN_00c831d0(self, "cannot %s module %s: module not found\n", action, name);
        return 0;
    }
    if (strcmp("unload", action) == 0)
        FUN_00cb5ce0(modules, module);
    return 1;
}
