/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_log.h"
#include "tlg_libc.h"
#include "tlg_game_words00c90d90.h"

/* derived names: the engine the pointer at 0x5938c40 holds, as far as its
 * request to exit (the message names Engine::RequestExit) */
struct Engine05938c40 { /* derived name */
    u8 unknown0[0x1f8];
    int exitRequested; /* +0x1f8 */
    int exitCode;      /* +0x1fc */

    void requestExit(int code)
    {
        FUN_00c831d0(this, "--- Engine::RequestExit (%d) ---\n", code);
        exitRequested = 1;
        if (exitCode == 0)
            exitCode = code;
    }
};

extern Engine05938c40 *D_5938c40;

/* derived name: a debug command: "quit" with an optional exit code asks the
 * engine to exit and answers 1; any other command answers 0. No caller: its
 * address sits in a table. */
int FUN_013a2ee0(void *self, const char *command) /* derived name */
{
    Words00c90d90 line;
    if (command)
        line.split(command);
    if (strcmp("quit", line.items[0]) == 0) {
        int code = 0;
        if (line.count >= 2)
            code = _Stoul(line.items[1], 0, 10);
        D_5938c40->requestExit(code);
        return 1;
    }
    return 0;
}
