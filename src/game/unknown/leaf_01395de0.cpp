/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cf260.h"

/* derived names: slot 5 of the vtable at 0x16cf260, the overrider of
 * RefHolder013974c0's first function: keeps its pointer argument at +0x60,
 * then goes on to Object016c7ae8's (FUN_009531c0) as a tail call. The
 * compiler emits beside it the thunk 0x1395c20 for the base at +0x28 (slot 0
 * of the secondary vtable at 0x16cf318: this - 0x28, the body inlined).
 * FUN_009531c0 does not read its second argument register before its first
 * call. The pointer's target is not traced. */
int Object016cf260::FUN_009531c0(Target01395de0 *value)
{
    unknown60 = value;
    return Object016c7ae8::FUN_009531c0(value);
}
