/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_condor0031e070.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived name: a script C function: for a condor (first argument), a path
 * not in use (FUN_0031db80) given the condor's part's +0x338 and +0x3a0 and
 * its holder's values; with a path, pushes the path's name, the path and its
 * index and returns 3, else returns 0. The holder is read through a copy of
 * the condor's reference to it, dropped before its fields are read. Equal
 * only with raiseReference's unit (func_00c14bc0.cpp) and isKindOf's
 * (func_00503fb0.cpp), which the link inlines here */
int FUN_0031de50(lua_State *state)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Condor0031e070 *condor = static_cast<Condor0031e070 *>(object);
    unsigned long index = 0;
    Object016ab1d8 *path = FUN_0031db80(condor, &index);
    Holder00301740 *holder = Ref00503fb0<Holder00301740>(condor->holder6d0).get();
    Object016ab1d8 *part = condor->part120.get();
    path->Interval = part->Interval;
    path->TurnRadius = holder->unknownb0->unknown8;
    path->WallSensorRadiusMul = part->WallSensorRadiusMul;
    path->FrontLen = holder->unknown8c;
    path->BackLen = holder->unknown90;
    if (!path)
        return 0;
    FUN_013aacc0(state, path->name.string(), path->name.length());
    FUN_00c89360(state, path);
    pushInteger(state, index);
    return 3;
}
