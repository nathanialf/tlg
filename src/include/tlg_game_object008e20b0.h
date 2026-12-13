/* src/include/tlg_game_object008e20b0.h: the class whose vtable is at
 * 0x16b0328 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered one. */
#ifndef TLG_GAME_OBJECT008E20B0_H
#define TLG_GAME_OBJECT008E20B0_H

#include "tlg_game_object016c81c0.h"

/* derived names: the class whose vtable is at 0x16b0328
 * (config/vtables.derived.base.txt names it after its complete destructor
 * 0x8e20b0, not written), registered as "MissionCommands_Break" (regs.txt:
 * 0x98 bytes, parent "Task", FUN_008c25c0 0x8c2b95): no member of its own;
 * its creator FUN_008e1f30 stores only the vptr after the base's
 * constructor 0xd68470, with the three constants it passes (`mov edx`,
 * `mov ecx`, `mov r8d` before the call) */
class Object008e20b0 : public Object016c81c0 /* derived name */
{
  public:
    Object008e20b0(const Name &name) : Object016c81c0(name, 0xff00ced1, 7, 3278) {}

    virtual ~Object008e20b0();
};

extern Type00503fb0 *D_581f4c8; /* derived name: the type of Object008e20b0 */

#endif
