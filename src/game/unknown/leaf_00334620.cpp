/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a8bc8.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_record057cb848.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* the record's entry of a name (leaf_002c06a0.cpp) */
Entry057cb848 *FUN_002c06a0(Record057cb848 *self, const char *string); /* derived name */

/* the script C function "CondorRequestSpaceCheck" (FUN_002212a0 registers it,
 * 0x2237c5): for a condor (first argument), two paths (second and third), a
 * mode (fourth), a mark (fifth) and a kind's name (sixth; "default" without
 * it): the condor's controller makes the check from them (FUN_00370820) and
 * names it. With the condor's flag 0x10, while the first path keeps more ahead
 * than the generator cuts less 1, the kind's entry has 1 more at +0x34 for
 * the check, put back behind it. One result when it was made: a table whose
 * "key" is that name. No results otherwise. */
// NONMATCHING: 324/336, 1,563 of 1,557 bytes (r933). Four of the twelve are the thread variable's access,
// which the base's linker relaxed. The other eight are the two names' releases (0x334b90 and 0x334bc8): the
// base reads each index once, this build again behind the count's drop. Both names go to FUN_00370820, which
// has no text yet: the link takes it to keep them.
int FUN_00334620(lua_State *state) /* derived name */
{
    const int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object)
        return 0;
    if (object->isKindOf(D_57cc6c8)) {
        Object016a8430 *condor = static_cast<Object016a8430 *>(object);
        Object016b9108 *first = 0;
        ArgumentReader00c8c290 second(state, 1);
        FUN_00c8c290(&second, &first);
        Object016b9108 *last = 0;
        ArgumentReader00c8c290 third(state, 2);
        FUN_00c8c290(&third, &last);
        if (first && last) {
            Object016ab1d8 *forward = static_cast<Object016ab1d8 *>(first);
            Object016ab1d8 *backward = static_cast<Object016ab1d8 *>(last);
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
            Entry057cb848 *entry = 0;
            float kept = 0.0f;
            if (condor->unknown19f4 & 0x10) {
                const float cut =
                    Ref00503fb0<Holder00301740>(condor->CondorPathGen).get()->cutFrontLen;
                if (condor->node && cut - 1.0f < forward->FrontRest) {
                    Record057cb848 *record =
                        static_cast<Record057cb848 *>(FUN_00c57870(condor->node, D_57cb848, 0));
                    if (record) {
                        entry = FUN_002c06a0(record, kind.string());
                        if (entry) {
                            kept = entry->unknown34;
                            if (kept > 0.0f)
                                entry->unknown34 = kept + 1.0f;
                        }
                    }
                }
            }
            const int made =
                FUN_00370820(Ref00503fb0<Object016a8bc8>(condor->CondorAi2Controller).get(), condor,
                             forward, backward, &key, mode, kind, mark);
            if (entry)
                entry->unknown34 = kept;
            if (made) {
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
