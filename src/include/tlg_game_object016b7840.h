/* src/include/tlg_game_object016b7840.h: the class whose vtable is at
 * 0x16b7840, a texture of the renderer (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B7840_H
#define TLG_GAME_OBJECT016B7840_H

#include "tlg_types.h"
#include "tlg_game_object016b7670.h"
#include "tlg_game_jsshaderresourceview.h"
#include "tlg_game_shared.h"

/* derived names: the class whose vtable is at 0x16b7840
 * (config/vtables.derived.base.txt; built by FUN_00b981a0 and others), over
 * Object016b7670, holding three shared objects (+0x40, +0x48, +0x50). Its
 * complete destructor (0xbd8540; the deleting one 0xbd8600) clears the int
 * at +0x28, drops the shared objects at +0x48, +0x50 and +0x40 in that
 * order, then runs the base's. Its constructor (inlined at 0xdfa5e8, 0x60
 * bytes from operator new) clears every field but +0x38. Its size at +0x2c
 * and +0x30 (leaf_00dfa570.cpp copies them as a width and a height); the
 * other fields are not traced. */
class Object016b7840 : public Object016b7670 /* derived name */
{
  public:
    Object016b7840()
        : unknown20(0), unknown28(0), width(0), height(0), unknown34(0), shared40(0), shared48(0),
          shared50(0), unknown58(0)
    {
    }

    virtual ~Object016b7840();

    u64 unknown20;
    int unknown28; /* +0x28 */
    u32 width;     /* +0x2c */
    u32 height;    /* +0x30 */
    u32 unknown34;
    u8 unknown38[0x8];
    JsUnknown *shared40;            /* +0x40 */
    JsShaderResourceView *shared48; /* +0x48: its view, what leaf_00dfa570.cpp hands back */
    JsUnknown *shared50;            /* +0x50 */
    u64 unknown58;
};

#endif
