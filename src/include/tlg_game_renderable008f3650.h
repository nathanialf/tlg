/* src/include/tlg_game_renderable008f3650.h: the renderable component (the
 * class the pointer at 0x5948180 holds) and the water target it may belong
 * to (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RENDERABLE008F3650_H
#define TLG_GAME_RENDERABLE008F3650_H

#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object00b89eb0.h"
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

struct Target00e64950; /* derived name (leaf_00e64950.cpp) */

/* derived names: the counted object a renderable holds at +0xa0, told
 * through its slot 5 of the target FUN_00e64950 puts it in */
class Listener00e64950 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual void slot3();                        /* derived name */
    virtual void slot4();                        /* derived name */
    virtual void attach(Target00e64950 *target); /* derived name */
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

/* derived names: the renderable, the class of the type D_5948180 points
 * to: FUN_00d1ffc0 registers it (FUN_00cbb0e0 at 0xd232e5: the name
 * "RenderExt", the parent "EntityExt", the size 0x100) with the field
 * records "renderableFlags" at +0x38, "decalId" +0x40, "category" +0x44,
 * "layer" +0x48, "baseVertexIndex" +0x50, "baseElemIndex" +0x54, "numVerts"
 * +0x58, "numElems" +0x5c, "shapeIndex" +0x60, "shadowBiasCanceller" +0x64,
 * "RenderBatch" +0x68 and more from +0x80. Its parts at +0x68
 * (FUN_008113a0) and the water target it belongs to held at +0x98 by an
 * atomic reference (the exchange at 0x8f3810) */
class Renderable008f3650 : public Object01343880 /* derived name */
{
  public:
    /* a flag of renderableFlags set or cleared: the value is read before the
     * word (the word's part is the first operand of the `or`, 0xcf5b83) */
    void setRenderableFlag(unsigned flag, int enabled) /* derived name */
    {
        renderableFlags = (renderableFlags & ~flag) | (enabled ? flag : 0);
    }

    /* the geometry at +0x88 when it is set, else the one at +0x80: the member's
     * address is chosen (0xcfd00a to 0xcfd02e) */
    const AtomicRef0045c470<Object00b8a230> &geometry() const /* derived name */
    {
        return geometry88.get() ? geometry88 : geometry80;
    }

    int unknown34; /* +0x34: at most 1 for the shapes FUN_00e7c590 makes */
    /* +0x38: "renderableFlags": FUN_00906400 passes over a renderable with
     * bit 0 or 8 set (`test cx, 0x101`, the compiler's narrowing); bit 17 is
     * cleared by FUN_00cf56b0 (`and byte [rdi+0x3a], 0xfd`) and set or
     * cleared by FUN_00cf5b00, which stores the whole word (0xcf5b87) */
    unsigned renderableFlags;
    u8 unknown3c[0x4];
    int unknown40; /* +0x40: "decalId"; set to 1 where it is 0 by FUN_00cf56b0 */
    u8 unknown44[0x1c];
    int shapeIndex; /* +0x60: registered */
    u8 unknown64[0x4];
    Array05943280<AtomicRef0045c470<Part008113a0>> parts; /* +0x68 */
    AtomicRef0045c470<Object00b8a230> geometry80;         /* +0x80: registered "GeometryBuffer" */
    AtomicRef0045c470<Object00b8a230> geometry88;         /* +0x88: registered "GeometryBuffer" */
    u8 unknown90[0x8];
    AtomicRef0045c470<WaterTarget008f3650> waterTarget; /* +0x98 */
    AtomicRef0045c470<Listener00e64950> listener;       /* +0xa0: set by FUN_00e64950 */
};

/* derived name: the first renderable in the tree under a node, the node's
 * own first (leaf_00e64be0.cpp) */
Renderable008f3650 *FUN_00e64be0(Object016b85e0 *node);

static_assert(offsetof(Renderable008f3650, renderableFlags) == 0x38 &&
                  offsetof(Renderable008f3650, unknown40) == 0x40 &&
                  offsetof(Renderable008f3650, parts) == 0x68 &&
                  offsetof(Renderable008f3650, waterTarget) == 0x98 &&
                  offsetof(Renderable008f3650, listener) == 0xa0,
              "Renderable008f3650");

#endif
