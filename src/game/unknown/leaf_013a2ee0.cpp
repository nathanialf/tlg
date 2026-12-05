/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_log.h"
#include "tlg_libc.h"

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

/* derived names: a command line copied and cut into at most 32 words at
 * its spaces */
struct CommandWords013a2ee0 { /* derived name */
    char text[0x400];
    char *words[32];
    int count;
};

/* derived name: a debug command: "quit" with an optional exit code asks the
 * engine to exit and answers 1; any other command answers 0. No caller: its
 * address sits in a table. */
// NONMATCHING: the tokenizer's loop (28/100, 402 bytes against 414): the base
// keeps the word scan's two exits (`test al, al` then `cmp 0x20`) apart with
// the char carried into the outer test as 0 or 0x20, and tests zero inside the
// space run before the space test; the build folds the scan's exits into
// `or cl, 0x20`. The copy, the zeroing, strcmp and the exit request are the base's.
int FUN_013a2ee0(void *self, const char *command) /* derived name */
{
    CommandWords013a2ee0 line;
    for (int i = 0; i < 32; ++i)
        line.words[i] = 0;
    line.count = 0;
    if (command) {
        strcpy(line.text, command);
        char *p = line.text;
        while (*p) {
            while (*p == ' ')
                *p++ = '\0';
            if (*p) {
                line.words[line.count++] = p;
                while (*p && *p != ' ')
                    ++p;
            }
            if (line.count == 32)
                break;
        }
        *p = '\0';
    }
    if (strcmp("quit", line.words[0]) == 0) {
        int code = 0;
        if (line.count >= 2)
            code = _Stoul(line.words[1], 0, 10);
        D_5938c40->requestExit(code);
        return 1;
    }
    return 0;
}
