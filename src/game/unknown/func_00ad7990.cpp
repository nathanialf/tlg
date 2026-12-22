/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b3a88.h"
#include "tlg_simd.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00ad7990 is this file's static initializer. Among its
 * objects are the empty name D_582d0ec (read at 0xad6c20 and on) and a list
 * of six values with names ended by -1 and a copy of the empty name, which
 * the array destructor the compiler writes for it (0xad8040) destroys. What
 * reads the list is not traced. A second list of three 64-byte entries
 * (read at 0xad72f6) is destroyed the same way by 0xad81f0. */

extern const char D_15a8ded[11];
extern const char D_15a8df8[17];
extern const char D_15a8e09[16];
extern const char D_15a8e19[11];
extern const char D_15a8e24[16];
extern const char D_15a8e34[6];

/* a value with a name */
struct Valued00ad7990 { /* derived name */
    int value;          /* +0x0 */
    Name name;          /* +0x4 */
};

// NONMATCHING: 244 of 249, 1316 bytes as the base (round 2162E, 4 compiles): two pairs in the other order at
// the ends of the lists: `mov dword [0x582d120], -1; lea r15, [0x17ac870]` in the base (0xad7d61), the name
// table's address first here (as func_004b3c80.cpp), and the second copy's `shl rax, 5` (0xad7e65).

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_582d330(D_15cb5dd, false);
Name D_582d334(D_15cb5e6, false);
static Name D_582d0ec; /* derived name */

extern const char D_15a8d94[21];
extern const char D_15a8da9[34];
extern const char D_15a8dcb[34];

Name D_582d1f0(D_15cb5dd, false);
Name D_582d128(D_15a8d94, false);
Name D_582d1f4(D_15a8da9, false);
Name D_582d1f8(D_15a8dcb, false);

/* destroyed by FUN_00ad8040. Read whole by FUN_00ad6d20 of this file (0xad6db7), not
 * written */
static Valued00ad7990 D_582d0f0[] = {{0, Name(D_15a8ded, false)}, {2, Name(D_15a8df8, false)},
                                     {3, Name(D_15a8e09, false)}, {4, Name(D_15a8e19, false)},
                                     {6, Name(D_15a8e24, false)}, {7, Name(D_15a8e34, false)},
                                     {-1, Name(D_582d0ec)}};

extern const char D_15a8e3a[22];
extern const char D_15a8e50[22];

/* an entry of the second list: a value, a name, a kind, a direction and five
 * more values (the last an angle in degrees, 180 or 45); 64 bytes, the
 * direction 16-byte aligned. The fields' meaning is not traced. */
struct Entry00ad81f0 { /* derived name */
    int value;         /* +0x0 */
    Name name;         /* +0x4 */
    int kind;          /* +0x8 */
    Float4A direction; /* +0x10 */
    float values[5];   /* +0x20 */
};

/* destroyed by FUN_00ad81f0, ended by -1 and a copy of the empty name like
 * the first (read by FUN_00ad6d20 at 0xad72f6) */
static Entry00ad81f0 D_582d130[] = {
    {1,
     Name(D_15a8e3a, false),
     3,
     Float4A(0.0f, -1.0f, 0.0f, 1.0f),
     {1.0f, 2.5f, 1.0f, 1.0f, 180.0f}},
    {5,
     Name(D_15a8e50, false),
     2,
     Float4A(0.0f, 0.5f, -0.5f, 1.0f),
     {2.5f, 2.5f, 5.0f, 1.0f, 45.0f}},
    {-1, Name(D_582d0ec), 3, Float4A(0.0f, 0.0f, 0.0f, 1.0f), {0.0f, 0.0f, 0.0f, 1.0f, 180.0f}},
};

extern Name D_583561c;                /* derived name: the object's own link */
extern const Type00503fb0 *D_581cb60; /* derived name: the entries' flagged type */
extern const Type00503fb0 *D_5945fa0; /* derived name */

/* FUN_00ad6b20 (the destructor's first call): when the object holds links,
 * its own name's link under D_583561c taken out, then for each entry of
 * +0x238 that is there the link under the empty name of the entry's own
 * name (an entry of D_581cb60's type) or of its component of D_5945fa0's
 * type, then the reference to the links emptied */
void Object016b3a88::FUN_00ad6b20()
{
    if (!unknown288.get())
        return;
    FUN_00c63970(D_5938c40->links, D_583561c, name, unknown288);
    const int count = unknown238.size();
    for (int i = 0; i < count; ++i) {
        Object016b85e0 *entry = entryAt(i);
        if (!entry)
            continue;
        if (entry->isKindOf(D_581cb60)) {
            FUN_00c63970(D_5938c40->links, D_582d0ec, entry->name, unknown288);
        } else if (Object016b9108 *found = entry->component(D_5945fa0)) {
            FUN_00c63970(D_5938c40->links, D_582d0ec, found->name, unknown288);
        }
    }
    unknown288.clear();
}
