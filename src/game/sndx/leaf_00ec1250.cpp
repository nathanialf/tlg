/* src/game/sndx/: functions inside the sndx sound runtime (docs/TARGETS.md); sndx_buss_fx.c's */
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_bussfx05a8df90.h"
#include "tlg_sndx_text.h"
#include "tlg_sndx_xfade.h"
#include "tlg_types.h"

extern const char D_15c1b73[15]; /* "sndx_finalizer" */

int FUN_00efb0a0(Object00efb0a0 *object); /* derived name */
int FUN_00ec15d0(RecordHalf05a8df90 *context, u32 scopeIndex, const char *name,
                 Variable00ec3c00 **variable); /* derived name */

/* derived name: the default value of the variable `name` of the scope's buss FX
 * `index` (the finalizer past them) set, when a crossfade of the scope has a
 * parameter of that name; -11 when none has */
int FUN_00ec1250(RecordHalf05a8df90 *half, u32 scope, u32 index, const char *name,
                 f32 value) /* derived name */
{
    BussFxSlot00ebff80 &slot = half->slots[scope];
    char variableName[sizeof(Variable00ec3c00::name)];
    u64 count;
    Xfader00f0d330 *xfaders;
    u64 i;

    copyName(variableName, index < slot.rackNameCount ? slot.rackNames[index] : D_15c1b73,
             sizeof(variableName));
    appendName(variableName, ".", sizeof(variableName));
    appendName(variableName, name, sizeof(variableName));

    count = slot.xfaderCount;
    xfaders = slot.xfaders;
    for (i = 0; i < count; ++i) {
        Xfader00f0d330 *xfader;
        int found;
        Variable00ec3c00 *variable;
        int result;

        xfader = &xfaders[i];
        if (!xfader)
            continue;
        found = 0;
        if (xfader->object) {
            FUN_00efb0a0(xfader->object);
            found = xfadeFindParameter(xfaderXfade(xfader), variableName);
            sndxObjectReadUnlock(xfader->object);
        }
        if (found < 0)
            continue;
        result = FUN_00ec15d0(half, scope, variableName, &variable);
        if (result < 0)
            return result;
        variable->defaultValue = value;
        variable->hasDefault = true;
        return 0;
    }
    return -11;
}
