/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b5380.h"
#include "tlg_libc.h"

/* derived name: the part of a value above its floor, in [0, 1) */
static inline float fraction(float value)
{
    return value - floorf(value);
}

/* derived names: slot 12 of the vtable at 0x16b5380: while the int at +0x50
 * is set, the object at +0x58 has the last two floats of its offsets moved
 * by the step times the speeds at +0x68 and +0x70, the object at +0x60 all
 * four (the speeds at +0x78, +0x68 and +0x80, +0x70), each kept in [0, 1).
 * Both are read into one reference, assigned twice */
// NONMATCHING: 911 bytes for 911, 107 of them unlike in a mini (round 2728C; its lines not read one by one). The
// offsets are of a float's alignment: the base loads the first two lanes of each as two 32-bit values (0xb1f63e,
// 0xb1f644). It makes both sums (0xb1f64a, 0xb1f658) ahead of the first fraction (0xb1f66c)
void Object016b5380::slot12(float step)
{
    if (!unknown50)
        return;
    Ref00503fb0<Scroll00b1f530> held;
    held = held58;
    if (held.get()) {
        const Float4 &first = held.get()->offsetf0;
        held.get()->offsetf0 = Float4(first.x, first.y, fraction(first.z + step * unknown68),
                                      fraction(first.w + step * unknown6c));
        const Float4 &second = held.get()->offset100;
        held.get()->offset100 = Float4(second.x, second.y, fraction(second.z + step * unknown70),
                                       fraction(second.w + step * unknown74));
    }
    held = held60;
    if (Scroll00b1f530 *scroll = held.get()) {
        const Float4 &first = scroll->offsetf0;
        scroll->offsetf0 =
            Float4(fraction(first.x + step * unknown78), fraction(first.y + step * unknown7c),
                   fraction(first.z + step * unknown68), fraction(first.w + step * unknown6c));
        const Float4 &second = scroll->offset100;
        scroll->offset100 =
            Float4(fraction(second.x + step * unknown80), fraction(second.y + step * unknown84),
                   fraction(second.z + step * unknown70), fraction(second.w + step * unknown74));
    }
}
