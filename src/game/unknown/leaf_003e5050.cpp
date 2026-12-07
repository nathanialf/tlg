/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object0134a810.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

/* derived names: a script C function over the object the first argument
 * holds when it is of the type D_5829020 points to (Ai2Ext) and has its
 * Navmesh (+0x118): two vectors from the second and third arguments, an int
 * from the fourth when there is one (0 without) and from the fifth (1
 * without); a query made from the two vectors with the fourth at its +0x38,
 * 0.2 at +0x3c and the fifth at +0x40 is handed to FUN_00912740 with the
 * mesh, and a table is pushed: { found = <+0x44>, pos = <the point found>,
 * areaId = <+0x80> } (areaId only when the fourth is not zero). Returns 1,
 * or 0 without the object or its mesh. */
// NONMATCHING: 132/202, 984 bytes against 994 (round 1621S; mini with leaf_00c8d080.cpp,
// func_00503fb0.cpp, leaf_00c8a940.cpp, leaf_0134a810.cpp). The base hands FUN_00c8aa70 the query's
// own point (`lea rsi, [rbp-0x70]`), but that point is a Float4 and the call takes a Float4A: typed
// Float4A it changes the row FUN_0134b4e0 (`vmovaps` at +0x50 where the base has `vmovups`) and
// FUN_00a7b670, so the point is copied here (the eight lane stores at -0x170). The base has the
// block release of ~Object0134a810 in line (the owner table's slot 6 or the free call; class K, as
// FUN_00441580's note), and the two vectors' frame slots the other way round (the second argument's
// above the first's).
int FUN_003e5050(lua_State *state) /* derived name */
{
    const int count = argumentCount(state);
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    Holder003e4440 *holder = static_cast<Holder003e4440 *>(object);
    if (!holder || !holder->isKindOf(D_5829020) || !holder->Navmesh)
        return 0;
    Float4A from(0.0f, 0.0f, 0.0f, 0.0f);
    Float4A to(0.0f, 0.0f, 0.0f, 0.0f);
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8edb0(&second, &from);
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8edb0(&third, &to);
    long area = 0;
    if (count > 3) {
        ArgumentReader00c8c290 fourth(state, 3);
        FUN_00c8d080(&fourth, &area);
    }
    long fifth = 1;
    if (count > 4) {
        ArgumentReader00c8c290 reader5(state, 4);
        FUN_00c8d080(&reader5, &fifth);
    }
    Object0134a810 query(from, to, 0);
    query.unknown38 = (int)area;
    query.unknown3c = 0.2f;
    query.unknown40 = (int)fifth;
    FUN_00912740(holder->Navmesh, &query);
    FUN_00d91880(state, 0, 0);
    pushString(state, "found");
    pushInteger(state, query.unknown44);
    setTable(state);
    pushString(state, "pos");
    const Float4A position(query.hit);
    FUN_00c8aa70(state, &position);
    setTable(state);
    if (area) {
        pushString(state, "areaId");
        pushInteger(state, query.areaId);
        setTable(state);
    }
    return 1;
}
