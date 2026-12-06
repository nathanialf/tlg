/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_math.h"

/* derived names: an entry of the array FUN_00fc7130 fills, 32 bytes: three
 * words and a vector at +0x10 */
struct Entry00fc7130 { /* derived name */
    int unknown0;      /* +0x0 */
    int unknown4;      /* +0x4 */
    int unknown8;      /* +0x8 */
    Float4A unknown10; /* +0x10 */
};

/* derived name: the array made five entries, each with its words zero and
 * its vector (0, 0, 0, 1); the block is reallocated to exactly five when the
 * capacity differs. Its callers are FUN_00fbecb0's two calls. */
void FUN_00fc7130(Array05943280<Entry00fc7130> *entries) /* derived name */
{
    entries->resize(5);
    for (unsigned i = 0; i < entries->size(); ++i) {
        Entry00fc7130 &entry = (*entries)[i];
        entry.unknown0 = 0;
        entry.unknown4 = 0;
        entry.unknown8 = 0;
        entry.unknown10 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    }
}
