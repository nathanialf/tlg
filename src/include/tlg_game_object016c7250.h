/* src/include/tlg_game_object016c7250.h: the class of the vtable at
 * 0x16c7250 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C7250_H
#define TLG_GAME_OBJECT016C7250_H

#include "tlg_types.h"

/* derived names: an entry of a palette: a colour's three bytes and its
 * index, 0xff ending the palette (16 bytes each) */
struct PaletteEntry01346910 { /* derived name */
    u8 red;
    u8 green;
    u8 blue;
    u8 index; /* +0x3 */
    u8 unknown4[0xc];
};

/* derived names: a field of bits in a word, its shift and its width */
struct BitField0057ca430 { /* derived name */
    int shift;
    int width;
};

struct Colour01346910 { /* derived name */
    float red;
    float green;
    float blue;
};

/* derived names: the class whose vtable is at 0x16c7250
 * (config/vtables.derived.base.txt, stored by FUN_0021c350): an attribute of
 * a collision ("collision_attribute_a_CondorParts" and its siblings, built in
 * a table of six by FUN_0021c350, the last one empty). Slot 0 (0x1346910)
 * gives a colour's value: the index of the first palette entry whose three
 * bytes are each within one of the colour's (each channel times 255,
 * truncated to a byte), 0xff without one, masked to the field's width
 * (+0x1c) and shifted up by its shift (+0x18): the field of the attribute in
 * the words of a component (tlg_game_fieldtable.h). The table of names at
 * +0x8 is not traced. */
class Object016c7250 /* derived name */
{
  public:
    Object016c7250() : names8(0), name10(0), field{0, 0}, palette20(0) {}

    Object016c7250(const char *const *names, const char *name, int shift, int width,
                   const PaletteEntry01346910 *palette)
        : names8(names), name10(name), field{shift, width}, palette20(palette)
    {
    }

    virtual u32 FUN_01346910(const Colour01346910 &colour) const;

  private:
    const char *const *names8; /* +0x8 */
    const char *name10;        /* +0x10 */

  public:
    BitField0057ca430 field; /* +0x18 */

  private:
    const PaletteEntry01346910 *palette20; /* +0x20 */
};

#endif
