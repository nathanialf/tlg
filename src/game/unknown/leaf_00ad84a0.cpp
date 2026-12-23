/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b3ae8.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: tlg_game_object016b3ae8.h */
float Value004aeee0::Span::drawn() const
{
    return low + (high - low) * (rand() / (float)RAND_MAX);
}

/* derived name: tlg_game_object016b3ae8.h */
void Object016b3ae8::start(const Float4A &position, Value004aeee0 &value)
{
    unknown8 = false;
    unknown9 = false;
    unknownA = false;
    unknown40 = position;
    unknown50 = position;
    unknown60 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    time14 = value.span24.drawn();
    unknown18 = 0;
    unknown1c = value.unknown38;
    unknown20 = HUGE_VALF;
    held88.set(&value);
    unknownC = false;
    unknownB = false;
    unknownD = false;
    unknown10 = 0;
}
