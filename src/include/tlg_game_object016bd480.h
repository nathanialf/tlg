/* src/include/tlg_game_object016bd480.h: the class whose vtable is at
 * 0x16bd480 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BD480_H
#define TLG_GAME_OBJECT016BD480_H

#include "tlg_types.h"
#include "tlg_game_object016b7670.h"
#include "tlg_game_shared.h"

/* derived names: a record of Object016bd480, 0xb0 bytes: 0xa0 bytes zeroed by
 * the creator, then the shared object it holds (+0xa0); the rest is not
 * traced */
struct Record016bd480 /* derived name */
{
    u8 unknown0[0xa0];
    SharedRef00901550<Shared00901550> shared; /* +0xa0 */
    u8 unknowna8[0x8];
};

/* derived names: the class whose vtable is at 0x16bd480
 * (config/vtables.derived.base.txt), over Object016b7670. 0x500 bytes (`mov
 * edi, 0x500` before operator new in FUN_00d418a0, where its constructor is
 * inlined after the base's FUN_00bc3620: the records zeroed, +0x440 and
 * +0x444 zero, +0x448 one, the buffers and their ints zero). The destructor
 * is the class's key function (leaf_00df9a60.cpp), so that unit emits the
 * vtable and the destructors. */
class Object016bd480 : public Object016b7670 /* derived name */
{
  public:
    virtual ~Object016bd480();

  private:
    u8 unknown8[0x18];
    /* +0x20: two rows of three records; the second row's shared objects
     * are dropped by the destructor's body only while +0x444 is set */
    Record016bd480 records20[2][3];
    int unknown440; /* +0x440: zero from the creator; not traced */
    int unknown444; /* +0x444: zero from the creator; not traced */
    int unknown448; /* +0x448: one from the creator; not traced */
    u8 unknown44c[0x94];
    u8 *buffer4e0;  /* +0x4e0: deleted (operator delete[]) by the destructor */
    int unknown4e8; /* +0x4e8: zero from the creator; not traced */
    u8 *buffer4f0;  /* +0x4f0: deleted (operator delete[]) by the destructor */
    int unknown4f8; /* +0x4f8: zero from the creator; not traced */
};

#endif
