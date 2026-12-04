/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_value004af700.h"

/* derived name: the w axis of func_006dbd70.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5814c80;

/* derived names: a record the functions 0x6d2bf0 to 0x742080 reset (their
 * bodies not traced): a state, a counted reference, a point, a box's extent
 * left as the largest floats, a name, a range from zero to the largest
 * float and a second point */
struct Record013622f0 {                      /* derived name */
    int state0;                              /* +0x0 */
    AtomicRef0045c470<Object016b9108> held8; /* +0x8 */
    Value004af700 point10;                   /* +0x10 */
    float extent20[4];                       /* +0x20 */
    Name name30;                             /* +0x30 */
    float near34;                            /* +0x34 */
    float far38;                             /* +0x38 */
    u8 unknown3c[0x4];
    Value004af700 point40; /* +0x40 */

    void reset(); /* derived name */
};

/* derived name: the record emptied (called from 6 functions); the base's
 * one 8-byte store of the range is the build's merge of the two floats */
void Record013622f0::reset()
{
    state0 = 0;
    held8.clear();
    extent20[0] = FLT_MAX;
    extent20[1] = FLT_MAX;
    extent20[2] = FLT_MAX;
    extent20[3] = 0.0f;
    point10.set(D_5814c80);
    name30.release();
    near34 = 0.0f;
    far38 = FLT_MAX;
    point40.set(D_5814c80);
}
