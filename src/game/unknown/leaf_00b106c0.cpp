/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_guide00b10ec0.h"
#include "tlg_game_node.h"
#include "tlg_game_object058325c8.h"

extern const char D_15c9e32[12];
extern const char D_15ab9f4[12];

/* derived names: a condition of the family FUN_00b10ec0 registers
 * (leaf_00b108b0.cpp; no caller calls it directly): whether the name at
 * 0x15c9e32 is among the names at +0x28f8 of the object at 0x58325c8 and,
 * when the object at +0x1e00 of the one at 0x58325e0 is set, it is not named
 * the name at 0x15ab9f4 (a reference held while it is compared), and the int
 * at +0x2520 of the first object is zero. The names are statics of the
 * function, interned once as copies (literal false), each 8 bytes above its
 * guard. Their meaning is not traced. */
bool Guide00b10ec0::FUN_00b106c0() /* derived name */
{
    const Object058325c8 *object = D_58325c8;
    static Name D_5832618(D_15c9e32, false);
    if (!object->names28f8.contains(D_5832618))
        return false;
    Ref00503fb0<Object016b9108> held(D_58325e0->unknown1e00);
    if (held.get()) {
        static Name D_5832628(D_15ab9f4, false);
        if (held.get()->name == D_5832628)
            return false;
    }
    return D_58325c8->unknown2520 == 0;
}
