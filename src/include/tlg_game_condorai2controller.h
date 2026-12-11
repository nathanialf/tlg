/* src/include/tlg_game_condorai2controller.h: the condor's controller
 * (game region; docs/TARGETS.md): the registered class "CondorAi2Controller"
 * (type 0x57cfad8, 0x130 bytes, registered at 0x255ff2 with the nine fields
 * named here), which the condor holds by a counted reference at +0x6b8. */
#ifndef TLG_GAME_CONDORAI2CONTROLLER_H
#define TLG_GAME_CONDORAI2CONTROLLER_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_slots00370c20.h"
#include "tlg_math.h"
#include "tlg_types.h"

class Object016a8430; /* tlg_game_object016a8430.h: the condor ("CondorAi2Ext") */

class CondorAi2Controller : public Counted00c14bc0
{
  private:
    u8 unknownc[0x24];

  public:
    int reqDemoRefresh; /* +0x30 */

  private:
    u8 unknown34[0x8];

  public:
    int reqActionBend; /* +0x3c */

  private:
    u8 unknown40[0x8];

  public:
    int pathUpdateFlag;      /* +0x48 */
    int skipPathUpdate;      /* +0x4c */
    int usablePathTypes;     /* +0x50 */
    int directLeadType;      /* +0x54 */
    Name directLeadPathName; /* +0x58 */
    int directLeadEdgeIndex; /* +0x5c */

  private:
    u8 unknown60[0x80];

  public:
    int debugDisp; /* +0xe0 */

  private:
    u8 unknowne4[0x1c];

  public:
    Slots00370c20 slots; /* +0x100 (derived name): the numbered names FUN_00370e40 takes from */

  private:
    u8 unknown128[0x8];
};

/* derived names: takes a numbered name from the controller's set and makes
 * the thing for the condor from two paths (leaf_00370e40.cpp); the script's
 * "CondorRequestSpaceCheckByVectors" calls it (FUN_00334c40) */
int FUN_00370e40(CondorAi2Controller *self, Object016a8430 *object,
                 const Array05943280<Float4A> *forwardPath,
                 const Array05943280<Float4A> *backwardPath, Name *out, int mode, const Name &kind,
                 int mark);

#endif
