/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_math.h"

/* derived names: the object FUN_00c9c8d0 is called on (by FUN_00301810,
 * FUN_00364a10, FUN_0036ba10, FUN_008380b0 and FUN_00b1fa70, which read the
 * array's count at +0x180 and its vectors before the call); its class is
 * not traced */
struct Object00c9c8d0 { /* derived name */
    u8 unknown0[0x178];
    Array05943280<Float4A> values; /* +0x178 */
};

/* derived names: sets the vector at an index, the array made long enough
 * first: the value appended at the end, stored over an element below the
 * count, or the elements between filled with zero vectors before it is
 * appended */
// NONMATCHING: 708 bytes against 754 (3 compiles; the three appends, the growths and the signed store
// are the base's): the base keeps the zero vector as a stack object (a stack guard in the prologue,
// `vmovaps [rbp-0x40], xmm1` before each count's store, read back after the growth) and the value's
// pointer spilled; this build keeps the zero in a register and tests the capacity once before the loop
// (`setb al`). Next: what keeps the zero in memory (a local whose address is taken, or the value
// copied from a named object the growth may write)
void FUN_00c9c8d0(Object00c9c8d0 *self, int index, const Float4A &value) /* derived name */
{
    Array05943280<Float4A> &values = self->values;
    if (values.size() == (unsigned)index) {
        new (values.append()) Float4A(value);
    } else if (values.size() > (unsigned)index) {
        values.at(index) = value;
    } else {
        for (unsigned i = values.size(); i < (unsigned)index; ++i) {
            const Float4A zero(0.0f, 0.0f, 0.0f, 0.0f);
            new (values.append()) Float4A(zero);
        }
        new (values.append()) Float4A(value);
    }
}
