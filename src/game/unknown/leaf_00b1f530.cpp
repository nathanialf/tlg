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
void Object016b5380::slot12(float step)
{
    if (!unknown50)
        return;
    Ref00503fb0<Scroll00b1f530> held;
    held = held58;
    if (held.get()) {
        Float4 first(held.get()->offsetf0);
        first.z += step * unknown68;
        first.w += step * unknown6c;
        held.get()->offsetf0 = Float4A(first.x, first.y, fraction(first.z), fraction(first.w));
        Float4 second(held.get()->offset100);
        second.z += step * unknown70;
        second.w += step * unknown74;
        held.get()->offset100 = Float4A(second.x, second.y, fraction(second.z), fraction(second.w));
    }
    held = held60;
    if (Scroll00b1f530 *scroll = held.get()) {
        const Float4A &first = scroll->offsetf0;
        scroll->offsetf0 =
            Float4A(fraction(first.x + step * unknown78), fraction(first.y + step * unknown7c),
                    fraction(first.z + step * unknown68), fraction(first.w + step * unknown6c));
        const Float4A &second = scroll->offset100;
        scroll->offset100 =
            Float4A(fraction(second.x + step * unknown80), fraction(second.y + step * unknown84),
                    fraction(second.z + step * unknown70), fraction(second.w + step * unknown74));
    }
}
