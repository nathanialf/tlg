/* src/include/tlg_game_object016b06b0.h: the class whose vtable is at
 * 0x16b06b0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B06B0_H
#define TLG_GAME_OBJECT016B06B0_H

#include <algorithm>

#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b0888.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"
#include "tlg_game_object016b8db8.h"
#include "tlg_game_array01343a80.h"

/* derived names: the lowest and highest heights kept at +0xb8: empty while
 * the top is short of the bottom by 1e-5 or more (0x14d7d84), as the
 * constructor leaves it (1, -1). The box's heights are integers in the
 * registers where they are stored into it (0x8ef9aa, 0x8f139f) and floats made
 * before the test (0x8ef994): read again behind a call of its own */
struct HeightRange { /* derived name */

    bool isEmpty() const
    {
        return top + 1e-5f < bottom;
    }

    float bottom; /* +0x0 */
    float top;    /* +0x4 */
};

/* derived names: the class whose vtable is at 0x16b06b0
 * (config/vtables.derived.base.txt, stored by FUN_008ef8a0 FUN_008efe80),
 * registered "CustomWaterTarget" (regs FUN_008f61f0 0x8f9914: 0x100 bytes,
 * parent ModifierTarget, Object016b8db8 here: its constructor 0xca3e70 is
 * the first call of FUN_008ef8a0, and slots 6, 7, 8 and 15 of 0x16b06b0 are
 * 0x16b8db8's). Slot 5 and slots 9 to 14 are its own (declared; their
 * bodies are not written here, slot 14 aside). */
class Object016b06b0 : public Object016b8db8 /* derived name */
{
  public:
    /* FUN_008ef8a0 (leaf_008ef8a0.cpp): the members' defaults, then the
     * render target's box widened (fitHeights) and the offsets and scales
     * set (FUN_008efa50, a tail call) */
    Object016b06b0(const Name &name);
    virtual ~Object016b06b0();
    virtual int slot5(Target016b8db8 *const *target);  /* derived name; FUN_008f1140, not traced */
    virtual void slot9();                              /* derived name; FUN_008f0900, not traced */
    virtual void slot10();                             /* derived name; FUN_008f09c0, not traced */
    virtual void slot11();                             /* derived name; FUN_008f09d0, not traced */
    virtual void slot12();                             /* derived name; FUN_008f2a30, not traced */
    virtual int slot13(Target016b8db8 *const *target); /* derived name; FUN_008f28f0, not traced */
    virtual void slot14();                             /* derived name; FUN_008f2900 */

    /* derived names: both objects shown under this one's name (leaf_008f2a40.cpp) */
    friend void FUN_008f2a40(void *owner, Object016b06b0 *object);
    /* derived names: another's objects' flags passed on (leaf_008f2bc0.cpp) */
    friend void FUN_008f2bc0(void *owner, const Object016b06b0 *from, Object016b06b0 *to);
    /* derived names: a ripple added to each of the two modifiers (leaf_008f05f0.cpp) */
    friend void FUN_008f05f0(Object016b06b0 *target, float amount, float x, float z, float size,
                             float scale);

    /* derived names: the offsets and scales set from the render target
     * passed and the two held objects (leaf_008efa50.cpp; FUN_008f1140 calls
     * it, 0x8f143e; the constructor's tail call) */
    void FUN_008efa50(const Target016b8db8 *target);

    /* derived name: the render target's box widened to the heights the
     * water can take: the range at +0xb8 taken from the box's heights when
     * it is empty (its top short of its bottom by 1e-5 or more: 0x14d7d84);
     * the box's top the larger of the range's top and the water's largest
     * height (maxSimHeight with half a unit over it, at least 1, over
     * maxBaseHeight), its bottom the smaller of the range's bottom and
     * maxBaseHeight less the depth; the box written back and the node
     * marked (bit 1 of its flags) only when one of them changed. In line in
     * the constructor (0x8ef93b to 0x8efa37) and in slot 5 (0x8f132c to
     * 0x8f142c) */
    void fitHeights(Target016b8db8 *target)
    {
        if (!target)
            return;
        Float4 low = target->bboxMin;
        Float4 high = target->bboxMax;
        const float boxBottom = low.y; /* derived name */
        const float boxTop = high.y;   /* derived name */
        if (heightRange.isEmpty()) {
            heightRange.bottom = low.y;
            heightRange.top = high.y;
        }
        const float waterTop = std::max(maxSimHeight + 0.5f, 1.0f) + maxBaseHeight;
        const float waterBottom = maxBaseHeight - depth;
        float bottom = heightRange.bottom;
        float top = heightRange.top;
        if (waterTop > top)
            top = waterTop;
        if (waterBottom < bottom)
            bottom = waterBottom;
        if (boxBottom != bottom || boxTop != top) {
            low.y = bottom;
            high.y = top;
            target->bboxMin = low;
            target->bboxMax = high;
            if (Object016b85e0 *node = target->node)
                node->flags |= 2;
        }
    }

    /* derived name: the first of the two held objects, null without one
     * (FUN_00900dc0 reads its flags: 0x900e9d) */
    const Object016b54b8 *first() const
    {
        return held40.get();
    }

  private:
    /* +0x40: a counted reference to the object FUN_008f2900 makes a job over
     * (tlg_game_object016b0888.h), released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b54b8> held40;
    /* +0x48: a counted reference to an object of the same kind, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b54b8> held48;
    /* +0x50 to +0x9c, as FUN_008efa50 writes them: the scale of the node
     * of the render target (ones without one); an offset and a scale for
     * each of the two held objects. derived names */
    Float4A scale50;  /* +0x50 */
    Float4A offset60; /* +0x60 */
    Float4A scale70;  /* +0x70 */
    Float4A offset80; /* +0x80 */
    Float4A scale90;  /* +0x90 */
    /* +0xa0 to +0xbc from one constant in the constructor (0x14e4e40:
     * 1, 1, 0, 0, 1, 1, 1, -1) */
    /* +0xa0: registered "areaSize" (kind 5); FUN_008efa50 sets it to the
     * first held object's extent */
    float areaSize[2];
    float areaOffset[2]; /* +0xa8: registered "areaOffset" (kind 5) */
    float applyForce[2]; /* +0xb0: registered "applyForce" (kind 5) */
    /* +0xb8: the lowest and highest heights the render target's box is
     * widened to, empty (1, -1) from the constructor: the box's own when
     * the range is empty (FUN_008ef8a0). derived name */
    HeightRange heightRange;
    float depth; /* +0xc0: registered "depth" (kind 4) */
    /* +0xc4: registered "maxSimHeight"; the grid's largest value
     * (FUN_008f2900's job) */
    float maxSimHeight;
    float maxBaseHeight; /* +0xc8: registered "maxBaseHeight" */
    /* +0xd0: registered "baseHeightsData", an array of floats (its field
     * record at 0x15399f0: kind 4, flags 0x10200); released by the
     * destructor (`mov rax, [rbx+0xd0]; ... cmp ecx, 0xa`) */
    Array01343a80<float> baseHeightsData;
    unsigned baseHeightsWidth;  /* +0xe8: registered "baseHeightsWidth" (kind 1) */
    unsigned baseHeightsHeight; /* +0xec: registered "baseHeightsHeight" (kind 1) */
    /* +0xf0: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> heldf0;
    /* +0xf8: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> heldf8;
};

/* derived name: a ripple of the given amount and size added to the water under x and z of the
 * target's own space (leaf_008f05f0.cpp) */
void FUN_008f05f0(Object016b06b0 *target, float amount, float x, float z, float size, float scale);

#endif
