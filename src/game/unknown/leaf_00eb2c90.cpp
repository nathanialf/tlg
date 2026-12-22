/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00cf7fb0.h"
#include "tlg_game_object00eb2af0.h"

/* FUN_00eb2c90: slot 3 of Object00eb2af0: with the count at +0x30 at 0,
 * under the record's lock (+0x70 of the record at +0x28, read once before
 * the lock), the first body in the first world given the shape of its
 * component's "PhysicsShape" (+0x68 of the VolumeExt at +0x20, 0xeb2d91);
 * Object016b9ba0 is the same class, with its constructor and bounds */
void Object00eb2af0::slot3()
{
    if (unknown30 == 0) {
        Record00eb2af0 *record = record28;
        record->lock.lock();
        record->world->FUN_0005f5a0(
            bodyIds[0].value,
            static_cast<Object016b9ba0 *>(
                static_cast<Object016b9108 *>(static_cast<VolumeExt *>(ext20)->PhysicsShape.get()))
                ->shape());
        record->lock.unlock();
    }
}
