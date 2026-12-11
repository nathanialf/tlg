/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_game_memory.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived name: the coefficients of a second-order filter (leaf_00f09f90.cpp) */
void FUN_00f09f90(float *coefficients, int type, float frequency, float gain);

/* derived names: the filters' state FUN_00f05e30 sets up: five filters'
 * coefficients (a low shelf, a high shelf and three low passes), 0x50
 * bytes it clears when they change, two lengths in samples kept to a
 * multiple of four, and the settings the coefficients were last made
 * from. The rest is not traced. */
struct State00f05e30 { /* derived name */
    u8 unknown0[0x4];
    float lowShelf[5];  /* +0x4 */
    float highShelf[5]; /* +0x18 */
    float lowPass2c[5]; /* +0x2c */
    float lowPass40[5]; /* +0x40 */
    float lowPass54[5]; /* +0x54 */
    float history[20];  /* +0x68 */
    u8 unknownb8[0x20c0 - 0xb8];
    int length20c0;         /* +0x20c0 */
    int length20c4;         /* +0x20c4 */
    unsigned lowFrequency;  /* +0x20c8 */
    float lowGain;          /* +0x20cc */
    unsigned highFrequency; /* +0x20d0 */
    float highGain;         /* +0x20d4 */
    unsigned cutoff20d8;    /* +0x20d8 */
    unsigned cutoff20dc;    /* +0x20dc */
};

/* derived names: the record FUN_00ecd8d0 hands on: the settings (the gains
 * in hundredths, the lengths in milliseconds of 48000 samples a second)
 * and the state at +0x50 */
struct Record00f05e30 { /* derived name */
    u8 unknown0[0xc];
    unsigned lowFrequency;  /* +0xc */
    float lowGain;          /* +0x10 */
    unsigned highFrequency; /* +0x14 */
    float highGain;         /* +0x18 */
    u8 unknown1c[0x4];
    unsigned cutoff20; /* +0x20 */
    u8 unknown24[0x4];
    unsigned cutoff28; /* +0x28 */
    u8 unknown2c[0x8];
    float length34; /* +0x34 */
    float length38; /* +0x38 */
    u8 unknown3c[0x14];
    State00f05e30 *state; /* +0x50 */
};

/* FUN_00f05e30: the filters made again when a setting differs from the one
 * they were made from (the history cleared with them), and the two lengths
 * taken in samples. derived name */
// NONMATCHING: module only, 160/180, 812 bytes as the base, in a mini with leaf_00f09f90.cpp (round 1725E, 6
// compiles): the base is this body with FUN_00f09f90's low pass inlined three times (type 0 folds the switch)
// and its two shelves called. Left: FUN_00f09f90's own residual at the three inlined sites: the base computes
// `1 - sine` (a2) straight after `1 - cosine`, before the two products (b2 in xmm4, a2 in xmm3); the build
// computes it last (the registers traded). The statements' order in the low pass's case does not move it
// (measured: b1, a0, a2, b0, b2, a1 gives the same bytes here). Settled by bytes: the history is cleared by
// clearMemory (the alignment tests at 0xf060c2), not memset; the last two low passes share one named cutoff
// (one conversion and one omega at 0xf05fa0, with memset-free stores between); the low passes' gain argument
// is not read by the base and cannot be recovered (1.0f here).
void FUN_00f05e30(Record00f05e30 *record) /* derived name */
{
    State00f05e30 *state = record->state;
    if (state->lowFrequency != record->lowFrequency || state->lowGain != record->lowGain ||
        state->highFrequency != record->highFrequency || state->highGain != record->highGain ||
        state->cutoff20d8 != record->cutoff20 || state->cutoff20dc != record->cutoff28) {
        FUN_00f09f90(state->lowShelf, 1, static_cast<float>(record->lowFrequency),
                     record->lowGain * 0.01f);
        FUN_00f09f90(state->highShelf, 2, static_cast<float>(record->highFrequency),
                     0.01f * record->highGain);
        FUN_00f09f90(state->lowPass54, 0, static_cast<float>(record->cutoff20), 1.0f);
        const float cutoff = static_cast<float>(record->cutoff28);
        FUN_00f09f90(state->lowPass2c, 0, cutoff, 1.0f);
        FUN_00f09f90(state->lowPass40, 0, cutoff, 1.0f);
        clearMemory(state->history, sizeof(state->history));
        state->lowFrequency = record->lowFrequency;
        state->lowGain = record->lowGain;
        state->highFrequency = record->highFrequency;
        state->highGain = record->highGain;
        state->cutoff20d8 = record->cutoff20;
        state->cutoff20dc = record->cutoff28;
    }
    state->length20c0 = static_cast<int>(48.0f * record->length34) & ~3;
    state->length20c4 = static_cast<int>(48.0f * record->length38) & ~3;
}
