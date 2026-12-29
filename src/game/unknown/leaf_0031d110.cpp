/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

/* derived names: what FUN_003c8210 is asked and what it answers, by the
 * fields FUN_0031d110 gives and reads; the answers' names are the keys of the
 * script's table (0x31d4a7 on) */
struct Query003c8210 { /* derived name */

    Query003c8210() : foundCross(0), connectAngle(0.0f), restLen(0.0f) {}

    Object016ab1d8 *path; /* +0x0 */
    int unknown8;         /* +0x8: the script's third argument */
    int unknownc;         /* +0xc: its fourth, 0 without it */
    int foundCross;       /* +0x10 */
    Float4A crossPos;     /* +0x20 */
    Float4A approachDir;  /* +0x30 */
    float connectAngle;   /* +0x40 */
    float restLen;        /* +0x44 */
};

/* derived name: the condor's path generator answers the query; not traced */
void FUN_003c8210(Holder00301740 *generator, Object016a8430 *condor, Query003c8210 *query);

/* the script C function "CondorCalcPathRest" (its address
 * taken at 0x222930): for a
 * condor (first argument, of Ai2Ext's type) and a path (second), the query
 * its path generator answers with the third and fourth arguments. With a
 * fifth that is not 0 the five answers are the results; without it one
 * table of them. No results without the two objects. */
// NONMATCHING: 180/283 instructions in place, 1298 of 1295 bytes; the first unequal instruction of the base is at 0x31d19d.
int FUN_0031d110(lua_State *state) /* derived name */
{
    const int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOfInLine(D_5829020)) {
        Object016a8430 *condor = static_cast<Object016a8430 *>(object);
        Object016b9108 *last = 0;
        ArgumentReader00c8c290 second(state, 1);
        FUN_00c8c290(&second, &last);
        if (last && last->isKindOfInLine(D_57dad78)) {
            Object016ab1d8 *path = static_cast<Object016ab1d8 *>(last);
            s64 from = 0;
            ArgumentReader00c8c290 third(state, 2);
            FUN_00c8c990(&third, &from);
            s64 to = 0;
            if (count > 3) {
                ArgumentReader00c8c290 fourth(state, 3);
                FUN_00c8c990(&fourth, &to);
            }
            s64 apart = 0;
            if (count > 4) {
                ArgumentReader00c8c290 fifth(state, 4);
                FUN_00c8c990(&fifth, &apart);
            }
            Query003c8210 query;
            query.path = path;
            query.unknown8 = from;
            query.unknownc = to;
            FUN_003c8210(Ref00503fb0<Holder00301740>(condor->CondorPathGen).get(), condor, &query);
            if (apart) {
                pushNumber(state, query.restLen);
                pushNumber(state, query.foundCross);
                FUN_00c8aa70(state, &query.approachDir);
                FUN_00c8aa70(state, &query.crossPos);
                pushNumber(state, query.connectAngle);
                return 5;
            }
            FUN_00d91880(state, 0, 0);
            pushString(state, "restLen");
            pushNumber(state, query.restLen);
            setTable(state);
            pushString(state, "approachDir");
            FUN_00c8aa70(state, &query.approachDir);
            setTable(state);
            pushString(state, "foundCross");
            pushNumber(state, query.foundCross);
            setTable(state);
            pushString(state, "crossPos");
            FUN_00c8aa70(state, &query.crossPos);
            setTable(state);
            pushString(state, "connectAngle");
            pushNumber(state, query.connectAngle);
            setTable(state);
            return 1;
        }
    }
    return 0;
}
