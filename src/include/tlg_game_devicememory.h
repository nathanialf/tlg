/* src/include/tlg_game_devicememory.h: a block given back to the render
 * device's memory (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_DEVICEMEMORY_H
#define TLG_GAME_DEVICEMEMORY_H

/* derived names: a block of the device's garlic heap, or of its onion one,
 * given back and counted (JsDevice's own two), nothing done for none. In the
 * device's file (leaf_01306470.cpp, beside the two that allocate); the link
 * inlines both (JsComputeContext's destructors, which read the device before
 * the block's test, 0x130020b) */
void deallocateGarlic(void *address); /* derived name */
void deallocateOnion(void *address);  /* derived name */

#endif
