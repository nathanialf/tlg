/* src/include/tlg_game_object016a91c8.h: the class whose vtable is at
 * 0x16a91c8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A91C8_H
#define TLG_GAME_OBJECT016A91C8_H

#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived name: the class whose vtable is at 0x16a91c8
 * (config/vtables.derived.base.txt, stored by FUN_003e4660 FUN_003e4870), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its type is registered
 * as "HitActionParams" (FUN_002370b0 at 0x27f463, 0x80 bytes, the type's
 * record at 0x57d23f0), and its fields' names are the registration's. */
class Object016a91c8 : public Object016b9108 /* derived name */
{
  public:
    Object016a91c8(const Name &name); /* FUN_003e4660 */
    virtual ~Object016a91c8();

    /* derived name: one of the four HitRange values set. A call on the
     * object, as the Names' assignments are: the two lists' constructors take
     * the object before the value in each of the four (the object in rax, the
     * value in ecx: 0x475b55 to 0x475b8d, 0x42a951 to 0x42a98d), where an
     * assignment to the lane takes the value first */
    void setHitRange(int index, float value) /* derived name */
    {
        HitRange[index] = value;
    }

    Name Sender;                 /* +0x24 */
    Name EquipSoldierSender;     /* +0x28 */
    float DeadMinSpeed;          /* +0x2c: FLT_MAX from the constructor */
    Float4A HitRange;            /* +0x30 */
    Name ForceSamplingAssetName; /* +0x40 */
    Name RangeAction[4];         /* +0x44 */
    Name RangeActionL[4];        /* +0x54 */
    Name RangeActionHardType[4]; /* +0x64 */
};

#endif
