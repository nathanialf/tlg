/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_member057c9390_78.h"
#include "tlg_game_object013b3a80.h"

/* derived names: while the game's word at +0x1f4 is set, a slot of every object the sound lists
 * hold is run: the array at +0x208 from its last element under its lock (0xa4843e to 0xa48478),
 * then the shared list of five of the lists, each next object read before the call (0xa48490,
 * 0xa484c0, 0xa484f0, 0xa48520, 0xa48540). Slot 5 of the vtable at 0x16c6bf8 calls it
 * (FUN_01341170). */
void FUN_00a48350(Member057c9390_78 *member)
{
    if (!D_5938c40->unknown1f4)
        return;
    member->objects208.lock.lock();
    for (int i = member->objects208.size(); i > 0; --i) {
        Object016b6590 *object = member->objects208.at(i - 1).get();
        if (object->unknown30)
            object->slot10();
    }
    member->objects208.lock.unlock();
    for (Object016b2060 *object = static_cast<Object016b2060 *>(member->objects160.shared);
         object;) {
        Object016b2060 *next = static_cast<Object016b2060 *>(object->next);
        if (object->unknown24 & 1)
            object->slot11();
        object = next;
    }
    for (Object016b6590 *object = static_cast<Object016b6590 *>(member->objects198.shared);
         object;) {
        Object016b6590 *next = static_cast<Object016b6590 *>(object->next);
        if (object->unknown30)
            object->slot10();
        object = next;
    }
    for (SoundSourceLiner *object = static_cast<SoundSourceLiner *>(member->objectsb8.shared);
         object;) {
        SoundSourceLiner *next = static_cast<SoundSourceLiner *>(object->next);
        if (object->unknown24 & 1)
            object->slot11();
        object = next;
    }
    for (Object016b6a28 *object = static_cast<Object016b6a28 *>(member->objects128.shared);
         object;) {
        Object016b6a28 *next = static_cast<Object016b6a28 *>(object->next);
        object->slot6();
        object = next;
    }
    for (Object016b6ac8 *object = static_cast<Object016b6ac8 *>(member->objectsf0.shared);
         object;) {
        Object016b6ac8 *next = static_cast<Object016b6ac8 *>(object->next);
        if (object->unknown30)
            object->slot10();
        object = next;
    }
}
