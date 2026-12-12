/* src/include/tlg_game_jssamplerstate.h: the render's sampler state (home
 * render/ps4/JsSamplerState.cpp, beside the other makers from 0x131f450 on;
 * tlg_game_jsrender.h). Its maker FUN_01320fe0 (`new` 0x78) runs
 * Object0130acb0's constructor with the kind 0xa, copies the description to
 * +0x30 and builds the library's sampler at +0x64 (0x1321116 to
 * 0x132118a). Of its members only those are traced. */
#ifndef TLG_GAME_JSSAMPLERSTATE_H
#define TLG_GAME_JSSAMPLERSTATE_H

#include "tlg_types.h"

#include "tlg_game_jsrender.h"
#include "tlg_game_object0130acb0.h"

class JsSamplerState : public Object0130acb0
{
  public:
    JsSamplerDesc desc; /* +0x30 (derived name) */
    /* +0x64: the library's sampler, four words, handed to the member's
     * setter when the sampler is bound (FUN_0131cdb0) (derived name) */
    u32 sampler[4];
};

#endif
