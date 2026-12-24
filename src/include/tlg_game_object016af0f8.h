/* src/include/tlg_game_object016af0f8.h: the class whose vtable is at
 * 0x16af0f8 (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_OBJECT016AF0F8_H
#define TLG_GAME_OBJECT016AF0F8_H

#include "tlg_game_object016cc130.h"

/* derived names: the class whose vtable is at 0x16af0f8
 * (config/vtables.derived.base.txt, stored by FUN_0086aae0 and
 * FUN_013718e0), over Object016cc130 (tlg_game_object016cc130.h), the type registered as
 * MaterialFx (0x3a0 bytes; parent EffectProcedure, FUN_0085eb50 at 0x8646ef): its
 * destructor runs the locked arrays' destructor FUN_0134f620 on 35 arrays
 * of counted references, +0x388 down to +0x58, the first element of the
 * array at +0x70 formed before the last is destroyed (`lea r14,
 * [rbx+0x70]` at 0x13718fb), then the base's as a tail call. The rest is
 * not traced. */
class Object016af0f8 : public Object016cc130 /* derived name */
{
  public:
    /* inlined in its creator FUN_0086aae0 (leaf_0086aae0.cpp): the root's
     * constructor a call, then the base's vptr and members, this class's
     * vptr (0x16af108 at 0x86ac72) and the 35 arrays from +0x58, each with
     * its own heap read (fs:[0] at 0x86ac7a and the 34 after) */
    Object016af0f8(const Name &name) : Object016cc130(name) {}

    virtual ~Object016af0f8();

  private:
    Array01343a80<Ref00503fb0<Object016b9108>> references58; /* +0x58 */

  public:
    /* registered one by one (FUN_0085eb50, 0x864363 to 0x8645b7) */
    Array01343a80<Ref00503fb0<Object016b9108>> references70[34]; /* +0x70 to +0x388 */
};

#endif
