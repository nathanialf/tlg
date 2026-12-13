/* src/include/tlg_game_object016d1e58.h: the class whose vtable is at 0x16d1e58 (game region;
 * docs/TARGETS.md). data is the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016D1E58_H
#define TLG_GAME_OBJECT016D1E58_H

#include "tlg_game_filedata00d44b30.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16d1e58
 * (config/vtables.derived.base.txt, stored by FUN_00cee2f0), derived from
 * Object016b9108. Registered "PhysicsRawData" (0x68 bytes, regs
 * FUN_00cee470 0xcee856): its file's data at +0x28; the two fields after it
 * are zero when constructed and not traced further. */
class Object016d1e58 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00cee2f0: the vptr, the data emptied, then
     * +0x58 (stored with the data's buffer, 0xcee42f) and +0x60 */
    Object016d1e58(const Name &name) : Object016b9108(name), unknown58(0), unknown60(0) {}

    virtual ~Object016d1e58();

  private:
    u8 unknown24[0x4];     /* not traced */
    FileData00d44b30 data; /* +0x28: registered */
    u64 unknown58;         /* +0x58 */
    u32 unknown60;         /* +0x60 */
};

extern Type00503fb0 *D_59468d0;

#endif
