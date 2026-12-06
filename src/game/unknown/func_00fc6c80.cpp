/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object016c0180.h"

/* derived names: FUN_00fc6c80 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];
extern const char D_15c59f5[23];

Name D_5acf290(D_15cb5dd, false);
Name D_5acf294(D_15cb5e6, false);

Object016c0180::Object016c0180(const Name &name) : Object00c1b7f0(name), unknown194()
{
    unknown1c4 = false;
    unknown1c8 = -1;
    unknown1cc = -1;
    active1d0 = 0;
    unknown1d4 = 0;
    name1c0 = Name(D_15c59f5, false);
    registry = 0;
    unknown1f0 = 0;
    unknown1f8 = 0;
}

/* derived names: an entry of the array FUN_00fc7060 fills, 0x50 bytes: three
 * rotations from +0x10 and a vector at +0x40; its first 16 bytes are not
 * traced */
struct Entry00fc7060 { /* derived name */
    u8 unknown0[0x10];
    Float4A unknown10; /* +0x10 */
    Float4A unknown20; /* +0x20 */
    Float4A unknown30; /* +0x30 */
    Vec4 unknown40;    /* +0x40 */
};

/* derived name: the array made 21 entries, each with its three rotations
 * (0, 0, 0, 1) and its vector this file's VECTOR_W; the block is reallocated
 * to exactly 21 when the capacity differs. Its callers are FUN_00fbecb0's
 * two calls. */
void FUN_00fc7060(Array05943280<Entry00fc7060> *entries) /* derived name */
{
    entries->resize(21);
    for (unsigned i = 0; i < entries->size(); ++i) {
        Entry00fc7060 &entry = (*entries)[i];
        entry.unknown10 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        entry.unknown20 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        entry.unknown30 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        entry.unknown40 = VECTOR_W.v;
    }
}
