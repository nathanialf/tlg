/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00d25a10.h"
#include "tlg_libc.h"

/* derived name: the frame made ready to be filled again: its block's cursor
 * back at the start, the counts at zero, the 64 blocks reset, the three
 * arrays other threads append to emptied under their locks with their blocks
 * kept, the fourth given back, the held object's parts emptied */
// NONMATCHING: 538/564 (2960 bytes against 2959). After the first two unlocks the next lock's constant stands above the
// reload of the lock's address in the base (0xd26e91, 0xd27031), below it here (42 of 42 such sites of the base: a
// question about the compiler, docs/DECISIONS-2.md D122); the last loop's index and count's address swap ebx and r13
// (spill weights .1398 and .1410).
void FUN_00d26810(Object00d25a10 *self)
{
    self->cursor = self->block;
    self->count29dd0 = 0;
    self->count29dd4 = 0;
    self->count29dd8 = 0;
    self->count29ddc = 0;
    self->count29de0 = 0;
    self->count29de4 = 0;
    self->pointer29de8 = 0;
    self->pointer29df0 = 0;
    self->count29df8 = 0;
    self->pointer29e00 = 0;
    self->pointer29e08 = 0;
    self->pointer29e10 = 0;
    self->pointer29e18 = 0;
    self->pointer31e20 = 0;
    self->pointer31e28 = 0;
    self->count31ea4 = 0;
    for (int i = 0; i < 64; ++i) {
        Object00d24b20 &block = self->blocks[i];
        block.view290 = 0;
        block.held.clear();
        block.pointer410 = 0;
        block.items418.removeAll();
        block.count334 = 0;
        block.count310 = 0;
        block.records2c8.removeAll();
        block.items2b0.removeAll();
        block.records2e0.removeAll();
        block.records2f8.removeAll();
        memset(block.rows370, 0, sizeof(block.rows370));
        block.items430.removeAll();
        block.items3b0.removeAll();
        block.items3c8.removeAll();
        block.items3e0.removeAll();
        block.items3f8.removeAll();
        for (int k = 0; k < 21; ++k)
            block.passes478[k].removeAll();
        block.items6b8.removeAll();
        block.items6d0.removeAll();
        block.items6e8.removeAll();
        block.items700.removeAll();
        block.items718.removeAll();
        for (int k = 0; k < 2; ++k) {
            block.sorted760[k].removeAll();
            block.keys730[k].removeAll();
        }
        block.pointer448 = 0;
        block.pointer458 = 0;
        block.items460.removeAll();
        block.items670.removeAll();
        block.items688.removeAll();
        block.items6a0.removeAll();
        block.flags = 0;
        block.layerCount = 0;
        block.unknowna49 = 0;
        block.unknowna4c = -1;
        block.unknowna50 = 0xff;
        block.index794 = -1;
        memset(block.light7d0, 0, sizeof(block.light7d0));
        block.pointer798 = 0;
        block.next = 0;
        for (int k = 0; k < 4; ++k)
            block.cascades[k] = 0;
        memset(block.layers, 0xff, sizeof(block.layers));
        block.name790.release();
    }
    self->holder31e30.array0.lock.lock();
    self->holder31e30.array0.removeAll();
    self->holder31e30.array0.lock.unlock();
    self->holder31e30.array18.lock.lock();
    self->holder31e30.array18.removeAll();
    self->holder31e30.array18.lock.unlock();
    self->holder31e30.array30.lock.lock();
    self->holder31e30.array30.removeAll();
    self->holder31e30.array30.lock.unlock();
    self->items31e78.clearOwned();
    if (Object016b8300 *held = self->held31e90.get()) /* derived name */
        held->reset();
    self->pointer31e98 = 0;
    self->unknown31ea0 = 0.0f;
    self->flag31ea8 = 0;
    self->pointer31ef0 = 0;
    self->pointers31ed8.removeAll();
}
