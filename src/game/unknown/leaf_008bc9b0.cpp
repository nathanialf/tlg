/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"

/* derived names: a second kind of object FUN_008b7080 walks beside
 * Object008bc810 (each call site of FUN_008bc810 is followed by one of this
 * function): three counted objects, two for a set callback (+0x90, then
 * +0x98) and one for a cleared one (+0xa8) */
struct Object008bc9b0 { /* derived name */
    u8 unknown0[0x90];
    Object016b9108 *unknown90; /* +0x90 */
    Object016b9108 *unknown98; /* +0x98 */
    u8 unknowna0[0x8];
    Object016b9108 *unknowna8; /* +0xa8 */
};

/* derived name: the breakable's callback for a name (leaf_008bc810.cpp) */
void FUN_008bfc30(const char *name, bool set, Ref00503fb0<Object016b9108> object,
                  int value); /* derived name */

/* derived names: FUN_008bc810's shape over this object: with the flag set,
 * each of the two objects there is handed to FUN_008bfc30 in turn, else the
 * third; each as a reference made for the call */
// NONMATCHING: FUN_008bc810's wall (not compiled past it): the base keeps each object in a register
// across the call and releases it with no reload (0x8bca1b: `mov qword [rbp-0x38], 0`, then `cmp
// [rbx+8]`), the link's attributes of FUN_008bfc30's body (874 bytes, not written)
void FUN_008bc9b0(Object008bc9b0 *self, const char *name, bool set, int value) /* derived name */
{
    if (set) {
        if (self->unknown90)
            FUN_008bfc30(name, true, Ref00503fb0<Object016b9108>(self->unknown90), value);
        if (self->unknown98)
            FUN_008bfc30(name, true, Ref00503fb0<Object016b9108>(self->unknown98), value);
    } else {
        if (self->unknowna8)
            FUN_008bfc30(name, false, Ref00503fb0<Object016b9108>(self->unknowna8), value);
    }
}
