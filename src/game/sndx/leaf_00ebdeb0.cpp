/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_instance.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_trace.h"
#include "tlg_types.h"

int _FDclass(float x);
int FUN_00ed8740(int code, int, int line, const char *format, ...); /* derived name */
void FUN_00ed52a0();                                                /* derived name */

static const int kFloatNan = 2;       /* derived name */
static const u32 kCategoryCount = 32; /* derived name */
static const u32 kTraceVariable =
    0x400; /* derived name: the categories' and variables' trace bit */
static const float kVolumeOne = 16384.0f; /* derived name: a volume of 1.0 as a category keeps it */

/* volatile: no code of the executable stores to it (as leaf_00ed7980.cpp's D_5a8e0c4) */
extern volatile s32 D_5a8e0bc; /* derived name */

extern const char D_15c27e6[]; /* "Invalid category ID (%d)\n" */
extern const char D_15c2800[]; /* "Invalid SetCategoryVolume parameter category=%d (%f)\n" */
extern const char D_15c1c95[]; /* "sceSndxCategorySetVolume" */
extern const char D_15c47a0[]; /* "U F" */

/* derived name: sceSndxCategorySetVolume's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxCategorySetVolumeLocked(u32 category, float volume) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    int done;
    if (category >= kCategoryCount) {
        done = FUN_00ed8740(-7, 0, 2045, D_15c27e6, category);
    } else if (_FDclass(volume) == kFloatNan) {
        done = FUN_00ed8740(-7, 0, 2048, D_15c2800, category, volume);
    } else {
        /* volatile: the slot's value as read and its new one, kept in the
         * frame as the API lock's (tlg_sndx_lock.h) */
        volatile s32 was;
        /* volatile: (see above) */
        volatile s32 now = (s32)((volume < 0.0f   ? 0.0f
                                  : volume < 1.0f ? volume
                                                  : 1.0f) *
                                 kVolumeOne);
        do
            was = D_5a8e008->categoryVolumes[category];
        while (sndxCompareAndSwap(&D_5a8e008->categoryVolumes[category], was, now) != was);
        done = 0;
        if (was != now)
            FUN_00ed52a0();
    }
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxCategorySetVolume (the name it traces): the volume of `category`
 * set to `volume` (0 to 1), the instances brought up to date when it
 * changed; a bad category (line 2045) or a NaN (line 2048) is reported. The
 * first parameter is not read */
// NONMATCHING: 439 bytes for 459: the volume's clamp is a branch (CodeGenPrepare's select to branch,
// the fcmp one use) where the base has `cmovb`; the base reloads D_5a8e008 once a pass before the
// exchange and reads the slot through the previous pass's pointer (a load PRE across the cmpxchg
// that a seq_cst exchange forbids, MemoryDependence/AliasAnalysis.cpp:326), and keeps the result in
// r15 (one class with the leave's registers)
void FUN_00ebdeb0(int, u32 category, float volume) /* derived names */
{
    const int result = sndxCategorySetVolumeLocked(category, volume);
    if ((D_179efa0 & kTraceVariable) || D_5a8e0bc != 0)
        FUN_00ef9ba0(0, kTraceVariable, __builtin_return_address(1), result, D_15c1c95, D_15c47a0,
                     category, volume);
}
