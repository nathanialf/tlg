/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_part0134af20.h"

/* derived names: the holder of three arrays the element's reference at
 * +0x18 points to, emptied by FUN_013544e0 (leaf_013544e0.cpp, where it is
 * typed) */
struct Object013544e0;
void FUN_013544e0(Object013544e0 *self); /* derived name */

/* derived name: the elements of the array at +0x108 emptied: each one's
 * array at +0x0 deleted and its first 16 bytes cleared, the holder its
 * reference at +0x18 points to emptied (FUN_013544e0); then every element
 * destroyed (its reference dropped) and the count cleared. Called first by
 * the destructor (leaf_013cd320.cpp). */
void Object013cd320::FUN_013cd5c0()
{
    const int count = array108.size();
    for (int i = 0; i < count; ++i) {
        Element013cd320 &element = array108[i];
        delete[] element.unknown0;
        element.unknown0 = 0;
        element.unknown8 = 0;
        element.unknownc = 0;
        FUN_013544e0(reinterpret_cast<Object013544e0 *>(element.ref18.get()));
    }
    array108.removeAll();
}
