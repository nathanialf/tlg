/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

/* derived names: the complete destructor (D1) of the class whose vtable is at
 * 0x16b1308 (stored by FUN_00961800 FUN_0137ed70), slot 0, as a tail call to
 * FUN_0137ed70, which stores that vtable itself and whose only other caller
 * is the deleting destructor in slot 1 (0x137eae0): FUN_0137ed70 is the same
 * class's base-object destructor (D2), not a base class's. Under D45 it is
 * the separate D1 the game compiler emits for the class's inline destructor,
 * a jump to the D2. Written as a free function on the record until the class
 * form can be written: it needs the D2's body (FUN_0137ed70, not yet
 * matched), the vtable at 0x16b1308 named by ruling (D14), since the D2
 * stores it, and the class's vtable emitted in the file (a key function or a
 * constructor defined there), without which an inline destructor is not
 * emitted. */
struct Object0137ed70; /* derived name */

void FUN_0137ed70(Object0137ed70 *self); /* derived name */

void FUN_0137ead0(Object0137ed70 *self) /* derived name */
{
    FUN_0137ed70(self);
}

/* derived name: the deleting destructor (D0) of the same class, slot 1:
 * FUN_0137ed70 (D2), then operator delete as a tail call. A free function on
 * the record for the same reason as the complete destructor above. */
void FUN_0137eae0(Object0137ed70 *self) /* derived name */
{
    FUN_0137ed70(self);
    operator delete(self);
}
