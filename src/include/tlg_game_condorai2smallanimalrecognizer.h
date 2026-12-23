/* src/include/tlg_game_condorai2smallanimalrecognizer.h: the registered
 * "CondorAi2SmallAnimalRecognizer" (0x48 bytes, FUN_002370b0 at 0x26ca18;
 * game region, docs/TARGETS.md), which the condor holds at +0x778. The
 * fields' names are the registration's. */
#ifndef TLG_GAME_CONDORAI2SMALLANIMALRECOGNIZER_H
#define TLG_GAME_CONDORAI2SMALLANIMALRECOGNIZER_H

#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

class CondorAi2SmallAnimalRecognizer : public Object016b9108
{
  public:
    /* derived name: the bats forgotten, the interval due at once. In line in
     * FUN_00301810 (0x301bdf to 0x301c78), its one site (inferred to be a
     * member as the condor's other parts' resets are) */
    void reset()
    {
        state = 0;
        curBatEntName = Name();
        prevBatEntName = Name();
        intervalElapsedTime = param_intervalTime;
        interestStateElapsedTime = 0.0f;
    }

  private:
    int state;                       /* +0x24 */
    Name curBatEntName;              /* +0x28 */
    Name prevBatEntName;             /* +0x2c */
    float intervalElapsedTime;       /* +0x30 */
    float interestStateElapsedTime;  /* +0x34 */
    float param_recognitionDistance; /* +0x38 */
    float param_recognitionAngle;    /* +0x3c */
    float param_intervalTime;        /* +0x40 */
};

static_assert(sizeof(CondorAi2SmallAnimalRecognizer) == 0x48,
              "CondorAi2SmallAnimalRecognizer: the registered size");

#endif
