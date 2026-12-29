/* src/include/tlg_game_animation013cfde0.h: the animation a name leads to for a joint (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ANIMATION013CFDE0_H
#define TLG_GAME_ANIMATION013CFDE0_H

#include "tlg_game_joint013eb0a0.h"

class AnimationClip;
class Object016c7fb0;

/* derived names: an animation and the int the found entry gives, -1 for none; returned in rax:edx
 * (0x13d00b9, 0x13d00d2). Empty, no animation and -1. */
struct Animation013cfde0 { /* derived name */

    Animation013cfde0() : animation(0), frame(-1) {}

    Object016c7fb0 *animation;
    int frame;
};

/* derived name: the animation the name of an index leads to, or with no name the one bound to the
 * clip, or without a clip to the clip of the joint's machine. The index is read through the
 * reference (0x13cfe15); a caller without a name passes a zero of its own that it does not release
 * (0xf37a40, 0xf7b8ff, 0x1014e23). */
Animation013cfde0 FUN_013cfde0(const Joint013eb0a0 *joint, const AnimationClip *clip,
                               const unsigned &nameIndex); /* derived name */

#endif
