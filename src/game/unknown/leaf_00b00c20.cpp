/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_registry00cb8240.h"

/* derived names: appends to `found` every object of the table the pointer
 * at 0x5831278 holds (listed by FUN_00cb8240, the list's own count read
 * after it) whose record at +0x28 lists
 * `id` among the 32-bit values of its array at +0x28. */
struct Record00b00c20 { /* derived name */
    u8 unknown0[0x28];
    Array05943280<unsigned> ids; /* +0x28 */
};

class Object00b00c20 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x4];
    Record00b00c20 *record; /* +0x28 */
};

extern Registry00cb8240 *D_5831278; /* derived name: the table */

// NONMATCHING: in a mini with leaf_00ebf3f0, leaf_0139e0d0 and leaf_00cb8240 (the link's inlining and nocapture) 121/132 at the base's 467 bytes: only the register of `found` across the loop (the base reloads it into rsi, this build into rdi, so the growth reads +0x10 before the block)
void FUN_00b00c20(unsigned id, Array05943280<Object00b00c20 *> *found) /* derived name */
{
    Array01343a80<Object016b9108 *> objects;
    FUN_00cb8240(D_5831278, &objects);
    for (unsigned i = 0; i < objects.size(); ++i) {
        Object00b00c20 *object = static_cast<Object00b00c20 *>(objects.at(i));
        if (object->record && object->record->ids.contains(id))
            found->push(object);
    }
}
