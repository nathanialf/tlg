/* src/include/tlg_game_object016ae900.h: the class whose vtable is at 0x016ae900 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AE900_H
#define TLG_GAME_OBJECT016AE900_H

#include "tlg_game_object016ba190.h"

/* derived names: the class whose vtable is at 0x16ae900 (config/vtables.base.txt), 0x100
 * bytes over the class at 0x16ba190, nothing of its own: CustomRenderExt (regs FUN_0081bb10
 * 0x81daa8: 0x100 bytes, parent RenderExt), made by FUN_0081b200. Its destructors are the
 * shared empty ones (slots 0 and 1: 0x81b370, 0x81b380, leaf_0081b370.cpp). */
class Object016ae900 : public Object016ba190 /* derived name */
{
  public:
    /* inlined in the creator FUN_0081b200: the base's constructor (0xd23490) out of line,
     * then the vptr (0x81b321) */
    Object016ae900(const Name &name) : Object016ba190(name) {}

    virtual ~Object016ae900();
};

/* derived name: the type of Object016ae900 (CustomRenderExt) */
extern Type00503fb0 *D_581b798;

#endif
