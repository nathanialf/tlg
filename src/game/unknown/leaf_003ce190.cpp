/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_condor0031e070.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

/* derived name: a count of the holder's knots on the path */
int FUN_003ccba0(Holder00301740 *holder, Object016ab1d8 *path);

/* the script C function "CondorHasKnotPath" (FUN_002212a0 registers it):
 * for a condor (first argument) and a path (second), pushes what
 * FUN_003ccba0 gives for the condor's holder and the path; returns 1, or 0
 * without a condor or a path. The holder is read through a copy of the
 * condor's reference to it, dropped before the call (FUN_0031de50's form) */
int FUN_003ce190(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    Object016b9108 *second = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Condor0031e070 *condor = static_cast<Condor0031e070 *>(object);
    ArgumentReader00c8c290 secondReader(state, 1);
    FUN_00c8c290(&secondReader, &second);
    if (!second || !second->isKindOf(D_57dad78))
        return 0;
    Object016ab1d8 *path = static_cast<Object016ab1d8 *>(second);
    Holder00301740 *holder = Ref00503fb0<Holder00301740>(condor->holder6d0).get();
    pushInteger(state, FUN_003ccba0(holder, path));
    return 1;
}
