/* src/include/tlg_game_object016b4518.h: the class whose vtable is at 0x016b4518 (game region;
 * docs/TARGETS.md). The field names are the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016B4518_H
#define TLG_GAME_OBJECT016B4518_H

#include "tlg_game_object016b3c90.h"

/* derived names: the class whose vtable is at 0x16b4518
 * (config/vtables.derived.base.txt, stored by FUN_00af90a0), derived from
 * Object016b3c90: RagdollFeedback (regs FUN_005ccd60 0x5d5e77: 0x38 bytes, parent
 * AnimationModifier); slots 5 to 6 its own (declared; their bodies are not
 * written here). */
class Object016b4518 : public Object016b3c90 /* derived name */
{
  public:
    /* inlined in the creator FUN_00af90a0: AnimationModifier's constructor
     * (modifierFlags zero before the vptr; its kind dead), then the body's
     * kind 0x52 and the registered fields (0xaf91c6 to 0xaf91d6) */
    Object016b4518(const Name &name) : Object016b3c90(name)
    {
        kind = 0x52;
        flags = 3;
        debugFlags = 0;
    }

    virtual ~Object016b4518();
    virtual void slot5(); /* derived name; FUN_001af750, not traced */
    virtual void slot6(); /* derived name; FUN_00c1b350, not traced */

  private:
    u8 unknown2c[0x4]; /* not traced */
    u32 flags;         /* +0x30 */
    u32 debugFlags;    /* +0x34 */
};

/* derived name: the type of Object016b4518 (RagdollFeedback) */
extern Type00503fb0 *D_5830918;

#endif
