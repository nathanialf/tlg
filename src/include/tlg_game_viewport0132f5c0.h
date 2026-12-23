/* src/include/tlg_game_viewport0132f5c0.h: the graphics library's
 * viewport, scissor and guard bands for a rectangle. Every name here is derived. */
#ifndef TLG_GAME_VIEWPORT0132F5C0_H
#define TLG_GAME_VIEWPORT0132F5C0_H

#include "tlg_types.h"

#include "tlg_game_commandbuffer.h"

/* the screen set up for the rectangle between the edges given, with the depth's scale and offset
 * (gnmx/leaf_0132f5c0.cpp) */
void FUN_0132f5c0(CommandBuffer01496a80 *buffer, u32 left, u32 top, u32 right, u32 bottom,
                  float zScale, float zOffset); /* derived name */

#endif
