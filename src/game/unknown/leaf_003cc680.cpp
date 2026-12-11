/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_condor0031e070.h"
#include "tlg_game_object016a8430.h"
#include "tlg_hks.h"
#include "tlg_math.h"

/* the script C function "CondorGetWallScanResult" (FUN_002212a0 registers
 * it): for a condor (first argument) and a distance (second), walks the
 * holder's wall samples a step at a time to the first two in a row the
 * distance passes (each kept at +0x3500 when bit 13 of the flags is set,
 * the kept sample's float at +0x20 first made -1); pushes whether there
 * were two and the length walked to them; returns 2, or 0 without a
 * condor. The holder is read through a copy of the condor's reference to
 * it, dropped at once (FUN_0031de50's form). */
// NONMATCHING: mini with func_00503fb0.cpp and func_00c14bc0.cpp 65/177, 713 bytes against 611
// (four compiles): the reference's copy, the flags and the kept float's -1 are the base's; the
// loop is not: the base keeps one loop (the flag tested inside), its index 32-bit with
// `movsxd` and the sample's address worked out each turn, and the two floats copied as one
// 8-byte move; here the loop is unswitched on the flag and strength-reduced, and the floats
// copied apart (the implicit copy gives one 32-byte move instead). Lead: the floats a pair
// type of their own (one 8-byte copy), and what keeps the base's loop from being widened.
int FUN_003cc680(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Condor0031e070 *condor = static_cast<Condor0031e070 *>(object);
    float distance = 0.0f; /* derived name */
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8d380(&second, &distance);
    Holder00301740 *holder = Ref00503fb0<Holder00301740>(condor->holder6d0).get();
    const u32 keep = holder->flags & 0x2000;
    if (keep)
        holder->kept.unknown20 = -1.0f;
    int found = 0;
    float length = 0.0f;
    int run = 0;
    for (int i = 0; i < holder->samples.size(); ++i) {
        if (distance > holder->samples[i].reach) {
            if (keep)
                holder->kept = holder->samples[i];
            if (run > 0) {
                found = 1;
                break;
            }
            ++run;
        } else {
            run = 0;
        }
        length += holder->step;
    }
    pushInteger(state, found);
    pushNumber(state, length);
    return 2;
}
