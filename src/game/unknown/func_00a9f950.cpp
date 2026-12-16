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

/* NONMATCHING FUN_00a9adc0: 91/101 single-file (422 bytes = base; round 1880F). pos is a value-initialised Float4Data (a memset of its own, left in place by MemCpyOpt as a one-store range): its 16-byte store now precedes the 32-byte zero at +0x28 as the base's (0xa9aef3). Left: the base stores the 0x98..0xc0 run (0xa9af1c, 0xa9af24) before the 0x70..0x94 run (0xa9af2f, 0xa9af34), the build both in address order, and the base loads VECTOR_W's second half early (0xa9aed4). In one scan (3.7.1 tryMergingIntoMemset) the memsets go in at the scan's end in address order, so the base's 0x98 run is either a memset already in the IR (one-store range, as pos: a value-initialised block holding the Ref at +0x98, whose constructor's own zero store would rejoin the range) or the end of an earlier scan (a memory read or call between the two runs in the IR). Lead: the IR of each form; the rowed destructor (leaf_00a9e9c0.cpp) fixes the Ref's type. */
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
