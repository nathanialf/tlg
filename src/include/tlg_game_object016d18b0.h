/* src/include/tlg_game_object016d18b0.h: the class whose type registers as
 * "ParticleRenderExt" (game region; docs/TARGETS.md). The names in quotes
 * are the registration's strings; every other name here is derived. */
#ifndef TLG_GAME_OBJECT016D18B0_H
#define TLG_GAME_OBJECT016D18B0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016ba190.h"

/* derived name: the class whose vtable is at 0x16d18b0
 * (config/vtables.derived.base.txt, stored by FUN_00ccaa30), over
 * Object016ba190: ParticleRenderExt (registered by FUN_00cbf840 at 0xcc598b:
 * 0x120 bytes, parent RenderExt; "sortID" at +0xfc and "lightingOp" at
 * +0x100). Its members start in the base's tail at +0xf8. It is the primary
 * base of TricoParticleRenderableObject (the class at 0x16c7b78, registered
 * at 0x9398e5 with this parent): FUN_00958460 sets the same words as
 * FUN_00ccaa30 (0x958695 to 0x9586c4 against 0xccab44 to 0xccab7e: -1,
 * -1.0f, 0, -1, then 16 zero bytes at +0x110).
 *
 * The destructor is empty and defined in the class: the derived class's
 * destructor (FUN_0137e6e0) ends in a jump straight to Object016ba190's
 * (0xd237d0), and this class's own complete and deleting destructors in
 * the executable are the shared empty ones (slots 0 and 1 of 0x16d18b0:
 * 0x81b370, 0x81b380, leaf_0081b370.cpp). */
class Object016d18b0 : public Object016ba190 /* derived name */
{
  public:
    /* inlined in its creator (0xccab44..0xccab7e) and in FUN_00958460: the
     * base's constructor out of line, the vptr, then the members */
    Object016d18b0(const Name &name)
        : Object016ba190(name), unknownf8(-1), sortID(-1.0f), lightingOp(0), unknown104(-1),
          unknown110(0), unknown118(0)
    {
    }

    virtual ~Object016d18b0() {}

  protected:
    int unknownf8;      /* +0xf8: -1 from the constructor; a sort bias (FUN_00958920) */
    float sortID;       /* +0xfc: -1.0f until computed (FUN_00958920) */
    u32 lightingOp;     /* +0x100 */
    int unknown104;     /* +0x104: -1 from the constructor; handed to FUN_00b88940 */
    u8 unknown108[0x8]; /* +0x108: not set by the constructor */
    /* +0x110, +0x118: null from the constructor, one 16-byte integer store
     * (0xccab7e, 0x9586c4); not traced */
    void *unknown110;
    void *unknown118;
};

#endif
