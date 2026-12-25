/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_commandtable0135f060.h"
#include "tlg_game_node.h"
#include "tlg_math.h"

/* derived names: the command "ProxyCommand_YawRotationByTarget": the
 * target's point at +0x10 */
struct Command00724bb0 : Command0135f060 { /* derived name */
    Float4A target;                        /* +0x10 */
};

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
    Ref00503fb0<Command0135f060> command;
    if (FUN_0135f060(&self->commands, "ProxyCommand_YawRotationByTarget", &command))
        static_cast<Command00724bb0 *>(command.get())->target = target;
}
