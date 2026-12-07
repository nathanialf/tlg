/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b0408.h"

/* the destructor is the class's key function: this file emits the vtable
 * and the deleting destructor FUN_008e4580 */
Object016b0408::~Object016b0408()
{
    pool.shutdown();
}

/* the constructor (0x8e3e00, C1; called by the creator FUN_008e3ca0): the
 * base built from the name, the vptr, the pool empty, the arrays empty;
 * then the body: the words from +0x30 cleared, each array made four
 * elements long and every word of the four cleared, the first three arrays
 * element by element (the two element arrays word by word in turn, then
 * the third's), the fourth after them */
Object016b0408::Object016b0408(const Name &name) : Object016b9108(name)
{
    unknown30 = 0;
    unknown34 = 0;
    unknown38 = 0;
    unknown3c = 0;
    unknown40 = 0;
    unknown44 = 0;
    unknown48 = 0;
    unknown4c = 0;
    elements50.resize(4);
    elements68.resize(4);
    values80.resize(4);
    values98.resize(4);
    for (unsigned i = 0; i < 4; ++i) {
        elements50[i].unknown0 = 0;
        elements68[i].unknown0 = 0;
        elements50[i].unknown4 = 0;
        elements68[i].unknown4 = 0;
        elements50[i].unknown8 = 0;
        elements68[i].unknown8 = 0;
        values80[i] = 0;
    }
    for (unsigned i = 0; i < 4; ++i)
        values98[i] = 0;
}
