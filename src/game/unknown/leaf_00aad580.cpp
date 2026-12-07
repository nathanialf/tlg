/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_links00aabe40.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

/* derived name: the instruction's value set (leaf_00aaadc0.cpp) */
int FUN_00aaac60(Links00aabe40 *links, Object016b85e0 *node, const Name *name, int level,
                 float value);

/* FUN_00aaac60 with its flag set for any kind but "Interest", whose name is
 * made once: the links, the node and the value are read before the guard
 * is tested and the kind's index after it (0xaad7a2 to 0xaad82f) */
static inline int link(Links00aabe40 *links, Object016b85e0 *node, const Name &name,
                       const Name &kind, float value) /* derived name */
{
    static const Name D_582a878("Interest", false);
    return FUN_00aaac60(links, node, &name, kind.index != D_582a878.index, value);
}

/* derived name: a script C function: for a holder of D_5829020's type
 * (first argument) and a node (second), a name (third, none returns 0), a
 * value (fourth) and a kind (fifth) handed to FUN_00aaac60 with the
 * holder's links; returns what it returns, 0 without a holder or a node */
// the name's index stays in a register across the release's `lock xadd` (0xaad889) because
// FUN_00aaac60 (leaf_00aaadc0.cpp) only reads the name it is given, which the link sees
int FUN_00aad580(lua_State *state)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Holder00aabe40 *holder = static_cast<Holder00aabe40 *>(object);
    Object016b9108 *target = 0;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c290(&second, &target);
    if (!target || !target->isKindOf(D_5939080))
        return 0;
    Name name;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c91140(&third, &name);
    if (!name.index)
        return 0;
    float value = 0.0f;
    ArgumentReader00c8c290 fourth(state, 3);
    FUN_00c8d380(&fourth, &value);
    Name kind;
    ArgumentReader00c8c290 fifth(state, 4);
    FUN_00c91140(&fifth, &kind);
    return link(holder->links, static_cast<Object016b85e0 *>(target), name, kind, value);
}
