/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_debugprinter059386f8.h"

/* derived name: a line of a colour between two points (their w not read)
 * appended to the printer's list under its lock; called by FUN_00205810 and
 * three more */
void Object059386f8::addLine(const Float4 &from, const Float4 &to, u32 colour)
{
    lock.lock();
    lines.push(DebugLine00c27680(from, to, colour));
    lock.unlock();
}
