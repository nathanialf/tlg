/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"

/* derived names: the script C function "CalcLagrange_C" ("CalcLagrange()";
 * FUN_001bd010, lea at 0x1db44d): reads x and two points (x1, y1) and (x2,
 * y2) as numbers (FUN_00c8d380) and pushes the value at x of the Lagrange
 * polynomial through (0, 0), the two points and (1, 1); one result. */
int FUN_001b2b20(lua_State *state) /* derived name */
{
    float x = 0.0f;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8d380(&reader, &x);
    float x1 = 0.0f;
    float x2 = 0.0f;
    float y1 = 0.0f;
    float y2 = 0.0f;
    ArgumentReader00c8c290 second(state, 1);
    ArgumentReader00c8c290 third(state, 2);
    ArgumentReader00c8c290 fourth(state, 3);
    ArgumentReader00c8c290 fifth(state, 4);
    FUN_00c8d380(&second, &x1);
    FUN_00c8d380(&third, &y1);
    FUN_00c8d380(&fourth, &x2);
    FUN_00c8d380(&fifth, &y2);
    const float xs[4] = {0.0f, x1, x2, 1.0f};
    const float ys[4] = {0.0f, y1, y2, 1.0f};
    float result = 0.0f;
    for (int i = 0; i < 4; ++i) {
        float term = ys[i];
        for (int j = 0; j < 4; ++j)
            if (j != i)
                term *= (x - xs[j]) / (xs[i] - xs[j]);
        result += term;
    }
    HksObject *top = state->top;
    top->value.number = result;
    top->type = 3;
    state->top = top + 1;
    return 1;
}
