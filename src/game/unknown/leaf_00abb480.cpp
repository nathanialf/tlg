/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00aabe40.h"
#include "tlg_game_named008eba90.h"
#include "tlg_game_node.h"
#include "tlg_game_object003319f0.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the object whose reference FUN_00abb480 copies out of the
 * holder at +0x8d8: its numbers at +0x48 (the count at +0x50) */
struct Player00abb480 : Object016b9108 { /* derived name */
    u8 unknown24[0x24];
    Array05943280<int> ids48; /* +0x48 */
};

/* derived names: the holder at +0x8d8 of the object at +0x38 of the game:
 * the reference at +0x28, handed out as a copy */
struct Holder00abb480 { /* derived name */

    Ref00503fb0<Player00abb480> player() const /* derived name */
    {
        return player28;
    }

    u8 unknown0[0x28];
    Ref00503fb0<Player00abb480> player28; /* +0x28 */
};

struct Object00abb480 { /* derived name */
    u8 unknown0[0x8d8];
    Holder00abb480 *holder8d8; /* +0x8d8 */
};

struct Game00abb480 { /* derived name */
    u8 unknown0[0x38];
    Object00abb480 *unknown38; /* +0x38 */
};

extern Game00abb480 *D_57c9390;

/* derived names: the component of D_5814678's type a node holds, seen from
 * here: its numbers at +0x14e0 (the count at +0x14e8) */
struct Component00abb480 : Component00503fb0 { /* derived name */
    u8 unknown[0x14e0 - sizeof(Component00503fb0)];
    Array05943280<int> ids14e0; /* +0x14e0 */
};

/* derived names: whether the object may take the node a name names: 1 when
 * a number of the player's (the reference at +0x28 of the game's holder) is
 * one of the numbers of the object's node's component of D_5814678's type;
 * else the flag 4 at +0xac of the object of D_582a300's type the name links
 * to in the object's links at +0x138, 0 when there is none */
// NONMATCHING: 591 bytes as the base's in a mini with func_00503fb0.cpp, func_00c14bc0.cpp and
// func_00cbb000.cpp (c1456/pabb480.sh; 3 compiles), every instruction the base's but registers:
// the base keeps `object` in r15 and spills `name` across the reference's release (`mov [rbp-0x30],
// rsi`), the node in r12 and the player in r13; here `object` is spilled and `name` kept, the
// node in r13 and the player in r12, and the search's count in r11d where the base has edx
int FUN_00abb480(Object003319f0 *object, const Name *name)
{
    Object016b85e0 *node = object->unknown28;
    Holder00abb480 *holder = D_57c9390->unknown38->holder8d8;
    Player00abb480 *player = holder ? holder->player().get() : 0;
    if (node) {
        Component00abb480 *component =
            static_cast<Component00abb480 *>(node->findComponent(D_5814678));
        if (player && component) {
            for (unsigned i = 0; i < player->ids48.size(); ++i) {
                if (component->ids14e0.contains(player->ids48.at(i)))
                    return 1;
            }
        }
    }
    const Link00aabe40 *link = object->record->find(*name);
    if (link) {
        Object00aabe40 *target = findNamed<Object00aabe40>(link->target, D_582a300);
        if (target)
            return target->unknownac & 4;
    }
    return 0;
}
