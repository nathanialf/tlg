/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_debug_draw.h"
#include "tlg_game_object016aeab0.h"
#include "tlg_libc.h"
#include "tlg_game_object01388080.h"

/* derived names: the record at +0x68 of the object the pointer at
 * 0x57c9390 holds, and the object at its +0xc8, as slot 10 reads them */
struct Current00822740 { /* derived name */
    u8 unknown0[0xc4];
    Name name; /* +0xc4 */
};

struct Record00822740 { /* derived name */
    u8 unknown0[0xc8];
    Current00822740 *current; /* +0xc8 */
};

struct Game00822740 { /* derived name */
    u8 unknown0[0x68];
    Record00822740 *unknown68; /* +0x68 */
};

extern Game00822740 *D_57c9390;

/* derived name: slot 10: when both held objects and the current one are
 * set (and the mode at +0x24c is 0 only for a current one held), a pulse of
 * the game's time (the sine of five times it, 0x8227ac) for the debug draw,
 * empty in the retail build (tlg_game_debug_draw.h), then both held objects
 * marked */
void Object016aeab0::slot10(int)
{
    Object016aea40 *first = held238.get();
    if (!first)
        return;
    Object016aea40 *second = held240.get();
    if (!second)
        return;
    Current00822740 *current = D_57c9390->unknown68->current;
    if (!current)
        return;
    if (unknown24c == 0 && !(first->name == current->name) && !(second->name == current->name))
        return;
    debugDrawValue(sin(D_5938c40->unknown18c * 5.0f));
    held238.get()->unknown238 |= 2;
    held240.get()->unknown238 |= 2;
}

/* derived name: the step between the two nodes' positions (+0x120) made of
 * unit length, with no test of the length (0x670aa2 to 0x670b06) */
Float4A Object016aeab0::direction() const
{
    Float4 direction(0.0f, 0.0f, 0.0f, 0.0f);
    const Object016aea40 *from = held238.get();
    const Object016aea40 *to = held240.get();
    if (from && to) {
        const Float4 step(to->unknown120.x - from->unknown120.x,
                          to->unknown120.y - from->unknown120.y,
                          to->unknown120.z - from->unknown120.z, 0.0f);
        const float lengthSquared = step.x * step.x + step.y * step.y + step.z * step.z;
        const float scale = 1.0f / sqrtf(lengthSquared);
        direction = Float4(scale * step.x, scale * step.y, scale * step.z, 0.0f);
    }
    return direction;
}
