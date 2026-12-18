/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00cd3940: 91/103 single (round 2034C: the class over ConstraintPivot, its registered parent, so the pivots' 32-byte store at +0x60 comes before the vptr's as the base, 0xcd3a79), 485 bytes for 485: the stores' merge groups. The base (0xcd3a85..0xcd3afc) stores +0xa0 (8), +0xa8 (4), +0xac (16), +0xbc (4), then +0xc0 (32, a 32-byte pool constant) and +0xe0 (16, aligned, its own constant reload), the limits at +0xf0 one 16-byte store before the three dwords at +0x100: so +0xc0..+0xef is a merge group of its own, cut off from +0xbc and from +0xf0. The build now stores motorAngle's +0xa0 alone and +0xa4 (8): the high pair, what stock merging gives three float stores; the base's low pair at +0xa0 is what it gives integer stores (a copy of a constant, cf. FLOAT4_X in tlg_math.h); then +0xac (16), +0xbc (32), +0xdc (16), +0xec (4) as one run. The same (0, 0, 0, 1) low-pair shape is srcPinRotation in FUN_00b7dea0 (+0x60). Round 1830D: the three axes assigned in the body from Float4Data constants give +0xa0..+0xbc as the base but three separate vector stores (no 32-byte merge); assigned in the body from Float4 temporaries, the build's run again. Lead: motorAngle copied from a constant identity rotation (integer stores), and DAGCombiner's store merge (llvm-3.7.1 DAGCombiner.cpp, getStoreMergeAndAliasCandidates) walks the chain back only over stores of the same memory type: the base has a store of another width between +0xbc and +0xc0 and after +0xef in chain order, e.g. the limits as two 8-byte pairs (registration kind 5) copied as i64 (merged to one 16-byte store) assigned between the motor angle / plane axis and the other axes. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016d1b90.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5945de0]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5945de0;

/* derived name: the creator of Object016d1b90, of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x110 bytes
 * are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place:
 * Object00ccfd00's constructor 0xccfbe0 a call with the kind 6, the
 * class's own inlined after it. */
Object016b9108 *FUN_00cd3940(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d1b90));
    D_59458a4.lock();
    D_59458a8 = D_5945de0;
    return new (memory) Object016d1b90(name);
}
