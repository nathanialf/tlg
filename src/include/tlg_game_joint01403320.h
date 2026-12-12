/* src/include/tlg_game_joint01403320.h: the joint FUN_01403320 and its
 * copies turn toward a point, and the two functions they call. Every name
 * here is derived. */
#ifndef TLG_GAME_JOINT01403320_H
#define TLG_GAME_JOINT01403320_H

#include "tlg_math.h"
#include "tlg_game_vector.h"

/* derived names: a joint of 32 bytes, its position and its rotation (a
 * quaternion, 16-byte aligned: FUN_013cf1d0 stores it with `vmovaps`) */
struct Joint01403320 { /* derived name */

    /* at rest: the position zero, the rotation the including unit's
     * VECTOR_W, each one aligned vector store, VECTOR_W read after the zero
     * is stored (the records of FUN_0140d5c0: 0x140d64b, 0x140d650) */
    Joint01403320()
    {
        _mm_store_ps(&position.x, _mm_setzero_ps());
        _mm_store_ps(&rotation.x, VECTOR_W.v);
    }

    Float4 position;  /* +0x0 */
    Float4A rotation; /* +0x10 */
};

void FUN_01401f60(Float4 &out, const void *object, const Float4 &value); /* derived name */
Float4A *FUN_013cf1d0(Float4A *self, const Float4 &turn); /* derived name: the product, in place */

#endif
