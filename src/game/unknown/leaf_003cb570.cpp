/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

/* derived names: the readers of a list of Names and of a list of longs
 * (leaf_01348360.cpp) */
void FUN_01348360(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<Name> *names,
                  int index, int unknown14, int unknown18);
void FUN_01348c30(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<long> *values,
                  int index, int operation, int element);

/* the script C function "CondorPathGenSetPredictAnims" (FUN_002212a0
 * registers it, 0x222cdb): for a condor (first argument), a list of names
 * (second) and a list of numbers (third): the path generator's
 * "freemovePredictAnims" and "freemovePredictCmds" emptied and filled again
 * from the two lists. No results. The generator is read through a copy of
 * the condor's reference to it, dropped at once (FUN_0031de50's form). */
// NONMATCHING: 267/325, 1407 bytes against 1398, in a mini with argumentreader00c8c290.cpp,
// func_00503fb0.cpp, leaf_00c91140.cpp, leaf_00d66e30.cpp, leaf_00cbc5a0.cpp, func_00c14bc0.cpp,
// leaf_0139e0d0.cpp, leaf_00ebf3f0.cpp and hksi_lua_gettop.cpp (round 1747E, four compiles).
// Everything is the base's but the release of the local names at the end (0x3cba20 to 0x3cba77):
// the base reads the count (r14d) and the block (r15) ONCE, indexes with a 64-bit counter
// (`mov eax, [r15 + rbx*4]`, `inc rbx; cmp ebx, r14d; jb`) and uses the same r15 for the block's
// release after the loop; this build reads both again at every name (the call of FUN_00d66e30 and
// the name's zero store may write the local: its address went to FUN_01348360 and clear(), which
// this unit only declares). Measured: with leaf_01348360.cpp, leaf_01344a20.cpp, leaf_01344d90.cpp,
// leaf_013493e0.cpp and leaf_013bcf40.cpp in the mini the reader's array parameter is inferred
// nocapture at the link stage and the loop reads both once (300/324, 1393 bytes), but then with the
// trip count known to the link's IndVarSimplify the test is `dec; jne` over a pointer. The base's
// form (the counter widened, `jb` kept) is what the unit's own pipeline gives when the local is
// known not to escape there: LICM hoists the count's load, IndVarSimplify cannot tie it to the
// guard's load (GVN merges them later), so the test is not rewritten. That needs the body of the
// list reader visible in this unit (FUN_01348360 and its siblings FUN_0134e5d0, FUN_01348c30,
// FUN_013487c0, FUN_0134be00 have one signature over five element types: a template the header
// would hold), which is a change of every unit of the family: not made here.
int FUN_003cb570(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    Holder00301740 *generator = Ref00503fb0<Holder00301740>(condor->CondorPathGen).get();
    Array01343a80<Name> anims;
    anims.clear(8);
    ArgumentReader00c8c290 second(state, 1, 2, 0);
    FUN_01348360(&second, state, &anims, second.index, second.unknown14, second.unknown18);
    Array01343a80<long> cmds;
    cmds.clear(8);
    ArgumentReader00c8c290 third(state, 2, 2, 0);
    FUN_01348c30(&third, state, &cmds, third.index, third.unknown14, third.unknown18);
    generator->freemovePredictAnims.removeAll();
    generator->freemovePredictCmds.removeAll();
    const unsigned animCount = anims.size();
    for (unsigned i = 0; i < animCount; ++i)
        generator->freemovePredictAnims.add(anims.at(i));
    const unsigned cmdCount = cmds.size();
    for (unsigned i = 0; i < cmdCount; ++i)
        generator->freemovePredictCmds.add(cmds.at(i));
    return 0;
}
