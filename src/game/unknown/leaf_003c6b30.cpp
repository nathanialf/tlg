/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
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
int FUN_003c6b30(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    Holder00301740 *holder = Ref00503fb0<Holder00301740>(condor->CondorPathGen).get();
    int found = 0;
    float length = 0.0f;
    holder->pathSpaceCheckResult(&found, &length);
    FUN_00d91880(state, 0, 0);
    setNumberField(state, D_1596eb0, 6, 1.0f);
    FUN_013aacc0(state, D_15a58ea, 3);
    pushInteger(state, found);
    setTable(state);
    setNumberField(state, D_15680ed, 10, length);
    return 1;
}
