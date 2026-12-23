/* src/include/tlg_game_debug_draw.h: the game's debug draws. derived names
 * throughout. A draw of a debug build takes the value it shows by const
 * reference; in the retail build its body is empty (src/game/debug_draw.cpp),
 * the link inlines it at every call and the executable keeps no copy of it.
 * Its trace is in the callers: a local whose address escaped at the unit's
 * own pipeline, so the calls after it were not marked as tail calls
 * (FUN_003447b0's four sines, each a call with one shared epilogue). */
#ifndef TLG_GAME_DEBUG_DRAW_H
#define TLG_GAME_DEBUG_DRAW_H

struct Float4A; /* tlg_math.h */

void debugDrawValue(const float &value);    /* derived name */
void debugDrawVector(const Float4A &value); /* derived name */
/* derived name: a point in a colour, with the draw's flags (FUN_0051b500's
 * callers load both for it, 0x51b35c and 0x51b361) */
void debugDrawVector(const Float4A &value, const unsigned &colour,
                     const unsigned &flags); /* derived name */
/* derived name: the point numbered `index` of a series */
void debugDrawPoint(const Float4A &point, unsigned index); /* derived name */
/* derived name: an object the caller found (its address only) */
void debugDrawObject(const void *object); /* derived name */

#endif
