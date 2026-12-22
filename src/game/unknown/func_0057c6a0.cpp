/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_value016cb108.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0057c6a0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), two names, each registered with Name's
 * destructor (0x1331800), then the entries of the seven name tables that
 * Object016ab6b0's constructor hands to its base: the values the tail's
 * white board, its control and the object's mot_type (+0x188) and
 * pulse_phase (+0x190) are compared with. The constructor (0x57c270) reads
 * the tables' counts from memory, so it is in another file than they are. */

Name D_57fb880("Interest", false);
Name D_57fb884("Pulse_Triger", false);

static NameEntry016cb108 D_57fb890[4] = {
    {0,
     VALUE_S32,
     SOURCE_INTERFACE,
     {0, "condorATail_whiteBoard"},
     0,
     1,
     "sif: condorATail_whiteBoard.actvflag (S32)"},
    {0,
     VALUE_S32,
     SOURCE_INTERFACE,
     {0, "condorATail_tailControl"},
     0,
     0,
     "sif: condorATail_tailControl.actvflag (S32)"},
    {0, VALUE_S32, SOURCE_VARIABLE, {0, "mot_type"}, 0x188, 0, "var: mot_type (S32)"},
    {0, VALUE_S32, SOURCE_VARIABLE, {0, "pulse_phase"}, 0x190, -1, "var: pulse_phase (S32)"},
};

static NameEntry016cb108 D_57fba50[1] = {
    {0, VALUE_S32, SOURCE_VARIABLE, {0, "mot_type"}, 0x188, 1, "var: mot_type (S32)"},
};

static NameEntry016cb108 D_57fbac0[1] = {
    {0, VALUE_S32, SOURCE_VARIABLE, {0, "mot_type"}, 0x188, 2, "var: mot_type (S32)"},
};

static NameEntry016cb108 D_57fbb30[1] = {
    {0, VALUE_S32, SOURCE_VARIABLE, {0, "mot_type"}, 0x188, 3, "var: mot_type (S32)"},
};

static NameEntry016cb108 D_57fbba0[2] = {
    {0,
     VALUE_S32,
     SOURCE_INTERFACE,
     {0, "condorATail_tailControl"},
     0,
     1,
     "sif: condorATail_tailControl.actvflag (S32)"},
    {0, VALUE_S32, SOURCE_VARIABLE, {0, "pulse_phase"}, 0x190, 0, "var: pulse_phase (S32)"},
};

static NameEntry016cb108 D_57fbc80[2] = {
    {0,
     VALUE_S32,
     SOURCE_INTERFACE,
     {0, "condorATail_tailControl"},
     0,
     1,
     "sif: condorATail_tailControl.actvflag (S32)"},
    {0, VALUE_S32, SOURCE_VARIABLE, {0, "pulse_phase"}, 0x190, 1, "var: pulse_phase (S32)"},
};

static NameEntry016cb108 D_57fbd60[2] = {
    {0,
     VALUE_S32,
     SOURCE_INTERFACE,
     {0, "condorATail_tailControl"},
     0,
     1,
     "sif: condorATail_tailControl.actvflag (S32)"},
    {0, VALUE_S32, SOURCE_VARIABLE, {0, "pulse_phase"}, 0x190, 3, "var: pulse_phase (S32)"},
};

NameTable016cb108 D_17a82b0[7] = {
    {D_57fb890, 4}, {D_57fba50, 1}, {D_57fbac0, 1}, {D_57fbb30, 1},
    {D_57fbba0, 2}, {D_57fbc80, 2}, {D_57fbd60, 2},
};
