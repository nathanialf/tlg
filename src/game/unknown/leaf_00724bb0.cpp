/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_math.h"

/* derived names: a table of commands kept by name, its count at +0x408
 * (FUN_0135f060 tests it before it hashes the name with lookup3) */
struct CommandTable0135f060 { /* derived name */
    u8 unknown0[0x408];
    int count; /* +0x408 */
};

/* derived names: the command "ProxyCommand_YawRotationByTarget": the
 * target's point at +0x10 */
struct Command00724bb0 : Counted00c14bc0 { /* derived name */
    Float4A target;                        /* +0x10 */
};

/* derived name: the command of a name handed back through a reference;
 * answers whether there was one */
int FUN_0135f060(CommandTable0135f060 *table, const char *name,
                 Ref00503fb0<Command00724bb0> *found); /* derived name */

/* derived names: the object whose commands are kept at +0xe8 */
struct Owner00724bb0 { /* derived name */
    u8 unknown0[0xe8];
    CommandTable0135f060 commands; /* +0xe8 */
};

/* derived names: the target of the command "ProxyCommand_YawRotationByTarget"
 * set to the point given, when the object keeps that command. Its callers
 * are not traced. */
void FUN_00724bb0(Owner00724bb0 *self, const Float4A &target) /* derived name */
{
    Ref00503fb0<Command00724bb0> command;
    if (FUN_0135f060(&self->commands, "ProxyCommand_YawRotationByTarget", &command))
        command.get()->target = target;
}
