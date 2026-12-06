/* src/include/tlg_game_object016b16e0.h: the class whose vtable is at 0x16b16e0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B16E0_H
#define TLG_GAME_OBJECT016B16E0_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: an element of the array at +0x9c0 of Object016b16e0, 0x30
 * bytes (`lea rdx, [rcx+rcx*2]; shl rdx, 4`): only its name at +0x0 is
 * released by the destructor */
struct Entry016b16e0_9c0 { /* derived name */
    Name name;
    u8 unknown4[0x2c];
};

/* derived names: an element of the array at +0x928 of Object016b16e0, 0x50
 * bytes (`lea rax, [rax+rax*4]; shl rax, 4`): only the block of its array
 * at +0x30 is released by the destructor */
struct Entry016b16e0_928 { /* derived name */
    u8 unknown0[0x30];
    Array05943280<u32> values; /* +0x30: elements not traced */
    u8 unknown48[0x8];
};

/* derived names: the class whose vtable is at 0x16b16e0
 * (config/vtables.derived.base.txt, stored by FUN_00973860 FUN_00977270), 0x9f0 bytes
 * (`mov edi, 0x9f0` before operator new in its creator FUN_0096f0d0),
 * derived from Object016b9108 (its constructor 0x973860 first calls 0xcb6310, that
 * class's constructor; the destructor ends in that class's body, its vptr
 * and the names at +0x10 and +0xc). Its constructor is not written. Its
 * fields are traced where the destructor FUN_00977270 (leaf_00977270.cpp)
 * tears them down; the rest are not traced. */
class Object016b16e0 : public Object016b9108 /* derived name */
{
  public:
    Object016b16e0(const Name &name); /* 0x973860, its row named after it (D15) */
    virtual ~Object016b16e0();

  private:
    u8 unknown24[0x44];
    Name name68; /* +0x68 */
    Name name6c; /* +0x6c */
    u8 unknown70[0x50];
    u8 *bufferc0; /* +0xc0: a block of bytes given back with delete[] */
    u8 unknownc8[0x118];
    Array05943280<Name> names1e0[6]; /* +0x1e0 */
    u8 unknown270[0x18];
    Name name288; /* +0x288 */
    u8 unknown28c[0x4];
    Array05943280<u32> values290; /* +0x290: elements not traced */
    Array05943280<u32> values2a8; /* +0x2a8: elements not traced */
    Array05943280<u32> values2c0; /* +0x2c0: elements not traced */
    Array05943280<u32> values2d8; /* +0x2d8: elements not traced */
    Array05943280<u32> values2f0; /* +0x2f0: elements not traced */
    Name name308;                 /* +0x308 */
    Name name30c;                 /* +0x30c */
    u8 unknown310[0x150];
    Ref00503fb0<Object016b9108> reference460; /* +0x460 */
    u8 unknown468[0x28];
    Array05943280<u32> values490; /* +0x490: elements not traced */
    Array05943280<u32> values4a8; /* +0x4a8: elements not traced */
    Array05943280<u32> values4c0; /* +0x4c0: elements not traced */
    Array05943280<u32> values4d8; /* +0x4d8: elements not traced */
    u8 unknown4f0[0x8];
    Array05943280<u32> values4f8; /* +0x4f8: elements not traced */
    u8 unknown510[0x378];
    Name name888; /* +0x888 */
    u8 unknown88c[0x4];
    Array05943280<u32> values890; /* +0x890: elements not traced */
    Array05943280<u32> values8a8; /* +0x8a8: elements not traced */
    Array05943280<u32> values8c0; /* +0x8c0: elements not traced */
    Array05943280<u32> values8d8; /* +0x8d8: elements not traced */
    u8 unknown8f0[0x38];
    Array05943280<Entry016b16e0_928> entries928; /* +0x928 */
    u8 unknown940[0x8];
    Array05943280<u32> values948; /* +0x948: elements not traced */
    Array05943280<u32> values960; /* +0x960: elements not traced */
    u8 unknown978[0x28];
    Name name9a0; /* +0x9a0 */
    u8 unknown9a4[0x1c];
    Array05943280<Entry016b16e0_9c0> entries9c0; /* +0x9c0 */
    Array05943280<Name> names9d8;                /* +0x9d8 */
};

#endif
