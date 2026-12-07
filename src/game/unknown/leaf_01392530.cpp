/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01392530.h"

/* the release of the two arrays of counted references is compiled once,
 * in its own unit (FUN_01392310, leaf_01392310.cpp) */
extern template void Array05943280<Ref00503fb0<Object016b9108>>::release();

/* derived name: slot 3 (FUN_00b1a520) */
void Object016b4d58::reset()
{
    list98.release();
    list68.release();
    unknown51 = false;
    unknown50 = false;
    unknown54 = 0;
    unknown58 = 0;
    unknown60 = 1.0f;
    if (unknown53) {
        Ref00503fb0<Object016b9108> *end = list80.end();
        for (Ref00503fb0<Object016b9108> *entry = list80.begin(); entry != end; ++entry) {
            Entry01392530 *current =
                static_cast<Entry01392530 *>(static_cast<Counted00c14bc0 *>(entry->get()));
            current->link->unknown0 = 0;
            current->unknown10 = current->link->unknown1c;
            current->unknown14 = current->link->unknown20;
        }
    }
}

/* derived name: the complete destructor (0x1392530): the object reset, then
 * the members destroyed, last first. The destructor is the class's key
 * function, so this file emits the vtable. */
Object016b4d58::~Object016b4d58()
{
    reset();
}
