/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_links00aabe40.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

/* derived name: the instruction set, made when missing (leaf_00aaadc0.cpp) */
int FUN_00aaa750(Links00aabe40 *links, Object016b85e0 *node, const Name *name, float unknown8,
                 float unknownc, int unknown10, float unknown14, int unknown28, int level);

/* FUN_00aaa750 at level 1 for any kind but "Interest", whose name is made
 * once (as leaf_00aad580.cpp's): the links and the values are read before
 * the guard is tested and the kind's index after it (0xaad3dd to 0xaad4cc) */
static inline int instruct(Links00aabe40 *links, Object016b85e0 *node, const Name &name,
                           const Name &kind, float unknown8, float unknownc, int unknown10,
                           float unknown14) /* derived name */
{
    static const Name D_582a868("Interest", false);
    return FUN_00aaa750(links, node, &name, unknown8, unknownc, unknown10, unknown14, 0,
                        kind.index != D_582a868.index);
}

/* derived name: a script C function: for a holder of D_5829020's type
 * (first argument) and a node (second), a name (third, none returns 0),
 * four values (fourth to seventh: 0, -1, -1 and 0 when not given, the sixth
 * an int) and a kind (eighth) handed to FUN_00aaa750 with the holder's
 * links; returns what it returns, 0 without a holder or a node */
int FUN_00aad0c0(lua_State *state)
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
    Object016b85e0 *node = static_cast<Object016b85e0 *>(target);
    Name name;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c91140(&third, &name);
    if (!name.index)
        return 0;
    float unknown8 = 0.0f;
    ArgumentReader00c8c290 fourth(state, 3);
    FUN_00c8d380(&fourth, &unknown8);
    float unknownc = -1.0f;
    ArgumentReader00c8c290 fifth(state, 4);
    FUN_00c8d380(&fifth, &unknownc);
    int unknown10 = -1;
    ArgumentReader00c8c290 sixth(state, 5);
    FUN_00c8c570(&sixth, &unknown10, 0);
    float unknown14 = 0.0f;
    ArgumentReader00c8c290 seventh(state, 6);
    FUN_00c8d380(&seventh, &unknown14);
    Name kind;
    ArgumentReader00c8c290 eighth(state, 7);
    FUN_00c91140(&eighth, &kind);
    return instruct(holder->links, node, name, kind, unknown8, unknownc, unknown10, unknown14);
}
