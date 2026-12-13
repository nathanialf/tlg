/* src/include/tlg_game_object016b44d0.h: the class whose vtable is at 0x016b44d0 (game region;
 * docs/TARGETS.md). The field names are the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016B44D0_H
#define TLG_GAME_OBJECT016B44D0_H

#include "tlg_game_object016b3c90.h"

/* derived names: the class whose vtable is at 0x16b44d0
 * (config/vtables.derived.base.txt, stored by FUN_00af8e20), derived from
 * Object016b3c90: RagdollAdjustModifier (regs FUN_005ccd60 0x5d6dd7: 0x40 bytes, parent
 * AnimationModifier); slots 5 to 6 its own (declared; their bodies are not
 * written here). */
class Object016b44d0 : public Object016b3c90 /* derived name */
{
  public:
    /* inlined in the creator FUN_00af8e20: AnimationModifier's constructor
     * (modifierFlags zero before the vptr; its kind dead), then the body's
     * kind 0x53 and the registered fields (0xaf8f46 to 0xaf8f5e) */
    Object016b44d0(const Name &name) : Object016b3c90(name)
    {
        kind = 0x53;
        flags = 1;
        debugFlags = 0;
        adjustTransitionTime = 0.1f;
    }

    virtual ~Object016b44d0();
    virtual void slot5(); /* derived name; FUN_001af750, not traced */
    virtual void slot6(); /* derived name; FUN_00c1b350, not traced */

  private:
    u8 unknown2c[0x4];          /* not traced */
    u32 flags;                  /* +0x30 */
    u32 debugFlags;             /* +0x34 */
    float adjustTransitionTime; /* +0x38 */
};

/* derived name: the type of Object016b44d0 (RagdollAdjustModifier) */
extern Type00503fb0 *D_58306b0;

#endif
