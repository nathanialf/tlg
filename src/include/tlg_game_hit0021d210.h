/* src/include/tlg_game_hit0021d210.h: a query's hit filled from one triangle of a grid
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_HIT0021D210_H
#define TLG_GAME_HIT0021D210_H

#include "tlg_game_array01368c90.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_query013da830.h"
#include "tlg_math.h"

/* derived name: not written; eleven calls from six functions: 0x20d1a4, 0x748841, 0x7489c1, 0x7958e0,
 * 0x795955, 0x79610d, 0x796193, 0xf8e988, 0x1056157, 0x1056368, 0x133d6cb. Of the triangle it reads
 * three corners and nothing behind them (+0x0 to +0x28), and its callers hand it two classes that
 * begin with those (0x70 bytes each at 0x20d17a, 0x60 at 0x1056157 and 0x1056368). `part` goes whole to the
 * hit's +0x10 (0x21d21c, 0x21d221), `index` to its +0x50 (0x21d226), `place` is read as a point
 * (0x21d22a) */
void FUN_0021d210(const Vector01063ac0 *corners, QuerySource013da830 *hit, void *component,
                  Object016b9108 *component8, const FacePart0021d210 &part, int index,
                  const Float4A *place);

#endif
