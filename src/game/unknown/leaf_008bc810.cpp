/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"

/* derived names: an object of the array at +0x40 that FUN_008b7080 walks:
 * two counted objects, one for each way of a breakable's callback (+0xb0
 * when it is set, +0xc0 when not) */
struct Object008bc810 { /* derived name */
    u8 unknown0[0xb0];
    Object016b9108 *unknownb0; /* +0xb0 */
    u8 unknownb8[0x8];
    Object016b9108 *unknownc0; /* +0xc0 */
};

/* derived name: the breakable's callback for a name (it calls
 * FUN_008bffb0), the object handed to it by value as a reference */
void FUN_008bfc30(const char *name, bool set, Ref00503fb0<Object016b9108> object,
                  int value); /* derived name */

/* derived names: hands the object of the way the flag picks, when there is
 * one, to FUN_008bfc30 with the name, the flag and the value (FUN_008b7080
 * calls it with the string of a name) */
// NONMATCHING: 15/111, 412 bytes against 416 (1 compile): the base keeps the object in r15 across the call
// and releases it with no reload and no null test (0x8bc86c: `mov qword [rbp-0x28], 0`, then `cmp [r15+8]`),
// so the call is known not to write the reference it is handed: the link's attributes of FUN_008bfc30's
// body (874 bytes, not written). Waits for that body; the rest follows the same order
void FUN_008bc810(Object008bc810 *self, const char *name, bool set, int value) /* derived name */
{
    if (set) {
        if (self->unknownb0)
            FUN_008bfc30(name, true, Ref00503fb0<Object016b9108>(self->unknownb0), value);
    } else {
        if (self->unknownc0)
            FUN_008bfc30(name, false, Ref00503fb0<Object016b9108>(self->unknownc0), value);
    }
}
