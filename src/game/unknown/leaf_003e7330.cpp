/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a9200.h"
#include "tlg_game_object016a9238.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks_gettop.h"

extern Type00503fb0 *D_57d2430; /* derived name: the type registered as "Ai2ObstacleExt" */
extern Type00503fb0 *D_57d2428; /* derived name: the type registered as "Ai2Obstacle" */

/* derived names: reads the argument of a reader as a list of Names into the
 * array (leaf_00a9a4b0.cpp); its body is a draft (leaf_01348360.cpp) */
void FUN_01348360(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<Name> *names,
                  int index, int unknown14, int unknown18);

/* derived name: a script C function: for the entity the first argument
 * names, when it has an "Ai2ObstacleExt", the radius (second argument) set
 * on each "Ai2Obstacle" the third argument's list names, or with no list on
 * every obstacle the extension holds; no results. */
// NONMATCHING: 134/250, 1015 bytes of 1017 in a mini (round 1741E, 4 compiles: this unit with
// argumentreader00c8c290, func_00503fb0, hksi_lua_gettop, leaf_0139e0d0, leaf_01348360, leaf_00d66e30,
// leaf_00c91140 and leaf_00c8d380; 121/251, 1031 bytes without leaf_00c8d380). The front (the name,
// the entity, the extension under its reader count, the radius, the list read for three arguments)
// is the base's. Left: (a) the base reads the obstacles' type once before the named loop (`mov rcx,
// [0x57d2428]` at 0x3e7581) and tests it at each pass, here it is read at each pass: the load kept
// across the store through an unknown pointer is the untaken-pointer class (docs/DECISIONS-2.md
// D102), and D_57d2428 has no row in config/local_data.base.txt; (b) the base reads the radius at
// each store of the named loop (0x3e75f4) and once before the extension's loop (0x3e7662): with
// FUN_00c8d380's unit in the mini both are read once here, without it neither; (c) the base
// releases the names inside the named arm, the count and the block read once (r14d, r15: 0x3e7606
// to 0x3e7656), and the arm with no names goes to the block's free at once; here one release loop
// stands after the join and reads both at each pass. findNamedInLine for the obstacles is not the
// form (104/250: the type still read at each pass, the first walk's registers lost).
int FUN_003e7330(lua_State *state) /* derived name */
{
    const int count = hksi_lua_gettop(state);
    Name name;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &name);
    Object016b85e0 *entity = findNamed<Object016b85e0>(name, D_5939080);
    if (entity) {
        Object016a9238 *extension = static_cast<Object016a9238 *>(
            static_cast<Object016b9108 *>(entity->findComponent(D_57d2430)));
        if (extension) {
            float radius = 0.0f;
            ArgumentReader00c8c290 second(state, 1);
            FUN_00c8d380(&second, &radius);
            Array01343a80<Name> names;
            if (count >= 3) {
                ArgumentReader00c8c290 third(state, 2, 2, 0);
                FUN_01348360(&third, state, &names, third.index, third.unknown14, 0);
            }
            if (names.size()) {
                const unsigned named = names.size();
                for (unsigned i = 0; i != named; ++i) {
                    Object016a9200 *obstacle = findNamed<Object016a9200>(names.at(i), D_57d2428);
                    if (obstacle)
                        obstacle->radius = radius;
                }
            } else {
                const unsigned held = extension->Ai2Obstacle.size();
                for (unsigned i = 0; i != held; ++i)
                    static_cast<Object016a9200 *>(extension->Ai2Obstacle.at(i).get())->radius =
                        radius;
            }
        }
    }
    return 0;
}
