/* src/include/tlg_game_debug_axis.h: the debug draw of a joint's axis, empty
 * in the retail build as those of tlg_game_debug_draw.h are (defined with
 * them in src/game/debug_draw.cpp). derived names throughout. Its trace is in
 * the callers: the axis is computed and its slot never read (0xf6a5fa and
 * 0xf6b00a in FUN_00f6a330), and in the solver of a limb only where the record
 * names a skeleton, which nothing else reads (0x13df892 to 0x13df8a3 in
 * FUN_013df660, 0xf6ad19 to 0xf6ad32 in FUN_00f6a330) */
#ifndef TLG_GAME_DEBUG_AXIS_H
#define TLG_GAME_DEBUG_AXIS_H

#include "tlg_game_object00c1b7f0.h" /* Object013cd320 */
#include "tlg_math.h"

/* derived name: an axis from its place, on the skeleton it is drawn for */
void debugDrawAxis(const Object013cd320 *skeleton, const Float4A &from,
                   const Float4A &axis); /* derived name */

#endif
