/* src/include/tlg_game_object016b43d0.h: the class whose vtable is at 0x016b43d0 (game region;
 * docs/TARGETS.md). The field names are the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016B43D0_H
#define TLG_GAME_OBJECT016B43D0_H

#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b43d0
 * (config/vtables.derived.base.txt, stored by FUN_00af1910), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its fields are the
 * registration's (PaAssociationData, 0x58 bytes: regs FUN_00af1a70
 * 0xaf79f0), twelve ints, all zero from the constructor (the creator's two
 * overlapping 32-byte zero stores over +0x24 to +0x53). */
class Object016b43d0 : public Object016b9108 /* derived name */
{
  public:
    Object016b43d0(const Name &name)
        : Object016b9108(name), PAPlayer(0), PACondor(0), PASoldier(0), PACondorTail(0), PAMisc(0),
          PACondorArmor(0), PAPlayerSub0(0), PACondorSub0(0), PASoldierSub0(0), PACondorTailSub0(0),
          PAMiscSub0(0), PACondorArmorSub0(0)
    {
    }

    virtual ~Object016b43d0();

  private:
    int PAPlayer;          /* +0x24 */
    int PACondor;          /* +0x28 */
    int PASoldier;         /* +0x2c */
    int PACondorTail;      /* +0x30 */
    int PAMisc;            /* +0x34 */
    int PACondorArmor;     /* +0x38 */
    int PAPlayerSub0;      /* +0x3c */
    int PACondorSub0;      /* +0x40 */
    int PASoldierSub0;     /* +0x44 */
    int PACondorTailSub0;  /* +0x48 */
    int PAMiscSub0;        /* +0x4c */
    int PACondorArmorSub0; /* +0x50 */
};

/* derived name: the type of Object016b43d0 (PaAssociationData) */
extern Type00503fb0 *D_582fed8;

#endif
