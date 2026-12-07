/* src/include/tlg_game_object016af280.h: the class whose vtable is at 0x16af280
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AF280_H
#define TLG_GAME_OBJECT016AF280_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_object01343880.h"

/* derived names: the class whose vtable is at 0x16af280
 * (config/vtables.derived.base.txt, stored by its creator FUN_00879700, where
 * its constructor is inlined, and by its complete destructor FUN_0087aeb0,
 * leaf_0087aeb0.cpp), derived from Object01343880. 0x60 bytes (`mov edi,
 * 0x60` before operator new in the creator). Its fields are traced only where
 * the creator sets them and FUN_0087a660 reads them. */
class Object016af280 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator: Object01343880's, the vptr, (0, 0, 0, 1) at
     * +0x40 (one 16-byte constant), zero at +0x50 */
    Object016af280(const Name &name)
        : Object01343880(name), offset40(0.0f, 0.0f, 0.0f, 1.0f), align50(0)
    {
    }

    virtual ~Object016af280();

    u8 unknown34[0xc];
    /* +0x40: (0, 0, 0, 1) from the constructor; the offset FUN_0087a660 adds
     * to a menu entry's position (x, y and z read) */
    Float4 offset40;
    /* +0x50: 0 from the constructor; how FUN_0087a660 aligns the entry's
     * text: 2 and 1 move it by half its width one way or the other */
    int align50;
    u8 unknown54[0xc];
};

#endif
