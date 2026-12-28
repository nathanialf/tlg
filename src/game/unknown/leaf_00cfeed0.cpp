/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016bdc60.h"
#include "tlg_game_playgo00d006b0.h"
#include "tlg_libc.h"

extern "C" {
int sceSysmoduleLoadModule(u16 id);
int sceCommonDialogInitialize(void);
u64 sceKernelGetTscFrequency(void);
u64 sceKernelReadTsc(void);
}

enum { SCE_SYSMODULE_MESSAGE_DIALOG = 0xa4 }; /* named by the message below */

extern float D_5946d78; /* derived name: the seconds in one tick of the time stamp counter */

/* 0xcfeed0: the game's start: the two names "_", the chunks and the file
 * system made, the system's dialogs readied (0 where they are not), then
 * the clock started from the time stamp counter and the times set */
int Object013b3a80::slot20()
{
    unknown160 = Name("_");
    unknown164 = Name("_");
    chunks = new PlayGo00d006b0;
    fileSystem = new Object016bdc60;
    int result = sceSysmoduleLoadModule(SCE_SYSMODULE_MESSAGE_DIALOG);
    if (result != 0) {
        printf("sceSysmoduleLoadModule(SCE_SYSMODULE_MESSAGE_DIALOG) error: %08x\n", result);
        return 0;
    }
    result = sceCommonDialogInitialize();
    if (result < 0) {
        printf("sceCommonDialogInitialize() error: %08x\n", result);
        return 0;
    }
    clock.rate = 1.0 / sceKernelGetTscFrequency();
    D_5946d78 = clock.rate;
    const u64 now = sceKernelReadTsc();
    clock.elapsed = 0;
    clock.last = now;
    unknown18c = now * clock.rate;
    edt = 0.0f;
    unknown198 = 0.0f;
    unknown19c = 0.0f;
    unknown1b8 = 1.0f;
    unknown1a4 = 0.0f;
    return 1;
}
