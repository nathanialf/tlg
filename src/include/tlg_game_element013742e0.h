/* src/include/tlg_game_element013742e0.h: the 16-byte element of the
 * arrays whose destructor is FUN_013742e0 (leaf_013742e0.cpp) (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ELEMENT013742E0_H
#define TLG_GAME_ELEMENT013742E0_H

#include "tlg_game_node.h"

/* derived names: what the object at +0x38 of a target points to: an int at
 * +0x30 (FUN_0133f400 keeps a target only while it is set: 0x133f4bf to
 * 0x133f4cc); the rest is not traced */
struct Modifier013742e0 { /* derived name */
    u8 unknown0[0x30];
    int unknown30; /* +0x30 */
};

/* derived names: a counted reference at +0x0 and 8 bytes that need no
 * destruction. The referenced object is of the type at 0x581fa40, which
 * the registration names CustomWaterTarget (0x100 bytes, parent
 * ModifierTarget, 0x40 bytes): FUN_00900dc0 collects the objects of that
 * type (`mov rdi, [0x581fa40]` before FUN_00cb8240 at 0x900e17). The
 * element's other members are not traced. */
class Value013742e0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x38 - 0x24];
    Modifier013742e0 *unknown38; /* +0x38 */
};

struct Element013742e0 {                 /* derived name */
    Ref00503fb0<Value013742e0> unknown0; /* +0x0 */
    u8 unknown8[8];
};

#endif
