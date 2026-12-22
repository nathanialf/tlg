#ifndef TLG_GAME_EASE_CURVE_H
#define TLG_GAME_EASE_CURVE_H

/* derived name: a cubic curve from 0 to 1 through two control values, a
 * function of its own unit: FUN_00c10900's mode 2 (both controls 1) has the
 * product `t * sum` that only the link's folding of the constants writes
 * (0xc109d7) */
float easeCurve(float t, float first, float second);

#endif
