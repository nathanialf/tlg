/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_condor0031e070.h"
#include "tlg_game_object016a8430.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* the three keys of the result */
extern const char D_1596eb0[7];
extern const char D_15a58ea[4];
extern const char D_15680ed[11];

/* derived name: table[key] = number, the key a string of known length */
static inline void setNumberField(lua_State *state, const char *key, size_t length, float number)
{
    FUN_013aacc0(state, key, length);
    pushNumber(state, number);
    setTable(state);
}

/* the script C function "CondorRecieveSpaceCheckOnPath" (FUN_002212a0
 * registers it): for a condor (first argument), the holder's spaces are
 * looked through point by point for the first whose value is from 0 up to
 * but not 1; a table is pushed with 1 under the first key, whether one was
 * found under the second and its point's float at +0x24 (0 when none) under
 * the third. Returns 1, or 0 without a condor. The holder is read through a
 * copy of the condor's reference to it, dropped at once (FUN_0031de50's
 * form). */
// NONMATCHING: mini (with func_00503fb0.cpp and func_00c14bc0.cpp) 74/188, 758 bytes against 720
// (round 1745E: the holder read as the generator's own model, tlg_game_object016a8430.h, with no
// cast to a view of it; 32/182, 716 bytes with the view). Left: the base keeps the null holder's path (`test r14, r14; je` before the copy's
// raise, the holder a phi of 0 and r14 whose loads stay); here SimplifyCFG drops it as a load from
// null (passingValueIsAlwaysUndefined looks at the phi's first use only); the point's float is
// carried in r14d (an i32 across the three pushes, no spill) where this build spills an xmm; the
// spaces' base folded into each load (`[rax+rbx+0x8d0]`) where this build forms it before the loop.
// Next lead: how the base's value of +0x24 reaches the push as an integer (its type or its copy).
int FUN_003c6b30(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Condor0031e070 *condor = static_cast<Condor0031e070 *>(object);
    Holder00301740 *holder = Ref00503fb0<Holder00301740>(condor->holder6d0).get();
    int found = 0;
    float free = 0.0f; /* derived name */
    const int count = holder->points.size();
    for (int i = 0; i < count; ++i) {
        for (unsigned j = 0; j < holder->spacesPerPoint; ++j) {
            const float value = holder->spaces[i * holder->spacesPerPoint + j].value;
            if (value < 0.0f || value >= 1.0f)
                continue;
            found = 1;
            free = holder->points[i].unknown24;
            i = count;
            break;
        }
    }
    FUN_00d91880(state, 0, 0);
    setNumberField(state, D_1596eb0, 6, 1.0f);
    setNumberField(state, D_15a58ea, 3, found);
    setNumberField(state, D_15680ed, 10, free);
    return 1;
}
