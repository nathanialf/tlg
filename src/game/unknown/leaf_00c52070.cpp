/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_log.h"
#include "tlg_game_object01388080.h"
#include "tlg_libc.h"

/* derived names: a game command run from its text (the script's
 * "luaCommand", FUN_00c8b6b0): its first word, lowered, names the command,
 * which is given the whole text; "help" lists every command's name. Returns
 * what the command returns, 0 for an empty text, "help" or no such
 * command. */
// NONMATCHING: 324 bytes against 365: the word's copy. The base keeps an int length that is not widened
// (`add r13, 0x100000000` each pass, `sar r13, 0x20` for the terminator) beside a 64-bit index from 1
// (`mov byte [rbp+rbx-0xb1], al`, `mov cl, [r12+rbx]`), five saved registers with the game spilled; an
// int index (widened by IndVarSimplify) and this pointer walk (the length a pointer difference) both
// give one 64-bit index, an unsigned counter one 32-bit one (`lea eax, [rbx+1]`); the base's end test is
// one compare (`or al, 0x20; movzx eax, al; cmp eax, 0x20`) where these give two. The help list and the lookup are the base's but for registers; the logger's
// first argument (`xor edi, edi` here) is module-only (cookbook 1197)
int FUN_00c52070(Object05938c40 *game, const char *command) /* derived name */
{
    if (!command[0])
        return 0;
    char name[128];
    const char *p = command;
    for (; *p != ' ' && *p != '\0'; ++p)
        name[p - command] = tolower(*p);
    const int length = p - command;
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
