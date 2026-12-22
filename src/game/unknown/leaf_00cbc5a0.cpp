/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_registry00cb8240.h"

/* derived names: the object of a type under a name (tlg_game_object05945a38.h
 * describes it). The name is copied for the call (`lock inc` at 0xcbc5e1,
 * released at 0xcbc7ed), so a caller's temporary is only read. The made
 * object's name at +0xc is passed by address. */
Object016b9108 *FUN_00cbc5a0(Object05945a38 *owner, Type00503fb0 *type, const Name &name, int mode)
{
    if (!type)
        return 0;
    Name copy(name);
    if (copy.index) {
        Object016b9108 *named = static_cast<Object016b9108 *>(D_17ac870[copy.index].record18);
        if (named && ((named->flags16 & 4) || D_16dc098)) {
            if (mode != 1)
                return named->type == type ? named : 0;
            FUN_00cbc2d0(owner, named, Name());
        }
    }
    MutexLock013847e0 lock(owner->lock201028);
    Object016b9108 *object = 0;
    Object016b9108 *(*create)(Type00503fb0 *type, const Name *name) = type->create;
    if (create) {
        Owner05943280 *heap = D_16dc090;
        if (!heap) {
            heap = D_5943280[0].get();
            D_16dc090 = heap;
        }
        D_16dc090 = D_5943280[1].get();
        bool making = D_16dc089;
        D_16dc089 = true;
        Object016b9108 *made = create(type, &copy);
        D_16dc089 = making;
        if (type->listener)
            type->listener->created(made);
        D_16dc090 = heap;
        if (made) {
            FUN_00cbb990(owner, type, made, &made->name);
            object = made;
        }
    }
    return object;
}
