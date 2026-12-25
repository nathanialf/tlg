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

void debugDrawValue(const float &value); /* derived name */
/* derived name: a triangle a walk has found, its distance and its number, beside the object it is
 * shown with, null for none (FUN_0021f350's callers set that one, 0x747e15, 0x747ea0 and 0x133cc0e).
 * INFERRED, from FUN_0021f350's held values and its tests */
void debugDrawFound(const float &distance, const unsigned &number,
                    const void *const &object); /* derived name */
/* derived name: what a grid's triangles are shown with, null for nothing. Its trace: FUN_0021e410 and
 * FUN_0021e920 read their last argument nowhere (its register is written over at 0x21e42c and
 * 0x21efe9), and their callers set it (0x20c8c2, 0x20c8f0), as D110's callers do. INFERRED: which
 * draw it was, and where in the two it stood */
void debugDrawShown(const void *const &object); /* derived name */
void debugDrawVector(const Float4A &value);     /* derived name */
/* derived name: a point in a colour, with the draw's flags (FUN_0051b500's
 * callers load both for it, 0x51b35c and 0x51b361) */
void debugDrawVector(const Float4A &value, const unsigned &colour,
                     const unsigned &flags); /* derived name */
/* derived name: the point numbered `index` of a series */
void debugDrawPoint(const Float4A &point, unsigned index); /* derived name */
/* derived name: an object the caller found (its address only) */
void debugDrawObject(const void *object); /* derived name */

#endif
