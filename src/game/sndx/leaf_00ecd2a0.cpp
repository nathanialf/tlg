/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_sndx_fxtype00ecd2a0.h"

/* derived names: the classes a buss's effect is made from (each effect
 * type's third field, 0x57ad660 and on: not read) */
struct FxClass00ecd2a0; /* derived name */
extern FxClass00ecd2a0 D_57ad660;
extern FxClass00ecd2a0 D_57ad540;
extern FxClass00ecd2a0 D_57ad420;
extern FxClass00ecd2a0 D_57ad200;
extern FxClass00ecd2a0 D_57ad160;
extern FxClass00ecd2a0 D_57ace80;
extern FxClass00ecd2a0 D_57acd20;
extern FxClass00ecd2a0 D_57acbc0;
extern FxClass00ecd2a0 D_57acb40;
extern FxClass00ecd2a0 D_57acaa0;
extern FxClass00ecd2a0 D_57ac9e0;

/* the effect types by number (generated from the base by
 * tools/gen_data_inc.py, docs/DECISIONS.md D18) */
extern const FxType00ecd2a0 D_16beb00[11];
const FxType00ecd2a0 D_16beb00[11] = {
#include "gen/D_16beb00.inc"
};

int sndxStrCmp(const char *a, const char *b); /* derived name: sndx_string.cpp */

/* derived name: the number of the effect type named `name`, -1 for none */
int FUN_00ecd2a0(const char *name) /* derived name */
{
    for (u32 i = 0; i < sizeof(D_16beb00) / sizeof(D_16beb00[0]); ++i) {
        if (sndxStrCmp(D_16beb00[i].name, name) == 0)
            return D_16beb00[i].type;
    }
    return -1;
}
