/* src/include/tlg_game_object016b1e08.h: the class whose vtable is at 0x016b1e08 (game region;
 * docs/TARGETS.md). The field names are the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016B1E08_H
#define TLG_GAME_OBJECT016B1E08_H

#include "tlg_game_object01343880.h"

/* derived names: the class whose vtable is at 0x16b1e08
 * (config/vtables.derived.base.txt, stored by FUN_00a31340), derived from
 * Object01343880 (tlg_game_object01343880.h: slots 5 to 8 are that class's). Its own fields (from +0x34)
 * are not traced. */
class Object016b1e08 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator FUN_00a31340: EntityExt's fields zero, then the
     * registered four in one 16-byte store (the constant at 0x153c9f0: 10,
     * 20, 1, 0.5; SND_CondorVoiceDir, regs FUN_00a31aa0 0xa32963: 0x48
     * bytes) */
    Object016b1e08(const Name &name)
        : Object01343880(name), dirLevel0(10.0f), dirLevel1(20.0f), dirAngle0(1.0f), dirAngle1(0.5f)
    {
    }

    virtual ~Object016b1e08();

  private:
    float dirLevel0; /* +0x34 */
    float dirLevel1; /* +0x38 */
    float dirAngle0; /* +0x3c */
    float dirAngle1; /* +0x40 */
};

/* derived name: the type of Object016b1e08 (SND_CondorVoiceDir) */
extern Type00503fb0 *D_5827b40;

#endif
