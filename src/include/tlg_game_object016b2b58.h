/* src/include/tlg_game_object016b2b58.h: the class whose vtable is at 0x016b2b58 (game region;
 * docs/TARGETS.md). The field names are the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016B2B58_H
#define TLG_GAME_OBJECT016B2B58_H

#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b2b58
 * (config/vtables.derived.base.txt, stored by FUN_00a98df0), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its own fields (from
 * +0x24) are not traced. */
class Object016b2b58 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00a98df0: the registered fields
     * (Ai2InstructionEntityParams, regs FUN_002370b0 0x24c4ab: 0x38 bytes) */
    Object016b2b58(const Name &name)
        : Object016b9108(name), activeMoveInitTime(60.0f), activeMoveStartTime(60.0f),
          activeMoveReverseInterval(30.0f), hintActionEnable(0), hintActionKeepingTime(30.0f)
    {
    }

    virtual ~Object016b2b58();

  private:
    float activeMoveInitTime;        /* +0x24 */
    float activeMoveStartTime;       /* +0x28 */
    float activeMoveReverseInterval; /* +0x2c */
    int hintActionEnable;            /* +0x30 */
    float hintActionKeepingTime;     /* +0x34 */
};

/* derived name: the type of Object016b2b58 (Ai2InstructionEntityParams) */
extern Type00503fb0 *D_5829b20;

#endif
