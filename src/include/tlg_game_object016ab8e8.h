/* src/include/tlg_game_object016ab8e8.h: the class whose vtable is at 0x16ab8e8
 * (game region; docs/TARGETS.md), the registered "LimitRotModifier". The
 * names of its registered fields are the registration's; every other name
 * here is derived. */
#ifndef TLG_GAME_OBJECT016AB8E8_H
#define TLG_GAME_OBJECT016AB8E8_H

#include "tlg_game_object016b3c90.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"

/* derived names: the class whose vtable is at 0x16ab8e8
 * (config/vtables.derived.base.txt, stored by FUN_005a65d0 FUN_005a6ce0), derived from
 * Object016b3c90 (AnimationModifier, its registered parent): its slots 2 to 4 are the base's, slots 5 to 6 its own (declared; their bodies are not written here). Its own fields
 * from +0x2c are set by its constructor FUN_005a65d0.
 * The creator FUN_005a6470 allocates 0x80 bytes (`mov edi, 0x80` before operator new). */
class Object016ab8e8 : public Object016b3c90 /* derived name */
{
  public:
    Object016ab8e8(const Name &name); /* FUN_005a65d0, its row named after it (D15) */
    virtual ~Object016ab8e8();
    virtual void slot5(); /* derived name; FUN_001af750, not traced */
    virtual void slot6(); /* derived name; FUN_00c1b350, not traced */

  private:
    float defaultTransitTime; /* +0x2c: 0.2 from the constructor */
    /* +0x30: the destructor releases each Name
     * (`mov r12, [r14+0x30]; mov ecx, [r12+rbx*4]` ... `cmp ebx, eax; jb`), then the block */
    Array01343a80<Name> targetBoneNames;
    /* +0x48: a limit for each bone, 180 degrees from the constructor */
    Array01343a80<float> limitAngles;
    int conditionOp; /* +0x60: zero from the constructor */
    /* +0x68: registered "AnimationCondNode", torn down by the destructor
     * (`lea rdi, [rbx+0x68]; call 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> conditions;
};

static_assert(sizeof(Object016ab8e8) == 0x80, "Object016ab8e8: the registered 0x80 bytes");

#endif
