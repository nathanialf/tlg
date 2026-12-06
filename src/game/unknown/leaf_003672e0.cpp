/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

/* derived names: a virtual method that passes its arguments on to FUN_003672f0
 * as a tail call; slot 7 of the vtable at 0x16a8b00 (stored by FUN_00366b30
 * FUN_00367020). The record is the one FUN_003672f0 works on; the return type
 * is not traced. */
struct Object003672f0; /* derived name */

int FUN_003672f0(
    Object003672f0 *self); /* derived name: nonzero when it ran (FUN_00367980 tests it) */

void FUN_003672e0(Object003672f0 *self) /* derived name */
{
    FUN_003672f0(self);
}
