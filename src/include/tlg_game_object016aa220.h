/* src/include/tlg_game_object016aa220.h: the class whose vtable is at 0x16aa220
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AA220_H
#define TLG_GAME_OBJECT016AA220_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_simd.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16aa220
 * (config/vtables.derived.base.txt, stored by FUN_004b4ea0 FUN_004b5010), 0x90 bytes
 * (`mov edi, 0x90` before operator new in its creator FUN_004b4d40),
 * derived from Object016b9108 (its creator leaves the type's record for
 * that constructor); the classes between are not traced. Its constructor
 * FUN_004b4ea0 (func_004b5e30.cpp, the unit whose copy of VECTOR_Z it
 * reads) clears the fields and sets them again in its body. Its destructor
 * FUN_004b5010, the key function (leaf_004b5010.cpp), empties the
 * reference at +0x50 by compare-and-swap. The names at +0x50, +0x58, +0x5c
 * and +0x7c are the type registration's (the creator's records). */
class Object016aa220 : public Object016b9108 /* derived name */
{
  public:
    Object016aa220(const Name &name); /* FUN_004b4ea0 */
    virtual ~Object016aa220();

  private:
    u8 unknown24[0xc];
    Float4A unknown30; /* +0x30: zero from the constructor's body; not traced */
    Vec4
        unknown40; /* +0x40: the unit's VECTOR_Z set lane by lane by the constructor's body; not traced */
    /* +0x50: emptied by compare-and-swap in the destructor's body, then
     * released the plain way by its own destructor */
    AtomicRef0045c470<Object016b9108> SoldierTarget;
    u32 recognitionFlags;   /* +0x58 */
    u32 aiRecognitionFlags; /* +0x5c */
    float unknown60;        /* +0x60: -inf from the constructor; not traced */
    int unknown64;   /* +0x64: 0 from the constructor's list, left alone by its body; not traced */
    int unknown68;   /* +0x68: not traced */
    int unknown6c;   /* +0x6c: not traced */
    int unknown70;   /* +0x70: not traced */
    float unknown74; /* +0x74: -inf from the constructor; not traced */
    int unknown78;   /* +0x78: not traced */
    int precedingCount; /* +0x7c */
    int unknown80;      /* +0x80: not traced */
    /* +0x84: FLOAT_ZERO from the constructor's list, left alone by its
     * body; not traced. The copy of another unit's constant is a load at
     * the unit stage, so the 16-byte clear of +0x50 is made before it and
     * the link's folded 0 is stored after the clear, as in the base */
    float unknown84;
    int unknown88; /* +0x88: not traced */
    int unknown8c; /* +0x8c: not traced */
};

#endif
