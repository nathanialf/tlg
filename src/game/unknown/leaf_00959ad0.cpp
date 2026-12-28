/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_multibase.h"
#include "tlg_game_object016ba158.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record0095be70.h"

/* derived name: slot 9 of the vtable at 0x16c7b78 (its thunk 0x95a1b0 for the base at +0x120): under
 * the lock of the renderable's batches, a new batch in every place, drawn with the record's material
 * and its definition as triangles; 0 without a material or a definition, or when a batch cannot be
 * made, the batches then let go (the lock is left taken there, 0x959ddf to 0x95a100). */
// NONMATCHING: 1,877 bytes for 1,759, 340 of 408 instructions aligned in a mini (round 2844S).
int Object016c7b78::FUN_00959ad0(Record0095be70 *record)
{
    const Ref00503fb0<Object016b8a10> material(record->material);
    if (!material.get() || !material.get()->definition.get())
        return 0;

    references68.lock.lock();
    for (unsigned i = 0; i < references68.size(); ++i) {
        const Ref00503fb0<Object016ba158> batch(
            static_cast<Object016ba158 *>(D_5945a38->object(Name(), D_5948178)));
        if (!batch.get()) {
            references68.removeAll();
            return 0;
        }
        batch.get()->held50.set(material.get());
        Object016b8b70 *definition = material.get()->definition.get();
        batch.get()->held28.set(definition);
        if (definition)
            definition->connectedToBatch = 1;
        batch.get()->primType = 3;
        batch.get()->start = 0;
        batch.get()->numTris = 0;
        references68.at(i).set(batch.get());
    }
    references68.lock.unlock();
    held80.set(static_cast<Object016b9108 *>(0));
    renderableFlags |= 1;
    return 1;
}
