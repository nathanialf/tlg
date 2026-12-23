/* src/include/tlg_game_object016ba5d0.h: the class whose vtable is at
 * 0x16ba5d0 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016BA5D0_H
#define TLG_GAME_OBJECT016BA5D0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the class whose vtable is at 0x016ba5d0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00d48d60, where its
 * constructor is inlined), registered as "Bone" (regs.txt: 0x280 bytes,
 * parent "Entity", FUN_00e10cd0 0xe485e9), derived from Object016b85e0 (the creator calls
 * that class's constructor 0xc55320 first and allocates 0x280 bytes,
 * `mov edi, 0x280` before operator new). Its destructor is not written. */
class Object016ba5d0 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, then the identity
     * rotation, the origin and the unit scale, zero at +0x270 and -1 at +0x278 and
     * +0x27c (one eight-byte store) */
    Object016ba5d0(const Name &name)
        : Object016b85e0(name), rootRotation(0.0f, 0.0f, 0.0f, 1.0f),
          rootPosition(0.0f, 0.0f, 0.0f, 1.0f), rootScale(1.0f, 1.0f, 1.0f, 1.0f), unknown270(0),
          unknown278(-1), unknown27c(-1)
    {
    }

    virtual ~Object016ba5d0();

  private:
    u8 unknown238[0x8];
    Quaternion rootRotation; /* +0x240: "rootRotation" */
    Float4A rootPosition;    /* +0x250: "rootPosition" */
    Float4 rootScale;        /* +0x260: "rootScale" (stored unaligned, 0xd48e97) */
    u64 unknown270;          /* +0x270: 0 from the constructor; not traced */
    int unknown278;          /* +0x278: -1 from the constructor; not traced */
    int unknown27c;          /* +0x27c: -1 from the constructor; not traced */
};

extern Type00503fb0 *D_5948eb8; /* derived name: the type of Object016ba5d0 */

#endif
