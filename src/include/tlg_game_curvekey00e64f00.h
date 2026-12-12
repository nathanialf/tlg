/* A curve's key as the script hands it over (FUN_00e64f00). */
#ifndef TLG_GAME_CURVEKEY00E64F00_H
#define TLG_GAME_CURVEKEY00E64F00_H

#include "tlg_types.h"

/* derived name: one key of a curve read from a script table (FUN_00e64f00:
 * 12 bytes, four 16-bit words and a float stored from 0xe653e6); the
 * members are named by the table's keys ("type": 1 for "Line", 0 for
 * "Step", 2 for "Spline"; "valueIdx", "tangentIdx0", "tangentIdx1",
 * "time"). */
struct CurveKey00e64f00 { /* derived name */
    u16 type;             /* +0x0 */
    u16 valueIdx;         /* +0x2 */
    u16 tangentIdx0;      /* +0x4 */
    u16 tangentIdx1;      /* +0x6 */
    float time;           /* +0x8 */
};

#endif
