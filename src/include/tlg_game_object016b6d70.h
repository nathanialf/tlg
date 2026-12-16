/* src/include/tlg_game_object016b6d70.h: the class whose vtable is at
 * 0x16b6d70 (game region; docs/TARGETS.md), moved out of
 * leaf_00b7dd00.cpp. Every name here is derived but the field names the
 * type registers. */
#ifndef TLG_GAME_OBJECT016B6D70_H
#define TLG_GAME_OBJECT016B6D70_H

#include "tlg_game_node.h"
#include "tlg_game_object0139d760.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16b6d70
 * (config/vtables.derived.base.txt, stored by FUN_00b7d020 FUN_00b7dd00
 * FUN_00b7ddb0), derived from Object016bab08 (tlg_game_object0139d760.h):
 * the type FUN_00b7d280 registers as "PhysicsWindProbe" (0x5835c28, 0x120
 * bytes, parent WindRecvExt; regs.txt), its registered fields at their
 * offsets. Slots 7 and 8 are its own (FUN_00b7de60, FUN_00b7de80, written
 * over views). */
class Object016b6d70 : public Object016bab08 /* derived name */
{
  public:
    /* inlined in the creator FUN_00b7d020 (0xb7d1e9 to 0xb7d243): the
     * base's constructor, the vptr, the scale 1, the cut-off -1, the result
     * and the offset zero, the reference null, then bit 0x800 of the flags
     * set (`or byte [rbx+0x35], 8`) */
    Object016b6d70(const Name &name)
        : Object016bab08(name), scale(1.0f), cutOff(-1.0f), result(0.0f),
          offset(0.0f, 0.0f, 0.0f, 0.0f)
    {
        flags |= 0x800;
    }

    /* leaf_00b7dd00.cpp, the key function: that file emits the vtable */
    virtual ~Object016b6d70();

    /* slot 7: FUN_00b7de60 (leaf_00b7de60.cpp) */
    virtual void FUN_001af750();

    /* slot 8: FUN_00b7de80 (leaf_00b7de80.cpp) */
    virtual void slot8(); /* derived name */

  private:
    float scale;       /* +0xf0: "Scale" */
    float cutOff;      /* +0xf4: "CutOff" */
    float result;      /* +0xf8: "Result" */
    u8 unknownFC[0x4]; /* +0xfc: not stored by the constructor */
    Float4 offset;     /* +0x100: "Offset" */
    /* +0x110: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held110;
    u8 unknown118[0x8]; /* +0x118: not stored by the constructor (the type's 0x120 bytes) */
};

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x5835c28]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type00503fb0 *D_5835c28;

#endif
