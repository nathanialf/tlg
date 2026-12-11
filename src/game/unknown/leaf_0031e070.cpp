/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived name: a script C function: for a condor (first argument) and the
 * path its second argument names, clears the path's bit of the condor's
 * mask: with a third argument the bit it gives (FUN_00c8d080), else the
 * bit of each place the path holds in the condor's list; no results */
int FUN_0031e070(lua_State *state)
{
    const int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_57cc6c8)) {
        Object016a8430 *condor = static_cast<Object016a8430 *>(object);
        Name name;
        ArgumentReader00c8c290 second(state, 1);
        FUN_00c91140(&second, &name);
        Object016ab1d8 *path = findNamed<Object016ab1d8>(name, D_57dad78);
        if (path) {
            if (count == 3) {
                long bit = 0;
                ArgumentReader00c8c290 third(state, 2);
                FUN_00c8d080(&third, &bit);
                condor->pathMask &= ~(1ull << bit);
            } else {
                for (unsigned i = 0; i < condor->parts628.size(); ++i) {
                    if (condor->parts628.at(i).get() == path)
                        condor->pathMask &= ~(1ull << i);
                }
            }
        }
    }
    return 0;
}
