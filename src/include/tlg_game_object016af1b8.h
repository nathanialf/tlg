/* src/include/tlg_game_object016af1b8.h: the class whose vtable is at 0x016af1b8 (game region;
 * docs/TARGETS.md). The fields' names are the registration's; the others
 * are derived. */
#ifndef TLG_GAME_OBJECT016AF1B8_H
#define TLG_GAME_OBJECT016AF1B8_H

#include "tlg_game_object016cc130.h"

/* derived names: the class whose vtable is at 0x16af1b8
 * (config/vtables.derived.base.txt, stored by FUN_00871730 and
 * FUN_01372190), over Object016cc130 (tlg_game_object016cc130.h): its
 * destructor releases four counted references, +0x88 down to +0x70, then
 * runs the base's as a tail call. Registered "VelocityFx" (0x90 bytes,
 * regs FUN_0085eb50 0x865c78; the references its four EffectProcedures). */
class Object016af1b8 : public Object016cc130 /* derived name */
{
  public:
    /* inlined in the creator FUN_00871730: the base built from the name,
     * the vptr, the flags and the event zero, the minimum velocity from the
     * constant at 0x1538db0, the references empty (one 32-byte store)
     * (0x8718bb to 0x8718eb) */
    Object016af1b8(const Name &name)
        : Object016cc130(name), flags(0), event(0), minVelocity(0.1f, 0.5f, 2.0f, 10.0f)
    {
    }

    virtual ~Object016af1b8();

  private:
    u32 flags;                                /* +0x58 */
    int event;                                /* +0x5c */
    Float4 minVelocity;                       /* +0x60 */
    Ref00503fb0<Object016b9108> unknown70[4]; /* +0x70 */
};

#endif
