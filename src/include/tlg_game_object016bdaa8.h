/* src/include/tlg_game_object016bdaa8.h: the class whose vtable is at
 * 0x16bdaa8, registered as UnderwaterPostEffect (game region;
 * docs/TARGETS.md). Every name here is derived but the registered members'. */
#ifndef TLG_GAME_OBJECT016BDAA8_H
#define TLG_GAME_OBJECT016BDAA8_H

#include "tlg_types.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_name.h"
#include "tlg_game_object016d0708.h"
#include "tlg_game_shared.h"
#include "tlg_simd.h"

/* derived names: the constants slot 11 sends before its draw (0x30 bytes):
 * the class's offset and scale, the camera's aspect, a one, and the class's
 * frequency, persistence and octave */
struct Constants00e5af60 { /* derived name */
    Vec4 offset;           /* +0x0 */
    float scale[2];        /* +0x10 */
    float aspect;          /* +0x18 */
    float one;             /* +0x1c */
    float frequency;       /* +0x20 */
    float persistence;     /* +0x24 */
    int octave;            /* +0x28 */
};

/* derived names: the class whose vtable is at 0x16bdaa8
 * (config/vtables.derived.base.txt, stored by its creator FUN_00e5acb0,
 * where its constructor is inlined, and its destructor FUN_00e5aea0). Its
 * type registers as "UnderwaterPostEffect" (FUN_00e10cd0 at 0xe3f4bf: 0x2c0
 * bytes, parent EffectRenderer, the type at 0x598cf20) with the fields named
 * below. The members are slot 11's (leaf_00e5aea0.cpp). */
class Object016bdaa8 : public Object016d0708 /* derived name */
{
  public:
    /* defined with its creator (leaf_00e5acb0.cpp), the one unit that
     * builds the class */
    inline Object016bdaa8(const Name &name);

    virtual ~Object016bdaa8();
    virtual void slot10(); /* derived name; 0x1af750, the empty body */
    virtual void slot11(); /* derived name; FUN_00e5af60 */

  private:
    JsConstants<Constants00e5af60> constants; /* +0x240: its buffer at +0x270 */
    Vec4 offset;                              /* +0x280: registered, kind 7 */
    Vec4 speed;                               /* +0x290: registered, kind 7 */
    float scale[2];                           /* +0x2a0: registered, kind 5 */
    float frequency;                          /* +0x2a8: registered, kind 4 */
    float persistence;                        /* +0x2ac: registered, kind 4 */
    int octave;                               /* +0x2b0: registered, kind 1 */
};

extern Type00503fb0 *D_598cf20; /* the type of Object016bdaa8 (UnderwaterPostEffect) */

#endif
