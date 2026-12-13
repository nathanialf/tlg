/* src/include/tlg_game_object016b6208.h: the class whose vtable is at 0x16b6208
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B6208_H
#define TLG_GAME_OBJECT016B6208_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_math.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_base016cbbf8.h"

class Object016b6208;

/* derived name: adds an RBRelocateExt to the holder of every relocater
 * (0xb4823d); not traced */
void FUN_00a07c50(Object016b1bc8 *relocaters, Object016b6208 *ext);

/* derived names: the class whose vtable is at 0x16b6208
 * (config/vtables.derived.base.txt, stored by its creator FUN_00b480b0 and
 * its destructor FUN_00b48890), registered as "RBRelocateExt" (regs.txt:
 * type record 0x5833b28, 0x90 bytes, parent "EntityExt": Object01343880,
 * whose slots 5 to 8 its vtable holds: 0x58a0, FUN_01343880, 0x1af750
 * twice). Its destructor is its key function (defined out of line,
 * leaf_00b48890.cpp): the deleting one FUN_00b48a60 calls it. The
 * constructor is inlined in the creator after the root's (0xcb6310): +0x28
 * and +0x30 cleared, the link at +0x38 (Base016d2068, the second base: one
 * 16-byte store of zero BEFORE the vptr, 0xb481d8), the vptr, the array,
 * the two four-floats (0, 0, 0, 1) from one constant and +0x80 cleared,
 * then the object handed to the game's relocaters (0xb481c8..0xb4823d). */
class Object016b6208 : public Object01343880, public Base016d2068 /* derived name */
{
  public:
    Object016b6208(const Name &name)
        : Object01343880(name), unknown60(0.0f, 0.0f, 0.0f, 1.0f),
          unknown70(0.0f, 0.0f, 0.0f, 1.0f), unknown80(0)
    {
        FUN_00a07c50(D_57c9390->relocaters(), this);
    }

    virtual ~Object016b6208();

  private:
    /* +0x48: "RigidBodyExt", an array of references with its lock (the
     * word at +0x5c), emptied to no capacity by the destructor, then torn
     * down (`call 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> array48;
    Float4A unknown60; /* +0x60: not traced */
    Float4A unknown70; /* +0x70: not traced */
    int unknown80;     /* +0x80: not traced */
    u8 unknown84[0xc]; /* not traced */
};

#endif
