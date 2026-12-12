/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_ngs2.h"
#include "tlg_sndx_pan00f0c7f0.h"
#include "tlg_sndx_part.h"
#include "tlg_sndx_record05a8e170.h"
#include "tlg_types.h"

/* derived names: a voice of the runtime, as the parameters set it: its
 * index in the submixer rack, the pan's gain, the level (the gain times
 * the volume), the pan's angle and spread (the depth's added and scaled
 * in) and three more of the pan's values */
struct SndxVoice00f0b5d0 { /* derived name */
    u8 unknown0[0x8];
    u16 index; /* +0x8 */
    u8 unknowna[0x62];
    float gain;      /* +0x6c */
    float level;     /* +0x70 */
    float angle;     /* +0x74 */
    float spread;    /* +0x78 */
    float unknown7c; /* +0x7c: the pan's +0x44 */
    float width;     /* +0x80 */
    float unknown84; /* +0x84: the pan's +0x40 */
};

struct Runtime00ec9010 { /* derived name */
    u8 unknown0[0x70];
    Ngs2Handle00ecc780 *rack70; /* +0x70: the rack whose voice 0 takes the output */
    u8 unknown78[0x8];
    Ngs2Handle00ecc780 *submixerRack; /* +0x80 */
};

extern Runtime00ec9010 *D_5a8dfa0; /* derived name */

int FUN_00ecc3c0(int code, int, int line, const char *format, ...); /* derived name */
void FUN_00ecd060(Ngs2Handle00ecc780 *voice, u32 port, u32 index, float level,
                  int unknown); /* derived name */

extern const char D_15c21aa[]; /* "Unknown parameter (%d)\n" */

/* derived names: the levels of the voice's channels to the eight speakers
 * (block 1): the matrix's index, the count of levels and the levels, a
 * speaker's channels together */
struct MatrixParam00ec9010 { /* derived name */
    Ngs2ParamHead00ecc780 header;
    u32 matrix;
    u32 count;
    const float *levels;
};

/* derived names: the voice's output given to a rack's voice (block 5) */
struct OutputParam00ec9010 { /* derived name */
    Ngs2ParamHead00ecc780 header;
    u32 port;
    u32 unknownc;
    Ngs2Handle00ecc780 *rack;
};

/* derived names: one of the voice's eight filters (block 0x20000006) */
struct FilterParam00ec9010 { /* derived name */
    Ngs2ParamHead00ecc780 header;
    u32 index;
    u32 order;
    u32 kind;
    u32 unknown14;
    float values[5];
    u32 unknown2c;
};

/* derived names: a filter as the caller gives it: the type (0 to 10 a
 * built-in one, 0x10 to 0x7f the user's), the order (0, or 1 to 8), the
 * frequency, the resonance and the gain */
struct FilterData00ec9010 { /* derived name */
    u32 type;
    u32 order;
    float frequency;
    float resonance;
    float gain;
};

/* derived names: a filter as the voice's block takes it: the kind, the
 * order and five values (the frequency, the Q and the gain of a built-in
 * one; the user's callback fills all five for its own) */
struct Filter00ec9010 { /* derived name */
    u32 kind;
    u32 order;
    float values[5];
};

/* derived names: the voice's volume and gain (their product its level) */
struct Volume00ec9010 { /* derived name */
    float volume;
    float gain;
};

/* derived names: a send of the voice to a node at a level */
struct SendData00ec9010 { /* derived name */
    u32 node;
    float level;
};

static const u32 kSpeakers = 8;             /* derived name */
static const u32 kUserFilter = 0x20;        /* derived name */
static const u32 kFilterBlock = 0x20000006; /* derived name */

/* derived name: sets one of the voice's parameters from `data`: 1 the pan
 * (the speaker matrix and the voice's pan values, then the level as 5), 5
 * the level (the volume times the gain), 6 and 26 nothing, 7 to 14 one of
 * the eight filters, 16 the output, 17 to 24 one of the eight sends; -1
 * when the part has no voice, the report's code for another parameter */
// NONMATCHING: 86/320 single-unit, 1497 bytes for 1561 (round 1784D, two compiles). The cases,
// the matrix's loops, both filter blocks (full in each branch, the kind read back after the
// callback) are the base's. Left: (1) the frame: the base keeps the handle at rbp-0x250 below
// the matrix block (rbp-0x248; an address-taken local laid out after it, so its alloca comes
// later), this build the handle above it, and the base spills the data at the entry; (2) the
// guard's copy and the matrix count swap r8/r9, and the transpose's loops follow (rcx/rdx);
// (3) the pan case joins the level's case with the gain as a value (vmovd xmm0, eax: the load
// of +4 forwarded past the voice's float stores), this build with its address; (4) the order's
// range test is `cmp 8; jae` with the zero order laid out at the end (here `cmp 7; ja`); (5) the
// output block's id and port are two dword stores in the base, one qword here; (6) the callback
// and its argument are read before the five values are set. Called through the voices' table
// (no direct caller in the base).
int FUN_00ec9010(SndxPart00f0b5d0 *part, u32 parameter, void *data) /* derived name */
{
    int result = -1;
    if (part->state) {
        SndxVoice00f0b5d0 *target = part->voices[0];
        Ngs2Handle00ecc780 *voice;
        sceNgs2RackGetVoiceHandle(D_5a8dfa0->submixerRack, target->index, &voice);
        result = 0;
        switch (parameter) {
        case 1: {
            Pan00f0c7f0 *pan = static_cast<Pan00f0c7f0 *>(data);
            float levels[8][kSpeakers];
            for (u32 i = 0; i < part->pending; ++i)
                FUN_00f0c470(pan, i, levels[i]);
            float matrix[8 * kSpeakers];
            u32 count = 0;
            for (u32 speaker = 0; speaker < kSpeakers; ++speaker) {
                for (u32 i = 0; i < part->pending; ++i)
                    matrix[count++] = levels[i][speaker];
            }
            MatrixParam00ec9010 param;
            param.header.size = sizeof(param);
            param.header.next = 0;
            param.header.id = 1;
            param.matrix = 0;
            param.count = count;
            param.levels = matrix;
            sceNgs2VoiceControl(voice, &param.header);
            target->gain = pan->gain;
            target->angle = pan->depthAngle + pan->angle;
            target->spread = pan->depthSpread * pan->spread;
            target->unknown7c = pan->unknown44;
            target->width = pan->width;
            target->unknown84 = pan->unknown40;
        }
        /* the level as for 5 */
        case 5: {
            const Volume00ec9010 *volume = static_cast<const Volume00ec9010 *>(data);
            target->level = volume->gain * volume->volume;
            break;
        }
        case 6:
        case 26:
            break;
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14: {
            const FilterData00ec9010 *in = static_cast<const FilterData00ec9010 *>(data);
            Filter00ec9010 filter;
            switch (in->type) {
            case 0:
                filter.kind = 0;
                break;
            case 1:
                filter.kind = 1;
                break;
            case 2:
                filter.kind = 2;
                break;
            case 3:
                filter.kind = 3;
                break;
            case 4:
                filter.kind = 4;
                break;
            case 5:
                filter.kind = 5;
                break;
            case 6:
                filter.kind = 8;
                break;
            case 7:
                filter.kind = 6;
                break;
            case 8:
                filter.kind = 7;
                break;
            case 9:
                filter.kind = 9;
                break;
            case 10:
                filter.kind = 10;
                break;
            default:
                if (in->type < 0x10 || in->type >= 0x80)
                    return result;
                filter.kind = kUserFilter;
                filter.values[0] = 1.0f;
                filter.values[1] = 0.0f;
                filter.values[2] = 0.0f;
                filter.values[3] = 0.0f;
                filter.values[4] = 0.0f;
                if (D_5a8e170->filterCallback)
                    D_5a8e170->filterCallback(D_5a8e170->filterArgument, in->type, in->order,
                                              in->frequency, in->resonance, in->gain,
                                              filter.values);
                break;
            }
            if (in->order >= 1 && in->order <= 8)
                filter.order = in->order + 1;
            else if (in->order == 0)
                filter.order = 0;
            else
                return result;
            const float damping = 1.0f - in->resonance;
            filter.values[0] = in->frequency;
            filter.values[1] = 0.5f / (damping > 0.0001f ? damping : 0.0001f);
            filter.values[2] = in->gain;
            FilterParam00ec9010 param;
            if (filter.kind == kUserFilter) {
                param.header.size = sizeof(param);
                param.header.next = 0;
                param.header.id = kFilterBlock;
                param.index = parameter - 7;
                param.order = filter.order;
                param.kind = kUserFilter;
                param.unknown14 = 0;
                param.values[0] = filter.values[0];
                param.values[1] = filter.values[1];
                param.values[2] = filter.values[2];
                param.values[3] = filter.values[3];
                param.values[4] = filter.values[4];
                param.unknown2c = 0;
            } else {
                param.header.size = sizeof(param);
                param.header.next = 0;
                param.header.id = kFilterBlock;
                param.index = parameter - 7;
                param.order = filter.order;
                param.kind = filter.kind;
                param.unknown14 = 0;
                param.values[0] = filter.values[0];
                param.values[1] = filter.values[1];
                param.values[2] = filter.values[2];
                param.values[3] = 0.0f;
                param.values[4] = 0.0f;
                param.unknown2c = 0;
            }
            sceNgs2VoiceControl(voice, &param.header);
            break;
        }
        case 16: {
            OutputParam00ec9010 param;
            param.header.size = sizeof(param);
            param.header.next = 0;
            param.header.id = 5;
            param.port = 0;
            param.rack = D_5a8dfa0->rack70;
            param.unknownc = 0;
            sceNgs2VoiceControl(voice, &param.header);
            break;
        }
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24: {
            const SendData00ec9010 *send = static_cast<const SendData00ec9010 *>(data);
            FUN_00ecd060(voice, parameter - 17, send->node, send->level * target->level, 0);
            break;
        }
        default:
            result = FUN_00ecc3c0(-7, 0, 4057, D_15c21aa, parameter);
            break;
        }
    }
    return result;
}
