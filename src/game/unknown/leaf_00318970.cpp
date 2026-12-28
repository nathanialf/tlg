/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_hks.h"

/* derived name: a path made a copy of another (leaf_003c8010.cpp) */
void FUN_003c8010(Object016b2930 *self, Object016ab1d8 *source, Object016ab1d8 *path, int partial);

/* the script C function "CondorBuildActionPath" (FUN_002212a0 registers it,
 * 0x222880): for a condor (first argument) and a path (second), the path
 * put on the condor's navigation mesh, then by the third: 1, made again
 * from its goals (FUN_00516610 and FUN_00517010, whose answer is the
 * result); 0, made a copy of the path the fourth argument holds. The
 * generator's word at +0xec is set. One result, 1 where nothing is made. */
// NONMATCHING: 944 bytes for 948, 152 of 203 instructions the base's by position (round 2926D, linked mini). The base
// tests the kind for 1 at 0x318bad and for 0 at 0x318c2b; what else differs is not settled
int FUN_00318970(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_57cc6c8)) {
        Object016a8430 *condor = static_cast<Object016a8430 *>(object);
        Object016b9108 *second = 0;
        ArgumentReader00c8c290 secondReader(state, 1);
        FUN_00c8c290(&secondReader, &second);
        if (second && second->isKindOf(D_57dad78)) {
            Object016ab1d8 *path = static_cast<Object016ab1d8 *>(second);
            path->Navmesh.set(condor->navmesh.get());
            long kind = 0;
            ArgumentReader00c8c290 thirdReader(state, 2);
            FUN_00c8d080(&thirdReader, &kind);
            float result = 1.0f;
            if (kind == 1) {
                emptyPath(path);
                FUN_00516610(path);
                result = FUN_00517010(path, 0.0f, 0);
            } else if (kind == 0) {
                Object016b9108 *fourth = 0;
                ArgumentReader00c8c290 fourthReader(state, 3);
                FUN_00c8c290(&fourthReader, &fourth);
                if (fourth && fourth->isKindOf(D_57dad78))
                    FUN_003c8010(condor, static_cast<Object016ab1d8 *>(fourth), path, 0);
            }
            condor->CondorPathGen.get()->unknownec = 1;
            pushNumber(state, result);
            return 1;
        }
    }
    pushNumber(state, 1.0f);
    return 1;
}
