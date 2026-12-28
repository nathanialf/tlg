/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01368c90.h"

/* FUN_00208a00: the references of another array of components copied, the
 * emptying in its own body: FUN_00206df0, FUN_002075e0, FUN_00207e70
 * and FUN_0073ea20 copy theirs, at +0x58 and +0x50 of their holders, with it */
void Elements0021e410::operator=(const Elements0021e410 &other)
{
    if (this == &other)
        return;
    const unsigned size = other.count;
    removeAll();
    if (capacity != size) {
        capacity = size;
        const unsigned bytes = size * sizeof(Ref00503fb0<Object016b9108>);
        Owner05943280 *first = D_5943280[allocator].get();
        data = static_cast<Ref00503fb0<Object016b9108> *>(
            reallocateBlock(data, bytes, alignof(Ref00503fb0<Object016b9108>), first));
    }
    if (size) {
        count = size;
        const Ref00503fb0<Object016b9108> *values = other.data;
        for (unsigned i = 0; i < count; ++i)
            new (&data[i]) Ref00503fb0<Object016b9108>(values[i]);
    }
}
