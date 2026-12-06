/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted004b5ff0.h"

extern Name D_57d7890; /* derived name: the empty name (func_004b0100.cpp) */

/* derived names: the entries emptied with room for the holder's objects,
 * then one entry appended for each object whose source answers its slot 5
 * and that is shown (+0x58 bit 0): the names of the source's object and
 * component when the object took the source's answer, the flags, and the
 * object's place, moved by 1000 on both axes for the holder's current one
 * (+0x50). Called by the script function FUN_0046e0f0. */
// NONMATCHING: single unit 1153 bytes against 1217, the blocks in the base's order but for the
// component's flag test (placed out of line here). The base loads the place as two 32-bit lanes
// (`vpmovzxdq xmm0, [r12+0x88]`, `vpshufd 0xe8` before the add, `vpmovzxdq` after, the stores
// `vmovd`/`vpextrd`, 16 bytes spilled across the growth); here it is one `vmovq` of two floats.
void FUN_004b5960(Holder004b5760 *holder, Array05943280<Entry0046e0f0> *entries) /* derived name */
{
    entries->clear(holder->objects28.size());
    const int count = holder->objects28.size();
    for (int i = 0; i < count; ++i) {
        Counted004b5ff0 *object = holder->objects28[i].get();
        if (!object->source50.get() || !object->source50.get()->slot5() || !(object->flags58 & 1))
            continue;
        Entry0046e0f0 entry;
        if (object->taken87) {
            if (Source004b5760 *source = object->source50.get()) {
                entry.name0 = source->object28->name;
                entry.name4 = source->component30 ? source->component30->name58 : D_57d7890;
            }
        }
        entry.made8 = true;
        Source004b5760 *source = object->source50.get();
        const bool attached = source->slot5() && source->component30 &&
                              (source->flag3c || (source->component30->flags5c & 1));
        const unsigned flags5c = object->flags5c;
        entry.flaga = attached || (!(flags5c & 8) && ((object->flags58 & 0x100) || (flags5c & 3)));
        const unsigned flags58 = object->flags58;
        entry.flag9 = (flags58 & 1) && object->value64 <= 0.0f;
        entry.flagb = (flags5c & 2) != 0;
        entry.flagc = (flags58 & 0x80) != 0;
        Point004b5960 place = object->place88;
        if (object == holder->current50.get()) {
            const Point004b5960 offset = {1000.0f, 1000.0f};
            place = place + offset;
        }
        entry.place10 = place;
        entries->push(entry);
    }
}
