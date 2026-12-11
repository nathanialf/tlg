/* src/include/tlg_game_condorai2controlmode.h: the object registered as
 * "CondorAi2ControlMode" (game region; docs/TARGETS.md). The class and field
 * names are the registration's (FUN_002370b0 at 0x257a9b, size 0x88; scratch
 * c1537 regs.txt). */
#ifndef TLG_GAME_CONDORAI2CONTROLMODE_H
#define TLG_GAME_CONDORAI2CONTROLMODE_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object05945a38.h"

extern Type00503fb0 *D_57cc570; /* derived name: the control mode's type */

/* "CondorAi2ControlMode": a mode's name and its four lists of command names,
 * read from a script's arguments (FUN_002ef2b0) */
class CondorAi2ControlMode : public Object016b9108
{
  public:
    Name modeName;                             /* +0x24 */
    Array01343a80<Name> singleCommands;        /* +0x28 */
    Array01343a80<Name> multiCommands;         /* +0x40 */
    Array01343a80<Name> defaultSingleCommands; /* +0x58 */
    Array01343a80<Name> defaultMultiCommands;  /* +0x70 */
};

/* derived name: appends a reference to the mode to the array
 * (leaf_002ef7f0.cpp) */
void FUN_002ef7f0(Array05943280<Ref00503fb0<CondorAi2ControlMode>> *array,
                  const Ref00503fb0<CondorAi2ControlMode> &value);

inline void Object016a8430::addControlMode(CondorAi2ControlMode *mode)
{
    FUN_002ef7f0(&controlModes, Ref00503fb0<CondorAi2ControlMode>(mode));
}

#endif
