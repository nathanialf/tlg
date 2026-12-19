/* src/include/tlg_game_spring_value.h: the value a spring node keeps in its
 * owner's list (game region; docs/TARGETS.md). Every name here is derived:
 * the executable is stripped and no string names them. */
#ifndef TLG_GAME_SPRING_VALUE_H
#define TLG_GAME_SPRING_VALUE_H

/* derived names: a position following a target as a critically damped
 * spring (FUN_00590420) */
struct SpringValue590420 { /* derived name */
    float position;
    float target;    /* +0x4 */
    float velocity;  /* +0x8 */
    float stiffness; /* +0xc: the node's, taken on the first visit */

    /* the pull toward a target: the stiffness times the distance left
     * (src/game/unknown/spring_value.cpp; FUN_00590420 has it in line from
     * the link: its product keeps this unit's order, the stiffness first,
     * as a leaf of the caller's step, 0x590549 and 0x590551) */
    float force(float in) const; /* derived name */
};

#endif
