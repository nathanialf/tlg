/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_record01362b70.h"
#include "tlg_game_vector.h"

/* derived name: the w axis of func_006dbd70.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt) */
extern Vector4 D_5814c80;

/* derived name: the record emptied, its point the w axis (the float at
 * +0x50 after the ints keeps them one store each: the build's store merge
 * walks up only over stores of the last one's type) */
void Record01362b70::reset()
{
    state0 = 0;
    point10 = Float4A(D_5814c80);
    held20.clear();
    near28 = 0.0f;
    near2c = 0.0f;
    far30 = FLT_MAX;
    far34 = FLT_MAX;
    unknown38 = 0;
    unknown40 = 0;
    unknown48 = 0;
    unknown4c = 0;
    unknown50 = 0.0f;
    held58.clear();
    held60.clear();
    held68.clear();
    unknown70 = 0;
}
