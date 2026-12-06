/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"

/* derived names: the unit of FUN_00cbb000 (not written yet), which clears
 * this thread's flag D_16dc098 (`mov byte [rax], 0` at 0xcbb0b1, one of the
 * flag's two stores; the other, of 1, is FUN_00e95140's) after registering
 * two names. The flag's reader is defined here, beside its writer. Its body
 * has no address in the executable: every call was inlined by the link and
 * the copy discarded (of the 16,223 functions of the game's one CIE run, 2
 * have no reference of any kind). */
bool threadMayUse() /* derived name */
{
    return D_16dc098;
}

/* derived names: the commands "ls" and "set" (the objects at 0x17ac7d8 and
 * 0x17ac7e0, their vtables 0x16d1870 and 0x16d1848) */
extern Command05938c40 D_17ac7d8;
extern Command05938c40 D_17ac7e0;

void FUN_00c521e0(Commands05938c40 *commands, const char *name,
                  Command05938c40 *command); /* derived name; not traced */

/* derived name: a command added to the game's commands unless one of its
 * name is there (the game read once for both calls, `mov rbx, [rip+...]`
 * at 0xcbb02c, its commands read again for the second) */
static inline void addCommand(const char *name, Command05938c40 *command)
{
    Object05938c40 *game = D_5938c40;
    Command05938c40 *found = 0;
    if (!FUN_013a2c70(game->commands, name, &found))
        FUN_00c521e0(game->commands, name, command);
}

/* derived names: the two commands registered, then this thread's flags
 * cleared: it may not use every object, and it does not destroy released
 * objects itself */
void FUN_00cbb000()
{
    addCommand("ls", &D_17ac7d8);
    addCommand("set", &D_17ac7e0);
    D_16dc098 = false;
    D_16dc088 = false;
}
