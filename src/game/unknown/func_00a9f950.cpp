/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b2d48.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00a9f950 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_582a790(D_15cb5dd, false);
Name D_582a794(D_15cb5e6, false);
Name D_582a798(D_15ca420, false);

// NONMATCHING FUN_00a9adc0: 97/101 at 422 bytes (round 2122S, a mini with leaf_0139e0d0.cpp). Left: the base clears
// +0x98 to +0xc0 (0xa9af1c) before +0x70 to +0x94 (0xa9af2f), the build in address order. In tryMergingIntoMemset's
// one scan only a range of ONE store keeps its place before the new memsets, so +0x98 to +0xc0 is one memset
// already in the IR with no store of its own for the reference at +0x98.
/* derived name: the creator of Object016b2d48 (the creator shape: the first
 * argument is not used), in this file for the VECTOR_W it copies (this
 * unit's, at 0x582a310): its bytes allocated, the creation lock taken, the
 * type's record left, and the object constructed in place: the root's
 * constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00a9adc0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b2d48));
    D_59458a4.lock();
    D_59458a8 = D_582a300;
    return new (memory) Object016b2d48(name);
}
