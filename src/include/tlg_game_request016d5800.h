/* src/include/tlg_game_request016d5800.h: the navigation mesh's request of
 * kind 9 (game region; docs/TARGETS.md): the heights of the ground under a
 * number of points between two. Every name here is derived. */
#ifndef TLG_GAME_REQUEST016D5800_H
#define TLG_GAME_REQUEST016D5800_H

#include "tlg_game_request00912740.h"

/* derived names: one point's answer: the height, and whether there is one
 * (`cmp byte [rbp+rdx*8-0x36c], 0`, then the height read, 0x11b6608) */
struct Height016d5800 { /* derived name */
    float height;       /* +0x0 */
    bool found;         /* +0x4 */
};

/* derived names: the request whose vtable is at 0x16d5800
 * (config/vtables.derived.base.txt), its two slots the shared empty
 * destructor and the shared deleting one: where the answers go, the two
 * ends, two lengths and the number of points between them (21 with 0.2 and
 * 3 at 0x11b657b, 16 with 0.15 and 2 at 0x10ac1f3) */
class Object016d5800 : public Request00912740 /* derived name */
{
  public:
    Object016d5800(Height016d5800 *heights, const Float4 &from, const Float4 &to, float unknown40,
                   int count, float unknown48)
        : Request00912740(9), heights(heights), from(from), to(to), unknown40(unknown40),
          count(count), unknown48(unknown48)
    {
    }

    virtual ~Object016d5800() {}

    Height016d5800 *heights; /* +0x10 */
    Float4A from;            /* +0x20 */
    Float4A to;              /* +0x30 */
    float unknown40;         /* +0x40 */
    int count;               /* +0x44 */
    float unknown48;         /* +0x48 */
};

#endif
