/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_object016ac7c8.h"

extern Name D_5826494; /* derived name: a message's kind (func_00a04340.cpp) */

/* derived name: unlinkAll() (tlg_game_links00c63970.h) over the dispatcher given, read ahead of the tests
 * (0x712b90). The same walk over 0x59396d0 stands in FUN_0076cd70 and in FUN_007b2c00 */
static inline void unlinkAllFrom(Dispatcher00c644d0 *links,
                                 AtomicRef0045c470<Object016bdb18> &reference)
{
    const Object016bdb18 *linked = reference.get();
    if (linked && linked->links.size() != 0) {
        for (int i = linked->links.size() - 1; i >= 0; --i) {
            const Link00c63970 &link = reference.get()->links.at(i);
            for (unsigned n = link.count; n != 0; --n)
                FUN_00c63970(links, link.first, link.second, reference);
        }
    }
}

/* derived name: the character's three queues taken out of the dispatcher and linked again: to what the
 * sensor sends, to the kinds of message the character's names give, and to what its three bodies send.
 * Called by the constructor and by the script function FUN_007d8be0 */
void FUN_00712b60(Object016ac7c8 *self)
{
    unlinkAllFrom(D_59396d0, self->unknownb40);
    unlinkAllFrom(D_59396d0, self->unknownb48);
    unlinkAllFrom(D_59396d0, self->unknownb50);
    FUN_00c633b0(D_59396d0, Name(), self->OverlapSensorExt->name, self->unknownb40);
    FUN_00c633b0(D_59396d0, Name(), self->OverlapSensorExt->name, self->unknownb40);
    FUN_00c633b0(D_59396d0, self->General_EventIdVolumeEnter, Name(), self->unknownb48);
    FUN_00c633b0(D_59396d0, self->General_EventIdVolumeLeave, Name(), self->unknownb48);
    FUN_00c633b0(D_59396d0, self->namedObjectKind, Name(), self->unknownb48);
    FUN_00c633b0(D_59396d0, self->part5f50.addKind, Name(), self->unknownb40);
    FUN_00c633b0(D_59396d0, self->part5f50.removeKind, Name(), self->unknownb40);
    FUN_00c633b0(D_59396d0, self->part5f50.setKind, Name(), self->unknownb40);
    FUN_00c633b0(D_59396d0, self->flagKind, Name(), self->unknownb40);
    FUN_00c633b0(D_59396d0, D_5826494, self->bodyc00.get()->name, self->unknownb50);
    FUN_00c633b0(D_59396d0, D_5826494, self->body12c0.get()->name, self->unknownb50);
    FUN_00c633b0(D_59396d0, D_5826494, self->bodye80.get()->name, self->unknownb40);
}
