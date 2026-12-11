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
// NONMATCHING: 300/324, 1393 bytes against 1398, in the WHOLE MODULE (the supervisor's census of
// round 1750: not equal there, so no row). What remains is the local names' destructor loop
// (0x3cba20 to 0x3cba77) and the registers after it: the base keeps the unsigned test on a 64-bit
// index (`mov eax, [r15 + rbx*4]` ... `inc rbx; cmp ebx, r14d; jb`), the module build steps a
// pointer with a down counter (`dec; jne`). The loop is ~Array05943280's (tlg_game_array.h:
// `for (unsigned i = 0; i < count; ++i) data[i].~T();`), shared by every array's rows. Read from
// the base's bytes (round 1752E, `48 ff c3 44 39 f3 72`): the base has that `inc rbx; cmp ebx,
// r14d; jb` at 18 sites in 17 functions (0x1b17f0, 0x293f30, 0x294950, 0x295010, 0x31fe80,
// 0x358670, 0x359990, 0x359e50, 0x373310, 0x3cb570, 0x742080, 0x786cb0 twice, 0x7d7620, 0xaae2f0,
// 0xabb6d0, 0xbd53d0, 0xd4a7a0) and NONE of the 17 has a row: no row shows how the loop is built.
// The single-unit and mini measure was 267/325, 1407 bytes, in a mini with
// argumentreader00c8c290.cpp,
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
// trip count known to the link's IndVarSimplify the test is `dec; jne` over a pointer.
// Round 1749E (measured, the unit restored after): with the bodies of FUN_01348360 and
// FUN_013493e0 visible in this unit (inline copies) the result is the same 300/324: the array
// parameter is still captured for the unit's own pipeline, because Array05943280<Name>::add and
// ::clear are declared only (tlg_game_array.h's extern templates: FUN_01344a20, FUN_01344d90);
// with those two instantiated here as well the unit's inliner takes them in line (1855 bytes,
// 62/420). So no visibility in the unit gives the base's loop, and the five list readers do not
// make one template (the int one pops through its state parameter, the others through the
// reader's; the Name one appends through FUN_01344a20; the vector one starts from VECTOR_W).
// Lead: the row FUN_011e3df0 (leaf_011e3df0.cpp) has the same local list of Names, given to a
// declared append, and the base's read-once loop (`inc rbx; cmp rbx, r14; jb` at 0x11e3fff): its
// single-unit object reads count and block again at every name, so the form there comes from the
// whole module's link, which a mini of fifteen units does not reproduce here.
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
