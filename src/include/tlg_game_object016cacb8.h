/* src/include/tlg_game_object016cacb8.h: the class whose vtable is at
 * 0x16cacb8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CACB8_H
#define TLG_GAME_OBJECT016CACB8_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16cacb8
 * (config/vtables.derived.base.txt, stored by FUN_00421900 FUN_01350410
 * FUN_01350530), derived from Object016b9108. 0x50 bytes (`mov edi,
 * 0x50` before operator new in the creator). Its own fields are traced
 * where its creator FUN_00421900 sets them and its destructor FUN_01350410
 * tears them down. Registered as "PlayerAi2EntityBridge" (regs.txt: 0x50
 * bytes, FUN_002370b0 0x2729bf, no fields). */
class Object016cacb8 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the vptr, `mov qword
     * [r15+0x28], 0`, then two copies of the creating unit's VECTOR_W
     * (0x57d3f20, config/header_statics.base.txt: func_00421aa0.cpp), lane
     * by lane, at +0x30 and +0x40 (read once as two 8-byte halves, stored as
     * eight dwords: 0x421a14 to 0x421a5e), as Object016d2de0's creator does
     * with its unit's (0xe63c13) */
    Object016cacb8(const Name &name)
        : Object016b9108(name), unknown30(VECTOR_W), unknown40(VECTOR_W)
    {
    }

    virtual ~Object016cacb8();

  private:
    /* +0x28: a counted reference, empty from the constructor, released by
     * the destructor */
    Ref00503fb0<Object016b9108> held28;
    Float4A unknown30; /* +0x30: the unit's VECTOR_W; not traced */
    Float4A unknown40; /* +0x40: the unit's VECTOR_W; not traced */
};

/* derived name: the complete destructor FUN_01350410: the body is empty; the
 * members are released, last first, then the base's destructor is inlined.
 * FUN_01350530, slot 1, is the deleting one and holds this one inlined.
 * Defined here, so the unit that creates the object (func_00421aa0.cpp)
 * emits the vtable and both destructors. */
inline Object016cacb8::~Object016cacb8() {}

#endif
