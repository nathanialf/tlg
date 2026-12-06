/* src/include/tlg_game_jsshaderresourceview.h: the render's shader resource
 * view, named by its source file (render/ps4/JsShaderResourceView.cpp,
 * config/homes.base.txt). Its creator FUN_013217d0 (`new` 0x88) stores the
 * vtables of JsUnknown, Object0130acb0 (0x16c39a0) and then 0x16d8060 (its own,
 * the row _ZTV20JsShaderResourceView, config/vtables.derived.base.txt, stored
 * by that creator alone), sets the count at +0x8 to 1 and hands the view back
 * through its third argument. The render units' device makers
 * (tlg_game_jsdesc.h) hand back the same class. The members over
 * Object0130acb0 are not traced. */
#ifndef TLG_GAME_JSSHADERRESOURCEVIEW_H
#define TLG_GAME_JSSHADERRESOURCEVIEW_H

#include "tlg_game_object0130acb0.h"

class JsShaderResourceView : public Object0130acb0
{
  public:
    virtual ~JsShaderResourceView();
};

#endif
