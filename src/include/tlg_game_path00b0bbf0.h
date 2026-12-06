/* src/include/tlg_game_path00b0bbf0.h: a point of the paths the owners of
 * leaf_00b0bbc0.cpp's force walk, and the direction FUN_007a5d90 gives near
 * one (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PATH00B0BBF0_H
#define TLG_GAME_PATH00B0BBF0_H

#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a point of a path, 0x90 bytes (`lea rax, [rax+rax*8]; shl
 * rax, 4`): its position, the direction of the path there at +0x20, and at
 * +0x50 to +0x64 its flags, the length to the next point and the links to the
 * next and previous points, each with a flag saying it is there */
struct PathPoint00b0bbf0 { /* derived name */
    Float4 position;       /* +0x0 */
    u8 unknown10[0x10];
    Float4 direction; /* +0x20 */
    u8 unknown30[0x20];
    u32 flags;       /* +0x50 */
    float length;    /* +0x54 */
    int hasNext;     /* +0x58 */
    int hasPrevious; /* +0x5c */
    int next;        /* +0x60 */
    int previous;    /* +0x64 */
    u8 unknown68[0x28];
};

/* derived name: into out[0..3], the path's direction at a distance along
 * the point at index, turned towards the next point's (forward) or the
 * previous one's within reach of either end; the neighbour must carry one of
 * the mask's flags when a mask is given. rax is not set at the return (an out
 * pointer, not a value returned through the hidden pointer), the store
 * through it is unaligned while the caller's vector is 16-aligned. */
void FUN_007a5d90(float *out, const PathPoint00b0bbf0 *path, int index, int forward, unsigned mask,
                  float reach, float distance); /* derived name */

#endif
