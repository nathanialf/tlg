/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived names: the condor (D_57cc6c8's type) as this function reads it:
 * the paths it was given at +0x628 (FUN_002a8510 appends to the array; a
 * reference each) and at +0x640 a mask of them, bit i for the path at i */
class Condor0031e070 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x604];
    Array05943280<Ref00503fb0<Object016ab1d8>> paths; /* +0x628 */
    u64 pathMask;                                     /* +0x640 */
};

extern Type00503fb0 *D_57cc6c8; /* derived name: the condor's type */
extern Type00503fb0 *D_57dad78; /* derived name: the path's type (Object016ab1d8's) */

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
        Condor0031e070 *condor = static_cast<Condor0031e070 *>(object);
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
                for (unsigned i = 0; i < condor->paths.size(); ++i) {
                    if (condor->paths.at(i).get() == path)
                        condor->pathMask &= ~(1ull << i);
                }
            }
        }
    }
    return 0;
}
