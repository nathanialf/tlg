/* src/include/tlg_game_object016d2de0.h: the class whose vtable is at
 * 0x16d2de0 (game region; docs/TARGETS.md), moved out of
 * tlg_game_object016b9108_inline.h. */
#ifndef TLG_GAME_OBJECT016D2DE0_H
#define TLG_GAME_OBJECT016D2DE0_H

#include "tlg_game_object01343880.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16d2de0
 * (config/vtables.derived.base.txt, stored by FUN_00e63af0), derived from
 * Object01343880 (tlg_game_object01343880.h: slots 5 to 8 are that class's):
 * the type FUN_00e10cd0 registers as "ForceEmitter" (0x5a8cc40, 0x70 bytes,
 * parent EntityExt; regs.txt), its fields at their registered offsets and
 * kinds (7 a vector, 4 a float). */
class Object016d2de0 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator FUN_00e63af0: the force and the position
     * copies of the unit's VECTOR_W, lane by lane (two 8-byte loads, four
     * dword stores each), the range 5e8 and the fall-out range 1 (0xe63c2e
     * to 0xe63c58) */
    Object016d2de0(const Name &name)
        : Object01343880(name), force(VECTOR_W), position(VECTOR_W), range(500000000.0f),
          falloutRange(1.0f)
    {
    }

    virtual ~Object016d2de0() {}

    Float4A force;      /* +0x40: "force" */
    Float4A position;   /* +0x50: "position" */
    float range;        /* +0x60: "range" */
    float falloutRange; /* +0x64: "falloutRange" */
};

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x5a8cc40]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type00503fb0 *D_5a8cc40;

#endif
