/* src/include/tlg_game_record013622f0.h: a record of two points, an extent and
 * a counted reference reset as one (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD013622F0_H
#define TLG_GAME_RECORD013622F0_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_value004af700.h"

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

#endif
