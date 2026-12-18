/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"

/* derived names: a holder of three arrays emptied: FUN_013442d0 first, then
 * each array's count cleared (the counted references of the second dropped,
 * its block kept), each array's state put back to 0, and the pointer at
 * +0x40 cleared. The element classes of the first and third arrays are not
 * traced (no element is destroyed: ints here). */
struct Object01343a80 { /* derived name */
    u8 unknown0[0x10];
    Array01343a80<int> unknown10;                         /* +0x10 */
    Array01343a80<Ref00503fb0<Object016b9108>> unknown28; /* +0x28 */
    void *unknown40;                                      /* +0x40 */
    Array01343a80<int> unknown48;                         /* +0x48 */
};

/* derived name: the three arrays' locks taken, in their order (`lock
 * cmpxchg` on +0x24, +0x3c and +0x5c at 0x13442fa, 0x13443b0, 0x1344476,
 * each with the creation lock's wait); FUN_01343a80 gives them back */
void FUN_013442d0(Object01343a80 *self) /* derived name */
{
    self->unknown10.lock.lock();
    self->unknown28.lock.lock();
    self->unknown48.lock.lock();
}

void FUN_01343a80(Object01343a80 *self) /* derived name */
{
    FUN_013442d0(self);
    self->unknown10.removeAll();
    self->unknown28.removeAll();
    self->unknown48.removeAll();
    self->unknown10.lock.unlock();
    self->unknown28.lock.unlock();
    self->unknown48.lock.unlock();
    self->unknown40 = 0;
}
