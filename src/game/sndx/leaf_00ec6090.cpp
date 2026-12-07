/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_game_memory.h"
#include "tlg_sce_kernel.h"
#include "tlg_sndx_record05a8e170.h"
#include "tlg_sndx_thread.h"
#include "tlg_types.h"

struct Ngs2Handle00ecc780;     /* derived name: opaque (leaf_00ecc780.cpp's) */
struct Ngs2BufferInfo00ebf6b0; /* derived name (leaf_00ebf620.cpp's) */

extern "C" int sceNgs2RackDestroy(Ngs2Handle00ecc780 *rack, Ngs2BufferInfo00ebf6b0 *info);
extern "C" int sceNgs2SystemDestroy(Ngs2Handle00ecc780 *system, Ngs2BufferInfo00ebf6b0 *info);
extern "C" int sceAudio3dPortClose(unsigned int port);
extern "C" int sceAudio3dTerminate();
int sceSysmoduleUnloadModule(u16 id);

/* derived names: the runtime (the pointer at 0x5a8dfa0) as its shutdown
 * sees it: 0x4d00 bytes, a mutex at +0x10, the NGS2 system at +0x60 and its
 * racks at +0x68 to +0x80 (the last one only when made) */
struct Runtime00ec6090 { /* derived name */
    u8 unknown0[0x10];
    Mutex05a8e170 mutex; /* +0x10 */
    u8 unknown20[0x40];
    Ngs2Handle00ecc780 *system; /* +0x60 */
    Ngs2Handle00ecc780 *rack68; /* +0x68 */
    Ngs2Handle00ecc780 *rack70; /* +0x70 */
    Ngs2Handle00ecc780 *rack78; /* +0x78 */
    Ngs2Handle00ecc780 *rack80; /* +0x80: the voice rack */
    u8 unknown88[0x4d00 - 0x88];
};

extern Runtime00ec6090 *D_5a8dfa0; /* derived name */

/* derived names: set while the 3D audio module is loaded and its port in
 * use (leaf_00eccf50.cpp), and while the NGS2 module is loaded */
extern bool D_5a8df98;
extern bool D_5a8df99;
/* derived names: the audio output's event flag and its thread
 * (leaf_00ecc810.cpp waits on the flag and pushes the port) */
extern SceKernelEventFlag D_5a8dfb0;
extern Thread05a8e0f8 D_5a8dfb8;
extern unsigned int D_179ef90; /* derived name: the port, -1 when closed */

extern const char D_15c1e89[]; /* " Low level systems are shutdown\n" */
extern const char D_15c1eaa[]; /* " Unload NGS2 module\n" */
extern const char D_15c1ebf[]; /* " Unload Audio3d module\n" */

void FUN_00ecc4a0(const char *format, ...); /* derived name */

/* derived name: the runtime shut down: its racks and the NGS2 system
 * destroyed; with the 3D audio in use, the output thread told to quit, woken
 * and stopped, its event flag deleted, the port closed and the 3D audio
 * ended; the runtime's mutex destroyed and the runtime cleared and dropped;
 * then the NGS2 and 3D audio modules unloaded when loaded */
// NONMATCHING: 517 bytes against 525 (3 compiles), everything equal but the NGS2 module's flag test:
// the base loads D_5a8df99 alone and tests it `and eax, 1; cmp eax, 1; jne` (as the two tests of
// D_5a8df98), the build folds it to `cmp byte ptr [rip], 0; je`. The thread's quit flag volatile
// put its first store before the event flag's read, as in the base
int FUN_00ec6090() /* derived name */
{
    if (D_5a8dfa0->rack80)
        sceNgs2RackDestroy(D_5a8dfa0->rack80, 0);
    sceNgs2RackDestroy(D_5a8dfa0->rack78, 0);
    sceNgs2RackDestroy(D_5a8dfa0->rack70, 0);
    sceNgs2RackDestroy(D_5a8dfa0->rack68, 0);
    sceNgs2SystemDestroy(D_5a8dfa0->system, 0);
    if (D_5a8df98) {
        D_5a8dfb8.quit = 1;
        sceKernelSetEventFlag(D_5a8dfb0, 1);
        D_5a8dfb8.stop();
        sceKernelDeleteEventFlag(D_5a8dfb0);
        D_5a8dfb0 = 0;
        sceAudio3dPortClose(D_179ef90);
        D_179ef90 = 0xffffffffu;
        sceAudio3dTerminate();
    }
    FUN_00ecc4a0(D_15c1e89);
    D_5a8dfa0->mutex.destroy();
    clearMemory(D_5a8dfa0, sizeof(*D_5a8dfa0));
    D_5a8dfa0 = 0;
    if (D_5a8df99) {
        sceSysmoduleUnloadModule(0xb);
        D_5a8df99 = false;
        FUN_00ecc4a0(D_15c1eaa);
    }
    if (D_5a8df98) {
        sceSysmoduleUnloadModule(0xa7);
        D_5a8df98 = false;
        FUN_00ecc4a0(D_15c1ebf);
    }
    return 0;
}
