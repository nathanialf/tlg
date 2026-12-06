/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b7938.h"
#include "tlg_game_object016b7a40.h"
#include "tlg_game_object05945a38.h"

/* derived name: the type of the object FUN_00be0220 searches
 * (leaf_003d8aa0.cpp) */
extern Type00503fb0 *D_57fbe40;

/* derived names: the three kinds of entry a record lists, each naming an
 * Object016b7a40 whose +0x94 is one more than its length in frames */
struct Entry00804640Sum /* derived name */
{
    u8 unknown0[0x24];
    Name name; /* +0x24 */
};

struct Entry00804640Longest /* derived name */
{
    u8 unknown0[0x28];
    int skip;  /* +0x28: set, the entry is not counted */
    Name name; /* +0x2c */
};

struct Entry00804640Last /* derived name */
{
    u8 unknown0[0x28];
    Name name; /* +0x28 */
    int skip;  /* +0x2c: set, the entry is not counted */
};

/* derived names: the record at +0x320 of the owner: a mode picking how its
 * length is made, a length in seconds, and three lists of entries */
struct Record00804640 /* derived name */
{
    u8 unknown0[0x3c];
    int mode;      /* +0x3c: 1 to 6 */
    float seconds; /* +0x40: mode 6 */
    u8 unknown44[0xc];
    Array05943280<Entry00804640Last *> last;       /* +0x50 */
    Array05943280<Entry00804640Longest *> longest; /* +0x68 */
    Array05943280<Entry00804640Sum *> sum;         /* +0x80 */
};

struct Owner00804640 /* derived name */
{
    u8 unknown0[0x320];
    Record00804640 *record; /* +0x320 */
};

/* derived name: the length in frames of what the name names in the
 * registry's unnamed object of the type D_57fbe40 points to, -1 when it is
 * not there */
static int frames(const Name &name) /* derived name */
{
    Object016b7938 *list = static_cast<Object016b7938 *>(D_5945a38->object(Name(), D_57fbe40));
    Object016b7a40 *found = FUN_00be0220(list, name, 0);
    return found ? found->unknown94 - 1 : -1;
}

/* derived name: the length in frames of the owner's record by its mode:
 * the sum of the first list, the longest of the second, the third's last
 * entry against that longest, the largest of the three, or the seconds at 30
 * frames each; -1 for an empty list */
int FUN_00804640(Owner00804640 *self)
{
    int sum = -1;
    if (self->record->sum.size()) {
        sum = 0;
        for (unsigned i = 0; i < self->record->sum.size(); i++)
            sum += frames(self->record->sum.at(i)->name);
    }
    int longest = -1;
    for (unsigned i = 0; i < self->record->longest.size(); i++) {
        Entry00804640Longest *entry = self->record->longest.at(i);
        if (entry->skip)
            continue;
        int length = frames(entry->name);
        if (longest < length)
            longest = length;
    }
    int last = -1;
    for (unsigned i = 0; i < self->record->last.size(); i++) {
        Entry00804640Last *entry = self->record->last.at(i);
        if (entry->skip)
            continue;
        int length = frames(entry->name);
        last = longest >= length ? longest : length;
    }
    switch (self->record->mode) {
    case 1:
        return sum;
    case 2:
        return longest;
    case 3:
        return last;
    case 6:
        return int(self->record->seconds) * 30;
    default: {
        int largest = sum >= longest ? sum : longest;
        return largest < last ? last : largest;
    }
    }
}
