/* src/include/tlg_game_object016b7dd0.h: the class whose vtable is at 0x016b7dd0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B7DD0_H
#define TLG_GAME_OBJECT016B7DD0_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b7d50.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16b7dd0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00bf7d70
 * and its destructor FUN_00bf8e10), AnimationStateMachine by its
 * registration (0x58b6e80: 0x70 bytes, parent BhvNode: the kind at +0x24,
 * Object016b9108Kind's). Its destructor tears down an array of counted
 * references to Object016b7d50s at +0x30 and an array of other references
 * at +0x50 (both "AnimationState" in the registration). */
class Object016b7dd0 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00bf7d70 (0xbf7e7d to 0xbf7f17): the two
     * arrays, then in the body the kind 0x23 and the rest zero */
    Object016b7dd0(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x23;
        debugFlags = 0;
        unknown48 = 0;
        stateConditionDistanceBoost = 0.0f;
        linkConditionDistanceBoost = 0.0f;
    }

    virtual ~Object016b7dd0();

  private:
    u32 debugFlags; /* +0x28 */
    u8 unknown2c[0x4];
    Array01343a80<Ref00503fb0<Object016b9108>> objects30; /* +0x30: Object016b7d50s */
    /* +0x48: registered "AnimationState" (record kind 12, 20004); null
     * from the constructor; derived name */
    Object016b9108 *unknown48;
    Array01343a80<Ref00503fb0<Object016b9108>> array50; /* +0x50 */
    float stateConditionDistanceBoost;                  /* +0x68 */
    float linkConditionDistanceBoost;                   /* +0x6c */
};

#endif
