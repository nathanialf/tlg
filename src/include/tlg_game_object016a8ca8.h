/* src/include/tlg_game_object016a8ca8.h: the class whose vtable is at
 * 0x16a8ca8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8CA8_H
#define TLG_GAME_OBJECT016A8CA8_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_part0134af20.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16a8ca8
 * (config/vtables.derived.base.txt, stored by FUN_003795e0 FUN_00379710 FUN_00379830), derived from
 * Object016b9108: its slots 2 to 4 are the base's. 0x120 bytes (`mov edi,
 * 0x120` in its creator FUN_00379480). The field names are the type
 * registration's (the creator's records); the member at +0x50 holds the
 * counted reference at +0xe8 its destructor FUN_00379710 releases. */
class Object016a8ca8 : public Object016b9108 /* derived name */
{
  public:
    Object016a8ca8(const Name &name); /* FUN_003795e0 */
    virtual ~Object016a8ca8();

  private:
    int active; /* +0x24 */
    u8 unknown28[0x8];
    Float4A gazePos;              /* +0x30 */
    float landingGazeElapsedTime; /* +0x40 */
    u8 unknown44[0xc];
    /* +0x50: built by FUN_013455b0 and reset by the constructor's body; its
     * counted reference at +0xe8 is released by the destructor */
    Member013455b0 unknown50;
    float param_startLandingGazeDistance;          /* +0x100 */
    float param_jumpToStandEndDistance;            /* +0x104 */
    float param_jumpToColumnEndDistance;           /* +0x108 */
    float param_finishLandingGazeToStandTime;      /* +0x10c */
    float param_finishLandingGazeToColumnTime;     /* +0x110 */
    float param_finishLandingGazePlayerParentTime; /* +0x114 */
    float param_landingGazePointDistance;          /* +0x118 */
    float param_landingGazePointMinDistance;       /* +0x11c */
};

#endif
