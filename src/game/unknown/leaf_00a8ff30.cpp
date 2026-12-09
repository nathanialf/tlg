/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2930.h"
#include "tlg_game_name.h"
#include "tlg_hks_string.h"

/* derived names: the script C function "Ai2GetAnimStateTable"
 * (FUN_002212a0's registration, lea at 0x2220bd): reads its first argument
 * as an object through FUN_00c8c290, of the type D_5829020 points to (an
 * Ai2Ext, tlg_game_object016b2930.h), and its second, when there are two,
 * as an integer. Pushes a table with each name of the holder's two lists
 * (those at +0x248 and +0x278 when the integer is 0 or absent, else those at
 * +0x260 and +0x290) as a key to 1 and returns 1; returns 0 without an
 * object. */
int FUN_00a8ff30(lua_State *state) /* derived name */
{
    const int count = argumentCount(state);
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object)
        return 0;
    Object016b2930 *holder =
        object->isKindOf(D_5829020) ? static_cast<Object016b2930 *>(object) : 0;
    long value = 0;
    bool first = true;
    if (count == 2) {
        ArgumentReader00c8c290 valueReader(state, 1);
        FUN_00c8d080(&valueReader, &value);
        first = value == 0;
    }
    const Array05943280<Name> &states =
        first ? holder->playingAnimStates : holder->lastPlayingAnimStates;
    const Array05943280<Name> &userData =
        first ? holder->playingAdditiveAnimStates : holder->lastPlayingAdditiveAnimStates;
    FUN_00d91880(state, 0, states.size() + userData.size());
    const unsigned stateCount = states.size();
    for (unsigned i = 0; i < stateCount; ++i) {
        pushString(state, states.at(i).string());
        pushNumber(state, 1.0f);
        setTable(state);
    }
    const unsigned userDataCount = userData.size();
    for (unsigned i = 0; i < userDataCount; ++i) {
        pushString(state, userData.at(i).string());
        pushNumber(state, 1.0f);
        setTable(state);
    }
    return 1;
}
