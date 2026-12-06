/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_registry00cb8240.h"

/* derived names: the owners of pools whose elements FUN_009090d0 lists
 * (leaf_00908fb0.cpp) */
struct Owner00908fb0; /* derived name */

void FUN_009090d0(Owner00908fb0 *owner); /* derived name */

/* derived names: the object at +0x8c0 of the game's member (leaf_003e7260.cpp):
 * its pool owners at +0x28 */
struct Object003ebc90 { /* derived name */
    u8 unknown0[0x28];
    Array05943280<Owner00908fb0 *> owners; /* +0x28 */
};

/* derived names: an object of the type D_57d2430 points to, as far as it
 * is marked here: bit 0 of its flags at +0xa4 */
struct Marked003ebc90 : Object016b9108 { /* derived name */
    u8 unknown24[0x80];
    unsigned flagsa4; /* +0xa4 */
};

/* derived name: the type whose objects are marked, read also as its table
 * of objects (as leaf_00b00a70.cpp reads D_5831268) */
extern Type00503fb0 *D_57d2430;

/* derived name: every pool owner of the object lists its elements in use
 * (FUN_009090d0); then every object of the type D_57d2430 points to, last
 * made first, gets bit 0 of its flags at +0xa4 */
// NONMATCHING: mini (with func_00503fb0.cpp, leaf_0139e0d0.cpp and leaf_00ebf3f0.cpp) 315 bytes
// against 317, the owners' loop, the array's making and freeing equal: the base reads the list's
// block once before the marking loop (`mov rax, [rbp-0x40]` ahead of it), this build at each
// element (the parents' walk, a call at the unit stage, may write the escaped array); the
// layout of the loop's exit follows. The type is also read as the table FUN_00cb8240 walks
// (a cast between the two views of one object, as leaf_00b00a70.cpp names it).
void FUN_003ebc90(Object003ebc90 *object) /* derived name */
{
    const unsigned owners = object->owners.size();
    for (unsigned i = 0; i < owners; ++i) {
        if (Owner00908fb0 *owner = object->owners.at(i))
            FUN_009090d0(owner);
    }
    Array01343a80<Object016b9108 *> objects;
    const int count = FUN_00cb8240(reinterpret_cast<Registry00cb8240 *>(D_57d2430), &objects);
    for (int i = count - 1; i >= 0; --i) {
        Object016b9108 *found = objects.at(i);
        if (found && found->isKindOf(D_57d2430))
            static_cast<Marked003ebc90 *>(found)->flagsa4 |= 1;
    }
}
