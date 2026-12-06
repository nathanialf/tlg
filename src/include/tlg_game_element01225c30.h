/* src/include/tlg_game_element01225c30.h: the 0x70-byte element of the
 * array at +0x128 of Object016ca810 (tlg_game_object016d6a90.h), appended by
 * FUN_01225c30 and searched by its kind by the slot 4 of the classes over
 * Object016ca810. Every name here is derived. */
#ifndef TLG_GAME_ELEMENT01225C30_H
#define TLG_GAME_ELEMENT01225C30_H

#include "tlg_game_vector.h"
#include "tlg_math.h"
#include "tlg_simd.h"

struct Pair01225c30 { /* derived name */
    int kind;         /* +0x0: what a search compares (5, 17, 18) */
    int unknown4;
};

/* derived names: three words whose zeros are three 32-bit stores wherever
 * one is made (0x12250b9 to 0x12250cd, 0x121dbf4 to 0x121dc02), never one
 * 64-bit store: neighbours differ in type (the stores of equal constants
 * of one type are merged). Which is the float is not traced: the middle
 * one here. */
struct Triple01225c30 { /* derived name */
    int unknown0;
    float unknown4;
    int unknown8;
};

/* derived name: a rotation as four floats on a 16-byte boundary with no
 * constructor: a copy is the whole of it (`vmovaps`), and a local copy of
 * one stays in the frame when the object it is then assigned to is read
 * after the copy is made (0x12250e3 to 0x12250f8: the two copies are block
 * copies and the read between them may alias the first's source, which
 * stops MemCpyOpt, MemCpyOptimizer.cpp:805) */
struct alignas(16) Rotation01225c30 { /* derived name */
    float x;
    float y;
    float z;
    float w;
};

/* derived names: an element's value, the part a search gives (the 0x30
 * bytes from +0x10): a vector, a rotation and three ints. A value of its
 * own is a zero vector, the including unit's VECTOR_W lane by lane (two
 * 64-bit loads and four 32-bit stores, 0x1225078 to 0x12250b3) and three
 * zeros, stored in that order. */
struct Value01225c30 { /* derived name */

    Value01225c30()
    {
        unknown0.quad = _mm_setzero_ps();
        const Float4Data unit = reinterpret_cast<const Float4Data &>(VECTOR_W);
        rotation.x = unit.x;
        rotation.y = unit.y;
        rotation.z = unit.z;
        rotation.w = unit.w;
        unknown20.unknown0 = 0;
        unknown20.unknown4 = 0.0f;
        unknown20.unknown8 = 0;
    }

    Value01225c30(const Value01225c30 &other)
        : unknown0(other.unknown0), rotation(other.rotation), unknown20(other.unknown20)
    {
    }

    hkVector4 unknown0;        /* +0x0 */
    Rotation01225c30 rotation; /* +0x10: copied to the fade entry of the element's kind */
    Triple01225c30 unknown20;  /* +0x20 */
};

/* derived names: the element FUN_01225c30 appends (six sites of
 * FUN_0121a680, each building one on the stack: the ints at +0x0 and +0x4,
 * zero vectors, an address at +0x40, the word at +0x60 -1). Its
 * copy constructor copies member by member: each member on its own, the
 * pair at +0x0 as one quadword, the vectors as `vmovaps`, the three ints at
 * +0x30 as a quadword and a doubleword, the pointer, the aligned four floats
 * lane by lane and the int (0x1225cd4 to 0x1225d26). An implicit copy
 * constructor copies the trivially copyable members from +0x0 to +0x48 as
 * one block (two `vmovups ymm`): clang merges members into one copy only
 * for a defaulted constructor (CGClass.cpp:1056, MemcpyableCtor). The
 * other members' use is not traced. */
struct Element01225c30 { /* derived name */

    Element01225c30(const Element01225c30 &other)
        : unknown0(other.unknown0), value(other.value), unknown40(other.unknown40),
          unknown50(other.unknown50), unknown60(other.unknown60)
    {
    }

    Pair01225c30 unknown0;
    Value01225c30 value;   /* +0x10 */
    const char *unknown40; /* +0x40 */
    Float4A unknown50;     /* +0x50 */
    int unknown60;         /* +0x60 */
};

#endif
