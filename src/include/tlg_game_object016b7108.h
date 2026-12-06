/* src/include/tlg_game_object016b7108.h: the class whose vtable is at
 * 0x16b7108 (game region; docs/TARGETS.md). derived names throughout. */
#ifndef TLG_GAME_OBJECT016B7108_H
#define TLG_GAME_OBJECT016B7108_H

#include "tlg_types.h"
#include "tlg_game_object016b7670.h"
#include "tlg_game_shared.h"

/* derived names: the class whose vtable is at 0x16b7108
 * (config/vtables.derived.base.txt; built by FUN_008f4020 and others), over
 * Object016b7670, holding three shared objects (+0x20, +0x28, +0x30). Its
 * complete destructor (0xb893e0) clears the pointer at +0x38 and the int at
 * +0x40, drops the shared objects at +0x28, +0x30 and +0x20 in that order,
 * then runs the base's. The other fields are not traced. */
class Object016b7108 : public Object016b7670 /* derived name */
{
  public:
    /* the creators' inlined constructor (0xb8a27e to 0xb8a2ad: the base's
     * FUN_00bc3620, the vptr, 32 bytes of zeros at +0x20 and the int at
     * +0x40) */
    Object016b7108() : shared20(0), shared28(0), shared30(0), unknown38(0), unknown40(0) {}

    virtual ~Object016b7108();

  private:
    Shared00901550 *shared20; /* +0x20 */
    Shared00901550 *shared28; /* +0x28 */
    Shared00901550 *shared30; /* +0x30 */
    void *unknown38;          /* +0x38 */
    int unknown40;            /* +0x40 */
};

#endif
