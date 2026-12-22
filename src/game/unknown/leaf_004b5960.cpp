/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted004b5ff0.h"

extern Name D_57d7890; /* derived name: the empty name (func_004b0100.cpp) */

/* derived names: the entries emptied with room for the holder's objects,
 * then one entry appended for each object whose source answers its slot 5
 * and that is shown (+0x58 bit 0): the names of the source's object and
 * component when the object took the source's answer, the flags, and the
 * object's place, moved by 1000 on both axes for the holder's current one
 * (+0x50). Both growths of the array look the owner up in the block's
 * header with a null default (0x4b5a78, 0x4b5cad). Called by the script
 * function FUN_0046e0f0. */
// NONMATCHING: the place's two lanes are not loaded as one pair (rounds 2178C to 2198C): the
// vectoriser takes the join's values in their order in the block, y before x here, so their loads
// do not run on; the base's are x before y (0x4b5c10)
void FUN_004b5960(Holder004b5760 *holder, Array05943280<Entry0046e0f0> *entries) /* derived name */
{
    entries->clearOwned(holder->objects28.size());
    const int count = holder->objects28.size();
    for (int i = 0; i < count; ++i) {
        SoldierTargetInfo *object = holder->objects28[i].get();
        if (!object->soldierTarget.get() || !object->soldierTarget.get()->slot5() ||
            !(object->recognitionFlags & 1))
            continue;
        Entry0046e0f0 entry;
        if (object->taken87) {
            if (SoldierTarget *source = object->soldierTarget.get()) {
                entry.name0 = source->entity.get()->name;
                entry.name4 = source->component.get() ? source->component.get()->name58 : D_57d7890;
            }
        }
        entry.made8 = true;
        SoldierTarget *source = object->soldierTarget.get();
        const bool attached = source->slot5() && source->component.get() &&
                              (source->hidden || (source->component.get()->flags5c & 1));
        const unsigned flags5c = object->aiRecognitionFlags;
        entry.flaga =
            attached || (!(flags5c & 8) && ((object->recognitionFlags & 0x100) || (flags5c & 3)));
        const unsigned flags58 = object->recognitionFlags;
        entry.flag9 = (flags58 & 1) && object->value64 <= 0.0f;
        entry.flagb = (flags5c & 2) != 0;
        entry.flagc = (flags58 & 0x80) != 0;
        Point004b5960 place = object->place88;
        if (object == holder->current50.get()) {
            const Point004b5960 offset = {1000.0f, 1000.0f};
            place += offset;
        }
        entry.place10 = place;
        entries->pushOwned(entry);
    }
}
