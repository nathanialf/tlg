/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_log.h"
#include "tlg_game_object01388080.h"
#include "tlg_libc.h"

/* derived names: a game command run from its text (the script's
 * "luaCommand", FUN_00c8b6b0): its first word, lowered, names the command,
 * which is given the whole text; "help" lists every command's name. Returns
 * what the command returns, 0 for an empty text, "help" or no such
 * command. */
// NONMATCHING: 93 instructions as the base, 363 bytes against 365 (round 2172B): the count is a size_t cut to an
// int for the terminator (`add r13, 0x100000000` each pass, `sar r13, 0x20`). Left: the word's end is one test
// before tolower's EOF test in the base (`or al, 0x20; movzx eax, al; cmp eax, 0x20`, a switch of ' ' and 0);
// here the three compares of the character are one switch, EOF first. The logger's first argument (`xor edi,
// edi` here) is module-only (cookbook 1197).
int FUN_00c52070(Object013b3a80 *game, const char *command) /* derived name */
{
    if (!command[0])
        return 0;
    char name[128];
    size_t count = 0;
    while (command[count] != ' ' && command[count] != '\0') {
        name[count] = tolower(command[count]);
        ++count;
    }
    const int length = static_cast<int>(count);
    name[length] = '\0';
    if (strcmp("help", name) == 0) {
        Commands05938c40 *commands = game->commands;
        for (int i = 0; i < 64; ++i)
            for (CommandEntry05938c40 *entry = commands->buckets[i]; entry; entry = entry->next)
                FUN_00c831d0(0, "%s\n", entry->name);
        return 0;
    }
    Command05938c40 *found = 0;
    if (!FUN_013a2c70(game->commands, name, &found))
        return 0;
    return found->run(command);
}
