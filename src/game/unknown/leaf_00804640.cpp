/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_bhvnode.h"
#include "tlg_game_object016ae1c0.h"
#include "tlg_game_object05945a38.h"

/* derived name: the length in frames of what the name names in the
 * registry's unnamed object of the type D_57fbe40 points to, -1 when it is
 * not there */
static int frames(const Name &name) /* derived name */
{
    CustomAnimationClip *list =
        static_cast<CustomAnimationClip *>(D_5945a38->object(Name(), D_57fbe40));
    Object016b7a40 *found = FUN_00be0220(list, name, 0);
    return found ? found->frames - 1 : -1;
}

/* derived name: the length in frames of the owner's record by its mode:
 * the sum of the first list, the longest of the second, the third's last
 * entry against that longest, the largest of the three, or the seconds at 30
 * frames each; -1 for an empty list */
int FUN_00804640(Object016ae1c0 *self)
{
    int sum = -1;
    if (self->step320->marks80.size()) {
        sum = 0;
        for (unsigned i = 0; i < self->step320->marks80.size(); i++)
            sum += frames(self->step320->marks80.at(i).get()->name24);
    }
    int longest = -1;
    for (unsigned i = 0; i < self->step320->cues68.size(); i++) {
        Cue00804df0 *entry = self->step320->cues68.at(i).get();
        if (entry->skip)
            continue;
        int length = frames(entry->name2c);
        if (longest < length)
            longest = length;
    }
    int last = -1;
    for (unsigned i = 0; i < self->step320->branches50.size(); i++) {
        Branch00804df0 *entry = self->step320->branches50.at(i).get();
        if (entry->skip)
            continue;
        int length = frames(entry->name28);
        last = longest >= length ? longest : length;
    }
    switch (self->step320->transCond) {
    case 1:
        return sum;
    case 2:
        return longest;
    case 3:
        return last;
    case 6:
        return int(self->step320->timer) * 30;
    default: {
        int largest = sum >= longest ? sum : longest;
        return largest < last ? last : largest;
    }
    }
}
