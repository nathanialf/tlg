/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx.h"
#include "tlg_types.h"

/* the volume of `category` set to `volume` (sceSndxCategorySetVolume,
 * tlg_sndx.h, held inlined). The first parameter is not read */
// NONMATCHING: 439 bytes for 459: the volume's clamp is a branch (CodeGenPrepare's select to branch,
// the fcmp one use) where the base has `cmovb`; the base reloads D_5a8e008 once a pass before the
// exchange and reads the slot through the previous pass's pointer (a load PRE across the cmpxchg
// that a seq_cst exchange forbids, MemoryDependence/AliasAnalysis.cpp:326), and keeps the result in
// r15 (one class with the leave's registers)
void FUN_00ebdeb0(int, u32 category, float volume) /* derived names */
{
    sceSndxCategorySetVolume(category, volume);
}
