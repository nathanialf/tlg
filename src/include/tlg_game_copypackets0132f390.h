/* src/include/tlg_game_copypackets0132f390.h: the graphics library's copies by the GPU, in packets
 * of at most 0x1ffffc bytes (leaf_0132f390.cpp). Every name here is derived. */
#ifndef TLG_GAME_COPYPACKETS0132F390_H
#define TLG_GAME_COPYPACKETS0132F390_H

#include "tlg_types.h"

#include "tlg_game_commandbuffer.h"

/* a drawing queue's copy */
void FUN_0132f390(CommandBuffer01496a80 *buffer, u64 dst, u64 src, u32 bytes); /* derived name */
/* a compute queue's copy, in line in AsyncCopyResource (leaf_01302700.cpp) */
void copyData01302700(CommandBuffer01496a80 *buffer, void *dst, const void *src,
                      u32 bytes); /* derived name */

#endif
