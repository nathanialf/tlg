/* src/include/tlg_game_pair013e3840.h: which entries of a fading target make
 * one limb (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PAIR013E3840_H
#define TLG_GAME_PAIR013E3840_H

/* derived names: the entries of a limb and the one beside them, 20 bytes per
 * limb: FUN_013e3840 and its three siblings turn the third by the second
 * (leaf_013e3840.cpp), FUN_00fa5620 takes the third's pose (0xfa567b) */
struct Pair013e3840 { /* derived name */
    int unknown0;
    int unknown4;
    int unknown8;
    int unknownc;
    int unknown10;
};

extern Pair013e3840 D_5acef60[4]; /* derived: the four limbs */

#endif
