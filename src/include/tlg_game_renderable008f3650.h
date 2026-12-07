/* src/include/tlg_game_renderable008f3650.h: the renderable component (the
 * class the pointer at 0x5948180 holds) and the water target it may belong
 * to (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RENDERABLE008F3650_H
#define TLG_GAME_RENDERABLE008F3650_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object0136f730.h"

extern Type00503fb0 *D_5948180; /* derived name: the renderable's class */

class Renderable008f3650; /* derived name */

/* derived names: the water target as its script functions see it: slot 5
 * takes the renderable it draws with, by a counted reference passed by
 * value (the caller makes and releases the copy: `lea rsi, [rbp-0x80];
 * call [rax+0x28]` at 0x8f377f) */
class WaterTarget008f3650 : public Object016b9108 /* derived name */
{
  public:
    virtual void setRenderable(Ref00503fb0<Renderable008f3650> renderable); /* derived name */
};

/* derived names: a part of a renderable: the node it shows at +0x28, or
 * the one at +0x38 in its place when that is set (FUN_008113a0 replaces the
 * one at +0x28) */
class Part008113a0 : public Object016b9108 /* derived name */
{
  public:
    /* the node the part shows */
    Node00811730 *shown() const /* derived name */
    {
        return (node38.get() ? node38 : node28).get();
    }

    u8 unknown24[0x4];
    AtomicRef0045c470<Node00811730> node28; /* +0x28 */
    u8 unknown30[0x8];
    AtomicRef0045c470<Node00811730> node38; /* +0x38 */
};

/* derived names: the renderable: its parts at +0x68 (FUN_008113a0) and the
 * water target it belongs to held at +0x98 by an atomic reference (the
 * exchange at 0x8f3810) */
class Renderable008f3650 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x44];
    Array05943280<AtomicRef0045c470<Part008113a0>> parts; /* +0x68 */
    u8 unknown80[0x18];
    AtomicRef0045c470<WaterTarget008f3650> waterTarget; /* +0x98 */
};

#endif
