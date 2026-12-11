/* src/include/tlg_sce_pad.h: the pad library's imports the game calls,
 * named from their NIDs (config/imports.base.txt). The parameter names are
 * derived. */
#ifndef TLG_SCE_PAD_H
#define TLG_SCE_PAD_H

#include "tlg_types.h"

/* derived names: the two motors' strengths, 0 to 255 (FUN_00c87210) */
struct PadVibration { /* derived name */
    u8 largeMotor;
    u8 smallMotor;
};

/* derived names: the light bar's colour, 0 to 255 each (FUN_00c87590) */
struct PadLightBar { /* derived name */
    u8 red;
    u8 green;
    u8 blue;
    u8 reserved;
};

extern "C" {
int scePadInit();                                                         /* FUN_00cff180 */
int scePadClose(int handle);                                              /* FUN_00c66230 */
int scePadResetLightBar(int handle);                                      /* FUN_00c87690 */
int scePadResetOrientation(int handle);                                   /* FUN_00c87800 */
int scePadSetTiltCorrectionState(int handle, bool enable);                /* FUN_00c876e0 */
int scePadSetAngularVelocityDeadbandState(int handle, bool enable);       /* FUN_00c87770 */
int scePadSetLightBar(int handle, const struct PadLightBar *lightBar);    /* FUN_00c87590 */
int scePadSetVibration(int handle, const struct PadVibration *vibration); /* FUN_00c87210 */
}

#endif
