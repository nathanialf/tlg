/* src/include/tlg_game_jsshaderresourceview.h: the render's shader resource
 * view, named by its source file (render/ps4/JsShaderResourceView.cpp,
 * config/homes.base.txt). Its creator FUN_013217d0 (`new` 0x88) stores the
 * vtables of JsUnknown, Object0130acb0 (0x16c39a0) and then 0x16d8060 (its own,
 * the row _ZTV20JsShaderResourceView, config/vtables.derived.base.txt, stored
 * by that creator alone), sets the count at +0x8 to 1 and hands the view back
 * through its third argument. The render units' device makers
 * (tlg_game_jsdesc.h) hand back the same class. Of the members over
 * Object0130acb0 only the resource at +0x30 is traced. */
#ifndef TLG_GAME_JSSHADERRESOURCEVIEW_H
#define TLG_GAME_JSSHADERRESOURCEVIEW_H

#include "tlg_game_object0130acb0.h"

class Object016c3be0;

class JsShaderResourceView : public Object0130acb0
{
  public:
    virtual ~JsShaderResourceView();

    /* derived name; +0x30: the resource viewed (its state at +0x124 read
     * by FUN_01496c10, PrepareDispatch's call for each bound view) */
    Object016c3be0 *resource;
    /* derived names, as FUN_0131cdb0 binds the view: a word kept by the
     * context for each bound slot (+0x38), the view's kind (+0x44: 1 and
     * 0xb are bound as a buffer, the others as a texture) and the
     * library's descriptors, a texture's eight words at +0x58 and a
     * buffer's four at +0x78 */
    u64 unknown38;
    u8 unknown40[0x44 - 0x40];
    u32 kind;
    u8 unknown48[0x58 - 0x48];
    u32 texture[8];
    u32 buffer[4];
};

#endif
