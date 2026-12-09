/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_log.h"
#include "tlg_libc.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_vertexcluster.h"
#include "tlg_game_words00c90d90.h"

extern const Type00503fb0 *D_5945410; /* the type registered as "Modifier" (FUN_00ca4420) */

/* derived name: a debug command (FUN_013a2ee0's kind: the line cut into its
 * words): "modifier <name> <command>" gives the Modifier of the name its
 * command: 1 for "start", 2 for "reset" unless it has one, 3 for "stop".
 * 1 after the usage with fewer than three words and for any command on a
 * Modifier; 0 when the name is not one's (the messages are facts). */
int FUN_013acb60(void *self, const char *command) /* derived name */
{
    Words00c90d90 line(command);
    if (line.size() < 3) {
        FUN_00c831d0(self, "modifier <name> <command> [<type>]\n");
        FUN_00c831d0(self, "\tsupported commands are:\n");
        FUN_00c831d0(self, "\t- start           : start modifier\n");
        FUN_00c831d0(self, "\t- reset           : reset modifier\n");
        FUN_00c831d0(self, "\t- stop            : stop modifier\n");
        return 1;
    }
    const char *name = line.items[1];
    Modifier *modifier = findNamed<Modifier>(Name(Name::intern(name)), D_5945410);
    if (!modifier) {
        FUN_00c831d0(self, "ERROR: %s is not a Modifier\n", name);
        return 0;
    }
    const char *action = line.items[2];
    if (strcmp("start", action) == 0) {
        modifier->command = 1;
    } else if (strcmp("reset", action) == 0) {
        modifier->command = modifier->command != 0 ? modifier->command : 2;
    } else if (strcmp("stop", action) == 0) {
        modifier->command = 3;
    }
    return 1;
}
