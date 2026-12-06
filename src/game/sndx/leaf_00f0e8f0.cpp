/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_thread.h"
#include "tlg_types.h"

/* derived names: functions of the runtime's audio output
 * (sndx_audioout_orbis.c, named by the file's report FUN_00f0e810). */
extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it (leaf_00eeac70.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c4e07[]; /* the source file's path (sndx_audioout_orbis.c) */
extern const char D_15c4c89[]; /* "Error: sceAudioOutOutput() %0x,%d\n" */
extern const char D_15c4cac[]; /* "Error: sceAudioOutClose() %0x,%d\n" */
extern const char D_15c4cf1[]; /* "System is already starting now\n" */
extern const char D_15c4d11[]; /* "System is already shutting down now\n" */
extern const char D_15c4d58[]; /* "Error: sceAudioOutSetMixLevelPadSpk() %0x,%d\n" */
extern const char D_15c4daa[]; /* "Invalid output ID (%d)\n" */
extern const char D_15c4dc2[]; /* "Invalid output channels (%d)\n" */
extern const char D_15c4de0[]; /* "Error: sceAudioOutOpen() %0x,%d,%d,%d\n" */

int FUN_00ef9960(int, int, int code, const char *file, int line, const char *format,
                 va_list args); /* derived name */

/* derived name: the error report of the file (the shape of
 * leaf_00eeac70.cpp's FUN_00eeadf0); its second parameter is not read (the
 * callers leave rsi unset) */
// NONMATCHING: list-ilp order, the base computes the va_list's address first
// (`lea rcx, [rbp - 0x30]`), the build the overflow area (FUN_00eeadf0's residual)
int FUN_00f0e810(int code, int, int line, const char *format, ...) /* derived name */
{
    if ((D_179efa0 & 1) || D_5a8e0b0 != 0) {
        va_list args;
        va_start(args, format);
        FUN_00ef9960(0, 1, code, D_15c4e07, line, format, args);
        va_end(args);
    }
    return code;
}

/* The audio output functions' names are the imports' verified NID names
 * (tools/nid_names.py); the parameter types are read from the calls. */
extern "C" int sceAudioOutOpen(int user, int type, int index, u32 length, u32 frequency,
                               int format);
extern "C" int sceAudioOutSetMixLevelPadSpk(int handle, int level);
extern "C" int sceAudioOutOutput(int handle, const void *samples);
extern "C" int sceAudioOutClose(int handle);

extern "C" int sceAudioOutGetPortState(int handle, struct PortState00f0eab0 *state);
extern "C" int sceAudioOutOutputs(struct OutputParam00f0eab0 *params, u32 count);

/* derived names: a port of the audio output, 12 bytes */
struct Port05aa21f8 { /* derived name */
    s32 state;        /* +0x0: 2 idle, 3 while the thread outputs to it */
    u8 unknown4[0x4];
    s32 handle; /* +0x8: negative while it is not open */
};

/* derived names: an output of the audio output, 32 bytes */
struct Output05aa21f8 { /* derived name */
    s32 id;             /* +0x0 */
    u8 unknown4[0x14];
    float *samples; /* +0x18: where its next block is mixed */
};

/* derived names: a port's state as sceAudioOutGetPortState fills it, 32 bytes */
struct PortState00f0eab0 { /* derived name */
    u16 output;            /* +0x0 */
    u8 channels;           /* +0x2 */
    u8 unknown3[0x1d];
};

/* derived names: a port and its block, as sceAudioOutOutputs takes them */
struct OutputParam00f0eab0 { /* derived name */
    s32 handle;              /* +0x0 */
    const void *samples;     /* +0x8 */
};

/* derived names: the audio output's state (0x258 bytes at 0x5aa21f8, cleared
 * whole by FUN_00f0e5d0) */
struct AudioOut05aa21f8 {   /* derived name */
    Thread05a8e0f8 thread;  /* +0x0 */
    u32 length;             /* +0x50: the samples of one output */
    float padSpeakerVolume; /* +0x54 */
    u8 unknown58;
    u8 mainChannels; /* +0x59: as the main port's state tells them */
    u8 unknown5a[0x2];
    u8 portCount;      /* +0x5c */
    u8 extraConnected; /* +0x5d: the extra port's state names an output */
    u8 unknown5e[0x2];
    u8 hasExtraPort; /* +0x60 */
    u8 unknown61[0x3];
    Port05aa21f8 ports[11]; /* +0x64 */
    u8 unknowne8[0x8];
    s32 extraPort; /* +0xf0: its handle */
    u8 unknownf4[0x4];
    Output05aa21f8 outputs[11]; /* +0xf8 */
};

extern AudioOut05aa21f8 D_5aa21f8; /* derived name */

/* derived name: the outputs' blocks, two for each (one mixed while the other
 * plays), 0x2000 bytes each */
extern float D_5aa2480[11][2][0x800]; /* derived name */
extern const char D_15c4d36[];        /* "Unknown audio out output ID (%d)\n" */
extern const char D_15c4d86[];        /* "Error: sceAudioOutOutputs() %0x,%d\n" */

void FUN_00ecbf40(Output05aa21f8 *outputs); /* derived name; 0xecbf40, not traced */

/* derived name: the audio output's state: 0 down, 1 starting, 2 up, 3
 * shutting down */
extern s32 D_5aa21f4; /* derived name */

static const int kPortMain = 0;               /* derived name */
static const int kPortBgm = 1;                /* derived name */
static const int kPortVoice = 2;              /* derived name */
static const int kPortPadSpeaker = 4;         /* derived name */
static const int kPortAux = 127;              /* derived name */
static const int kFormatFloatMono = 3;        /* derived name */
static const int kFormatFloatStereo = 4;      /* derived name */
static const int kFormatFloat8 = 5;           /* derived name */
static const int kFormatRestricted = 0x10000; /* derived name */

/* derived name: a pad speaker port's mix level from a volume (line 136
 * reports a failure) */
static inline void setPadSpeakerLevel(int handle, float volume) /* derived name */
{
    const u32 level = u32(volume * 32768.0f);
    const int result = sceAudioOutSetMixLevelPadSpk(handle, level);
    if (result < 0)
        FUN_00f0e810(result, 0, 136, D_15c4d58, result, level);
}

/* derived name: the port of an output id opened for a user with the given
 * channels (0: the output's own), its handle through `handle`; lines 200,
 * 217 and 234 report an id that is no output, channels that are not 1, 2 or
 * 8, and a port that does not open */
int FUN_00f0e8f0(u32 output, int user, int channels, int *handle) /* derived name */
{
    int type;
    switch (output) {
    case 0:
    case 120:
        if (channels == 0)
            channels = 8;
        type = kPortMain;
        break;
    case 100:
    case 101:
    case 102:
    case 103:
        if (channels == 0)
            channels = 1;
        type = kPortPadSpeaker;
        break;
    case 110:
    case 111:
    case 112:
    case 113:
        if (channels == 0)
            channels = 2;
        type = kPortVoice;
        break;
    case 121:
        if (channels == 0)
            channels = 8;
        type = kPortAux;
        break;
    case 127:
        if (channels == 0)
            channels = 8;
        type = kPortBgm;
        break;
    default:
        return FUN_00f0e810(-7, 0, 200, D_15c4daa, output);
    }
    int format;
    switch (channels) {
    case 1:
        format = kFormatFloatMono;
        break;
    case 2:
        format = kFormatFloatStereo;
        break;
    case 8:
        format = kFormatFloat8;
        break;
    default:
        return FUN_00f0e810(-7, 0, 217, D_15c4dc2, channels);
    }
    if (output == 120)
        format |= kFormatRestricted;
    const int port = sceAudioOutOpen(user, type, 0, D_5aa21f8.length, 48000, format);
    if (port < 0)
        return FUN_00f0e810(port, 0, 234, D_15c4de0, port, user, type, format);
    if (type == kPortPadSpeaker)
        setPadSpeakerLevel(port, D_5aa21f8.padSpeakerVolume);
    *handle = port;
    return port;
}

/* derived name: an open port's last output flushed and the port closed
 * (lines 263 and 270 report a failure) */
static inline void closePort(int handle) /* derived name */
{
    if (handle < 0)
        return;
    int result = sceAudioOutOutput(handle, 0);
    if (result < 0)
        FUN_00f0e810(result, 0, 263, D_15c4c89, result, handle);
    result = sceAudioOutClose(handle);
    if (result < 0)
        FUN_00f0e810(result, 0, 270, D_15c4cac, result, handle);
}

/* derived name: the audio output shut down when it is up: its thread
 * stopped, its ports closed, its state cleared; lines 712 and 714 report a
 * state that is starting or already shutting down */
void FUN_00f0e5d0() /* derived name */
{
    /* volatile: the state other threads change, as read (the base keeps it in
     * the frame and reads it back for the reports, 0xf0e7b4) */
    volatile s32 state;
    const s32 previous = sndxCompareAndSwap(&D_5aa21f4, 2, 3);
    state = previous;
    if (previous == 2) {
        D_5aa21f8.thread.stop();
        for (u32 i = 0; i < D_5aa21f8.portCount; ++i)
            closePort(D_5aa21f8.ports[i].handle);
        if (D_5aa21f8.hasExtraPort)
            closePort(D_5aa21f8.extraPort);
        memset(&D_5aa21f8, 0, sizeof(D_5aa21f8));
        D_5aa21f4 = 0;
    } else {
        switch (state) {
        case 1:
            FUN_00f0e810(-6, 0, 712, D_15c4cf1);
            break;
        case 3:
            FUN_00f0e810(-6, 0, 714, D_15c4d11);
            break;
        }
    }
}

/* derived name: the place of an output id among the outputs through `index`;
 * line 120 reports an id that is none */
static inline int findOutput(int id, u32 *index) /* derived name */
{
    for (u32 i = 0; i < D_5aa21f8.portCount; ++i) {
        if (D_5aa21f8.outputs[i].id == id) {
            *index = i;
            return 0;
        }
    }
    return FUN_00f0e810(-7, 0, 120, D_15c4d36, id);
}

/* derived name: the handle of an output id's port, -1 when there is none */
static inline int outputPort(int id) /* derived name */
{
    u32 index;
    if (findOutput(id, &index) < 0)
        return -1;
    return D_5aa21f8.ports[index].handle;
}

/* derived name: the audio output's thread: until it is told to quit, the
 * ports' states asked, the outputs mixed into the block that is not playing
 * (FUN_00ecbf40) and every idle port's block put out in one call; line 378
 * reports a failed output once, then again after 1000 more. The main port's
 * channels are read from the extra port's state, as the base reads them
 * (0xf0eb9a) */
// NONMATCHING: 1140 bytes for 720; the frame (params, the two states) and every block's code are
// the base's, but the unit pipeline's LoopUnswitch (D92's rule: a branch on a whole invariant
// condition) copies the loop on `mainPort >= 0`, and the base keeps one loop with the test inside
// (0xf0eb86). The loop's size is about 62 of the 100 (20 blocks), so the size test does not refuse
// it; the pass's budget shared over the compile (cookbook 830) would. Two compiles
void *FUN_00f0eab0(void *argument) /* derived name */
{
    Thread05a8e0f8 *thread = static_cast<Thread05a8e0f8 *>(argument);
    OutputParam00f0eab0 params[11];
    PortState00f0eab0 mainState;
    PortState00f0eab0 extraState;
    const int mainPort = outputPort(0);
    const int extraPort = D_5aa21f8.hasExtraPort ? D_5aa21f8.extraPort : -1;
    u32 flip = 0;
    int quiet = 0;
    while (!thread->quit) {
        if (mainPort >= 0) {
            sceAudioOutGetPortState(mainPort, &mainState);
            D_5aa21f8.mainChannels = extraState.channels;
        }
        if (extraPort >= 0) {
            sceAudioOutGetPortState(extraPort, &extraState);
            D_5aa21f8.extraConnected = extraState.output != 0;
        }
        for (u32 i = 0; i < D_5aa21f8.portCount; ++i)
            D_5aa21f8.outputs[i].samples = D_5aa2480[i][flip];
        FUN_00ecbf40(D_5aa21f8.outputs);
        u32 count = 0;
        for (u32 i = 0; i < D_5aa21f8.portCount; ++i) {
            if (sndxCompareAndSwap(&D_5aa21f8.ports[i].state, 2, 3) == 2) {
                params[count].handle = D_5aa21f8.ports[i].handle;
                params[count].samples = D_5aa2480[i][flip];
                ++count;
            }
        }
        const int result = sceAudioOutOutputs(params, count);
        if (result < 0) {
            if (quiet == 0) {
                FUN_00f0e810(result, 0, 378, D_15c4d86, result, count);
                quiet = 1000;
            } else {
                --quiet;
            }
            sceKernelUsleep(99);
        } else {
            quiet = 0;
        }
        for (u32 i = 0; i < D_5aa21f8.portCount; ++i)
            sndxCompareAndSwap(&D_5aa21f8.ports[i].state, 3, 2);
        flip ^= 1;
    }
    return 0;
}
