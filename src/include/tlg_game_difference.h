/* src/include/tlg_game_difference.h: the distance between two floats, taken in line by two units. */
#ifndef TLG_GAME_DIFFERENCE_H
#define TLG_GAME_DIFFERENCE_H

/* derived name: the distance between two floats, the greater one first (FUN_0081a140, 0x81a43d to 0x81a44a;
 * FUN_0083d5d0, 0x83d89b to 0x83d8a9) */
static inline float difference(float a, float b)
{
    return a - b > 0.0f ? a - b : b - a;
}

#endif
