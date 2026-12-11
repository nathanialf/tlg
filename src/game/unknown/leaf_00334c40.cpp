/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_condorai2controller.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: reads the argument of a reader as a list of vectors into
 * the array (leaf_003e3570.cpp) */
void FUN_0134be00(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<Float4A> *out,
                  int index, int kind, int count);

/* the script C function "CondorRequestSpaceCheckByVectors" (FUN_002212a0
 * registers it, 0x2237db): for a condor (first argument), two lists of
 * points (second and third: not empty and of one length; every point's w
 * made 1), a mode (fourth), a mark (fifth) and a kind's name (sixth;
 * "default" without it): the condor's controller makes the check from them
 * (FUN_00370e40) and names it. One result when it did: a table whose "key"
 * is that name. No results otherwise. */
// NONMATCHING: 374 instructions against 376, 1691 bytes against 1707, in the reader family's mini
// with leaf_00370e40.cpp, leaf_002d6fc0.cpp, func_003243b0.cpp (the vector reader's draft) and
// leaf_0134c2c0.cpp (its operation's draft): with those two bodies in the module the lists are
// known not to be captured and the two loops that set w read the count and each block once, as the
// base (without them: 73/376, the loops reload). Round 1752E: the object's test as a statement of
// its own gives the base's `xor eax, eax` before it (0x334cb6) and its exit straight to the
// guard's check. Left, one class, two instructions: the owners' table address is taken into rdx
// in the first list's head block and copied to r15 at the start of both arms of the allocation
// (`lea rdx, [rip+...]` at 0x334d3b, `mov r15, rdx` at 0x334d61 and 0x334d7e); here it is taken
// into r15 at once. Before the allocator this build has ONE register for that address (the six
// `lea`s merged into the head block's, live to the releases at the end, where both builds form it
// again in rdx): the base's allocator split that range between the head block and the arms, this
// one did not: an allocation question with no source claim yet (round 1752E: one compile,
// the machine dump, and an allocator trace the release compiler refuses). Read from
// the base (`0f b7 4e f2` then a 64-bit register move): the same copy after the header's owner
// read stands at 7 sites (0x209855, 0x334d5d, 0x76c739, 0x76c87d, 0xab3c31, 0xd8dde6, 0xd8e17f),
// none in a function with a row.
int FUN_00334c40(lua_State *state) /* derived name */
{
    const int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object)
        return 0;
    if (object->isKindOf(D_57cc6c8)) {
        Object016a8430 *condor = static_cast<Object016a8430 *>(object);
        Array01343a80<Float4A> forward(10);
        ArgumentReader00c8c290 second(state, 1, 2, 0);
        FUN_0134be00(&second, state, &forward, second.index, second.unknown14, second.unknown18);
        Array01343a80<Float4A> backward(10);
        ArgumentReader00c8c290 third(state, 2, 2, 0);
        FUN_0134be00(&third, state, &backward, third.index, third.unknown14, third.unknown18);
        if (forward.size() && backward.size() && forward.size() == backward.size()) {
            for (unsigned i = 0; i < forward.size(); ++i)
                forward.at(i).w = 1.0f;
            for (unsigned i = 0; i < backward.size(); ++i)
                backward.at(i).w = 1.0f;
            Name key;
            long mode = 0;
            ArgumentReader00c8c290 fourth(state, 3);
            FUN_00c8d080(&fourth, &mode);
            long mark = 0;
            ArgumentReader00c8c290 fifth(state, 4);
            FUN_00c8d080(&fifth, &mark);
            Name kind("default", false);
            if (count > 5) {
                ArgumentReader00c8c290 sixth(state, 5);
                FUN_00c91140(&sixth, &kind);
            }
            if (FUN_00370e40(Ref00503fb0<CondorAi2Controller>(condor->CondorAi2Controller).get(),
                             condor, &forward, &backward, &key, mode, kind, mark)) {
                FUN_00d91880(state, 0, 0);
                pushString(state, "key");
                FUN_013aacc0(state, key.string(), key.length());
                setTable(state);
                return 1;
            }
        }
    }
    return 0;
}
