/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b20d0.h"
#include "tlg_math.h"

/* derived names: what FUN_00a53eb0 gathers into, handed to it by
 * FUN_00a4a4e0 (0xa4a617) and FUN_00a50350 (0xa50404), which give its
 * address: the point the volumes are asked about (the volume's slot 45 is
 * called with the gather's own address in rsi, 0xa53ed9), the volumes and
 * their values, either absent, and their count */
struct Gather00a53eb0 {                                  /* derived name */
    Float4A point;                                       /* +0x0 */
    Array05943280<Ref00503fb0<Object016b20d0>> *volumes; /* +0x10 */
    Array05943280<float> *values;                        /* +0x18 */
    int count;                                           /* +0x20 */
};

/* FUN_00a53eb0 (returns 1 to go on): a sound volume whose value at the
 * point (slot 45) is above zero is counted, a reference to it appended to
 * the volumes (FUN_00a51bc0, the array's push) and its value to the values
 * where they are given */
int FUN_00a53eb0(Object016b20d0 *volume, Gather00a53eb0 *gather) /* derived name */
{
    const float value = volume->slot45(gather->point);
    if (value > 0) {
        Array05943280<Ref00503fb0<Object016b20d0>> *volumes = gather->volumes;
        Array05943280<float> *values = gather->values;
        if (volumes)
            volumes->push(Ref00503fb0<Object016b20d0>(volume));
        if (values)
            values->push(value);
        ++gather->count;
    }
    return 1;
}
