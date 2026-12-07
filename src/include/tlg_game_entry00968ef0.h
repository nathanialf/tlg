/* src/include/tlg_game_entry00968ef0.h: the 0x100-byte entries of the
 * array at +0x50 of Object016b1208 (leaf_00967d40.cpp) and the node at its
 * +0x28, moved out of leaf_00968ef0.cpp for FUN_0092d7e0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ENTRY00968EF0_H
#define TLG_GAME_ENTRY00968EF0_H

#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_object016b9108.h"
#include "tlg_types.h"

/* derived names: slots 27 and 28 of the vtable at 0x16b1208 (its pointers
 * at 0x16b12f0 and 0x16b12f8), Object016b1208's (leaf_00967d40.cpp), written
 * over the fields they read: each 0x100-byte entry of the array at +0x50
 * (its count at +0x58 read again after each entry) holds an array of
 * objects at +0x48, each with a polymorphic second base at +0x10 (its slot 1 told
 * by slot 27, its slot 2 by slot 28 with the argument), the count read once
 * per entry; slot 27 then tells the entry's object at +0x40 (its slot 11).
 * What the calls mean is not traced. */
class Part00968ef0 /* derived name */
{
  public:
    virtual void slot0();          /* derived name; not traced */
    virtual void slot1();          /* derived name; not traced */
    virtual void slot2(int value); /* derived name; not traced */
};

/* derived names: the object's first base, polymorphic, 0x10 bytes */
class Head00968ef0 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */

  private:
    u8 unknown8[0x8];
};

/* derived names: an object of an entry's array, its part the second base */
class Item00968ef0 : public Head00968ef0, public Part00968ef0 /* derived name */
{
};

class Target00968ef0 /* derived name */
{
  public:
    virtual void slot0();  /* derived name; not traced */
    virtual void slot1();  /* derived name; not traced */
    virtual void slot2();  /* derived name; not traced */
    virtual void slot3();  /* derived name; not traced */
    virtual void slot4();  /* derived name; not traced */
    virtual void slot5();  /* derived name; not traced */
    virtual void slot6();  /* derived name; not traced */
    virtual void slot7();  /* derived name; not traced */
    virtual void slot8();  /* derived name; not traced */
    virtual void slot9();  /* derived name; not traced */
    virtual void slot10(); /* derived name; not traced */
    virtual void slot11(); /* derived name; not traced */

    u8 unknown8[0x30];
    u32 flags38; /* +0x38: bit 0 set by FUN_0092d7e0 (`or dword [rax+0x38], 1` at 0x92da1f) */
};

/* derived names: what an entry holds at +0x38: an int at +0x14 */
struct Limit00968ef0 { /* derived name */
    u8 unknown0[0x14];
    int unknown14; /* +0x14: FUN_0092d7e0 compares the count slot 0 gives with it */
};

/* derived names: what an entry holds at +0x98: slot 0 gives a count from
 * the entry's flag bit 2 (0x92d843) */
class Counter00968ef0 /* derived name */
{
  public:
    virtual int slot0(bool flag); /* derived name; not traced */
};

class Node00968ef0;

struct Entry00968ef0 { /* derived name */

    /* bit 0 of +0x18 with bit 3 of the flags or the int at +0xfc set
     * (0x92d92b, 0x92d9e7) */
    bool held() const /* derived name */
    {
        return (flags18 & 1) && ((flagse4 & 8) || unknownfc != 0);
    }

    u8 unknown0[0x18];
    u32 flags18; /* +0x18 */
    u8 unknown1c[0x4];
    int unknown20; /* +0x20 */
    u8 unknown24[0xc];
    Node00968ef0 *node30;                /* +0x30 */
    Limit00968ef0 *limit38;              /* +0x38 */
    Target00968ef0 *target;              /* +0x40 */
    Array05943280<Item00968ef0 *> items; /* +0x48 */
    u8 unknown60[0x38];
    Counter00968ef0 *counter98; /* +0x98 */
    u8 unknowna0[0x40];
    int unknowne0; /* +0xe0 */
    /* +0xe4: bit 0 has slot 19 hand the entry to FUN_0092d7e0, bit 5 has
     * that function leave it alone */
    u32 flagse4;
    int unknowne8; /* +0xe8 */
    int unknownec; /* +0xec */
    int unknownf0; /* +0xf0 */
    u8 unknownf4[0x8];
    int unknownfc; /* +0xfc */
};

static_assert(sizeof(Entry00968ef0) == 0x100 && offsetof(Entry00968ef0, counter98) == 0x98 &&
                  offsetof(Entry00968ef0, flagse4) == 0xe4,
              "Entry00968ef0");

/* derived names: the object at +0x28, of the root class: an int at +0x4c8
 * cleared by slot 19; FUN_0092d7e0 raises and lowers its count at +0x284
 * (slot 24 called when it falls to 0 with +0x4c8 clear) */
class Node00968ef0 : public Object016b9108 /* derived name */
{
  public:
    virtual void slot5();           /* derived name; not traced */
    virtual void slot6();           /* derived name; not traced */
    virtual void slot7();           /* derived name; not traced */
    virtual void slot8();           /* derived name; not traced */
    virtual void slot9();           /* derived name; not traced */
    virtual void slot10();          /* derived name; not traced */
    virtual void slot11();          /* derived name; not traced */
    virtual void slot12();          /* derived name; not traced */
    virtual void slot13();          /* derived name; not traced */
    virtual void slot14();          /* derived name; not traced */
    virtual void slot15();          /* derived name; not traced */
    virtual void slot16();          /* derived name; not traced */
    virtual void slot17();          /* derived name; not traced */
    virtual void slot18();          /* derived name; not traced */
    virtual void slot19();          /* derived name; not traced */
    virtual void slot20();          /* derived name; not traced */
    virtual void slot21();          /* derived name; not traced */
    virtual void slot22();          /* derived name; not traced */
    virtual void slot23();          /* derived name; not traced */
    virtual void slot24(int value); /* derived name; not traced */

    /* with bit 0 of the state and a limit, the count raised up to the
     * limit and the state's low bits made 3 (0x92d889, 0x92d95c) */
    void raise() /* derived name */
    {
        if ((state274 & 1) && limit288) {
            int next = count284 + 1;
            count284 = next > limit288 ? limit288 : next;
            state274 = (state274 & 0xf0000000) | 3;
        }
    }

    /* the count lowered; at its last one slot 24 is called with 1 unless
     * +0x4c8 is set, and bit 7 of +0x24 set after it when +0x280's bit 0 is:
     * whether that happened (0x92d995, 0x92da27) */
    bool lower() /* derived name */
    {
        if (count284 >= 2) {
            --count284;
            return false;
        }
        count284 = 0;
        if (unknown4c8)
            return false;
        slot24(1);
        if (flags280 & 1)
            flags24 |= 0x80;
        return true;
    }

    u8 flags24; /* +0x24: bit 0 tested by FUN_0092d7e0 */
    u8 unknown25[0x24f];
    u32 state274; /* +0x274 */
    u8 unknown278[0x8];
    u32 flags280; /* +0x280 */
    int count284; /* +0x284 */
    int limit288; /* +0x288 */
    u8 unknown28c[0x23c];
    int unknown4c8; /* +0x4c8 */
};

static_assert(offsetof(Node00968ef0, state274) == 0x274 &&
                  offsetof(Node00968ef0, unknown4c8) == 0x4c8,
              "Node00968ef0");

int FUN_0092d7e0(Entry00968ef0 *entry, Node00968ef0 *node, float value); /* derived name */

#endif
