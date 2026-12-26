/* src/include/tlg_game_object016b1b48.h: the class whose vtable is at 0x016b1b48 (game region;
 * docs/TARGETS.md). The registered names are facts; the others are derived. */
#ifndef TLG_GAME_OBJECT016B1B48_H
#define TLG_GAME_OBJECT016B1B48_H

#include "tlg_game_object01343880.h"

/* derived names: an attribute packed into one word; a shape's kind gives a
 * word with one field set (FUN_0136b4f0: 0x40 and 0xc0 action, 0x200 grip,
 * 0x800 stair, 0x1000 beam) */
union PackedAttribute016b1b48 { /* derived name */

    struct Fields {
        u32 material : 6;
        u32 action : 3;
        u32 grip : 1;
        u32 : 1;
        u32 stair : 1;
        u32 beam : 1;
        u32 : 3;
        u32 bgParts : 5;
    } fields;

    int word;

    /* derived: the material and the action, every other bit 0 */
    PackedAttribute016b1b48(int material, int action) : word(0)
    {
        fields.material = material;
        fields.action = action;
    }
};

/* derived names: the class whose vtable is at 0x16b1b48
 * (config/vtables.derived.base.txt, stored by FUN_00a064d0),
 * RBAttributeExt by its registration (0x5826b50: 0x50 bytes, parent
 * EntityExt, FUN_00a06650 0xa0705d), over Object01343880 (EntityExt): six
 * registered ints from +0x34. Slots 5, 7 and 8 are its own (FUN_00a07310,
 * FUN_00a07380, FUN_00a07390; not written here), slot 6 the base's. */
class Object016b1b48 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator FUN_00a064d0: the base's fields, the vptr,
     * then the six ints cleared (one xmm and one quadword store, 0xa06602,
     * 0xa06608) */
    Object016b1b48(const Name &name)
        : Object01343880(name), material(0), action(0), beam(0), bgParts(0), grip(0), stair(0)
    {
    }

    virtual ~Object016b1b48();
    int FUN_000058a0();  /* derived name: slot 5, FUN_00a07310; not traced */
    void FUN_001af750(); /* derived name: slot 7, FUN_00a07380; not traced */
    void slot8();        /* derived name: FUN_00a07390; not traced */

    /* the six packed into one word, set in their own order; in line at five
     * places (0x136b642, 0x232699, 0x743cfa, 0x855a05, 0x92c81c) */
    int packed() const /* derived name */
    {
        PackedAttribute016b1b48 packed(material, action);
        packed.fields.beam = beam;
        packed.fields.bgParts = bgParts;
        packed.fields.grip = grip;
        packed.fields.stair = stair;
        return packed.word;
    }

  private:
    int material; /* +0x34: registered (func_00a06650.cpp) */
    int action;   /* +0x38: registered */
    int beam;     /* +0x3c: registered */
    int bgParts;  /* +0x40: registered */
    int grip;     /* +0x44: registered */
    int stair;    /* +0x48: registered */
};

extern Type00503fb0 *D_5826b50;

#endif
