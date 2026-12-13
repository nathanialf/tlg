/* src/include/tlg_game_object016a85e0.h: the class whose vtable is at
 * 0x16a85e0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A85E0_H
#define TLG_GAME_OBJECT016A85E0_H

#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16a85e0
 * (config/vtables.derived.base.txt, stored by FUN_00325330 FUN_003255b0),
 * derived from Object016b9108: its slots 2 to 4 are the base's. 0x80 bytes
 * (the factory FUN_00325330 allocates 0x80). Its own fields from +0x24 are
 * traced where its destructor FUN_003255b0 tears them down (the Names at
 * +0x58, +0x28, +0x24) and where reset() (FUN_003254b0, called by the factory
 * and by FUN_00301810) empties them: the names made empty, the 32 bytes at
 * +0x30 and +0x60 and the 8 at +0x50 cleared; the rest are not traced. */
class Object016a85e0 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00325330 (registered "CondorAi2SpEdge", regs
     * FUN_002370b0 0x26b8e9: 0x80 bytes): the two Names zero, +0x30 to +0x5b
     * and +0x60 to +0x7f zero (three 32-byte stores, 0x32545e to 0x32546a),
     * then reset() out of line (0x325470) */
    Object016a85e0(const Name &name) : Object016b9108(name), unknown30(), unknown50(0), unknown60()
    {
        reset();
    }

    virtual ~Object016a85e0();

    void reset();

  private:
    Name name24; /* +0x24: released by the destructor (`mov eax, [rbx+0x24]; shl 5`) */
    Name name28; /* +0x28: released by the destructor (`mov eax, [rbx+0x28]; shl 5`) */
    u32 unknown2c;
    u8 unknown30[0x20]; /* +0x30 */
    u64 unknown50;      /* +0x50 */
    Name name58;        /* +0x58: released by the destructor (`mov eax, [rbx+0x58]; shl 5`) */
    u32 unknown5c;
    u8 unknown60[0x20]; /* +0x60 */
};

extern Type00503fb0 *D_57cd6b8;

#endif
