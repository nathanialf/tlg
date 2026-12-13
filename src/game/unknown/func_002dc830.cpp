/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object016a8178.h"
#include "tlg_math.h"

/* derived names: FUN_002dc830 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15638ce[19];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57cbc40(D_15cb5dd, false);
Name D_57cbc44(D_15cb5e6, false);
Name D_57cbb1c(D_15638ce, false);

/* slot 9 (FUN_002dbe30): SimpleAi2Ext's reset first, then the names
 * emptied, the demo cleared, the demo position zero and the demo direction
 * this file's z axis (VECTOR_Z, read as two eight-byte halves and stored
 * lane by lane) */
void Object016a8178::reset()
{
    Object016a9990::reset();
    playingBaseAnimState = Name();
    lastPlayingBaseAnimState = Name();
    isDemoPlaying = 0;
    aiLclDemoPos = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    aiLclDemoDir =
        Float4A(lane(VECTOR_Z.v, 0), lane(VECTOR_Z.v, 1), lane(VECTOR_Z.v, 2), lane(VECTOR_Z.v, 3));
    interestEntityName = Name();
    gazeEntityName = Name();
}

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x57cbac0]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_57cbac0;

// NONMATCHING: 97/98 single (3 compiles; the same under D113): the zero demo position at +0x120 is
// `vmovaps` here, `vmovups` in the base (0x2dbbda): the base's merged store is
// not 16-aligned though the class's Float4A is, and the rowed reset stores the
// same member with `vmovaps` (0x2dbef6). Lead: the alignment the base's four
// zero stores carry (which store heads the merge), not read further.
/* derived name: the creator of Object016a8178 (the creator shape: the first
 * argument is not used), in this file for the z axis it copies (its constant
 * at 0x57cbad0, config/header_statics.base.txt) */
Object016b9108 *FUN_002dba90(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016a8178));
    D_59458a4.lock();
    D_59458a8 = D_57cbac0;
    return new (memory) Object016a8178(name);
}
