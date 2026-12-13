/* src/include/tlg_game_object016af0b8.h: the class whose vtable is at 0x16af0b8 (game region;
 * docs/TARGETS.md). Registered "EntityFx"; mode is the registration's, the
 * others are derived. */
#ifndef TLG_GAME_OBJECT016AF0B8_H
#define TLG_GAME_OBJECT016AF0B8_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016cc130.h"

/* derived names: the class whose vtable is at 0x16af0b8
 * (config/vtables.derived.base.txt, stored by FUN_0086a010 and by its
 * base-object destructor FUN_013715b0), over Object016cc130. Registered
 * "EntityFx" (0x88 bytes, parent EffectProcedure, regs FUN_0085eb50
 * 0x860550): mode at +0x58 (registered), two ints, a Name at +0x64 and
 * three references from +0x68, released by the destructor last first, then
 * the Name. The destructor's body, FUN_013715b0 (D2), inlines
 * Object016cc130's (0x1371777 on): the OPEN question of
 * tlg_game_object016cc130.h's destructors; it is not written yet, and the
 * complete and deleting destructors call it by its address
 * (leaf_013715a0.cpp). */
class Object016af0b8 : public Object016cc130 /* derived name */
{
  public:
    /* inlined in the creator FUN_0086a010: the base built from the name,
     * the vptr, then +0x58 to +0x7f zero (one 32-byte store and an eight-byte
     * one, 0x86a1ad, 0x86a1b3) */
    Object016af0b8(const Name &name) : Object016cc130(name), mode(0), unknown5c(0), unknown60(0) {}

    virtual ~Object016af0b8();

    /* slot 5, FUN_0086a1f0, not traced */
    virtual int slot5(Argument016cc130 *argument); /* derived name */

  private:
    int mode;                                 /* +0x58: registered */
    int unknown5c;                            /* +0x5c */
    int unknown60;                            /* +0x60 */
    Name unknown64;                           /* +0x64 */
    Ref00503fb0<Object016b9108> unknown68[3]; /* +0x68 */
    u8 unknown80[0x8];                        /* +0x80: not traced */
};

#endif
